#!/usr/bin/env python3
# Installs Oblivion from GOG's offline installer on Linux and macOS, where setup_*.exe won't run, with innoextract.
# Shipped in the Linux and macOS release archives as extract-gog.py.
#
#   python3 extract-gog.py                       opens the installer window
#   python3 extract-gog.py setup_*.exe [--dest FOLDER] [--force] [--check]
#
# The window is a page this script serves on 127.0.0.1 and opens as an app window (Chrome, Chromium, Brave or Edge
# in --app mode) or else a browser tab: the stock macOS python3's Tk 8.5 can't draw on current macOS, and this needs
# nothing beyond the standard library. Browse opens the system's file picker (osascript, zenity or kdialog).
# The installer's setup_*-1.bin, -2.bin ... parts must sit beside the .exe: it stops before extracting when one is
# missing or empty, and --check (Verify download in the window) tests every file in them against the installer's
# checksums without writing any. The game goes into --dest: by default the folder holding this script when
# Oblivion64 is beside it (an extracted release archive), else ~/Games/Oblivion. Files already there are kept
# unless --force. The installer's Oblivion.ini and Plugins.txt (which turns the DLCs on) go where the port reads
# them, as GOG's own install does on Windows: My Games/Oblivion and Local/Oblivion of the folder SHGetFolderPathA
# in src/Port/Posix/FilesPosix.cpp picks (the game folder, unless TES4_USER_DIR or an older build's folder applies).
# They never replace ones already there.
# Needs innoextract 1.8 or newer (brew, apt, dnf, pacman or zypper install innoextract).
import argparse, glob, http.server, json, os, re, secrets, shlex, shutil, subprocess, sys, tempfile, threading, time
import urllib.parse, webbrowser

HERE = os.path.dirname(os.path.abspath(__file__))
# Places a package manager puts innoextract that a process started from a file manager may not have on PATH.
EXTRA_PATH = ('/opt/homebrew/bin', '/usr/local/bin', os.path.expanduser('~/.local/bin'))
REQUIRED = ('Oblivion.esm', 'Oblivion - Meshes.bsa', 'Oblivion - Textures - Compressed.bsa', 'Oblivion - Sounds.bsa',
            'Oblivion - Voices1.bsa', 'Oblivion - Misc.bsa')
GOTY = ('DLCShiveringIsles.esp', 'Knights.esp')
# Top-level folders innoextract makes for Inno Setup constants other than the game's, and GOG's own: not the game.
NOT_GAME = ('tmp', 'app', 'commonappdata', 'userappdata', 'localappdata', 'userdocs', 'sys', 'win', 'cf', 'pf')
# GOG's __support folders and where its installer copies them on Windows, relative to the port's user folder.
SUPPORT = {'1': ('My Games', 'Oblivion'), '2': ('Local', 'Oblivion')}
# innoextract's file lines: ` - "Data/Oblivion.esm" [en-US] (1.2 MiB)`; --list adds the size, --test and extraction
# print the name as each file starts.
FILE_LINE = re.compile(r'^ - "(.+?)"(?: \[[^\]]*\])*(?: \(([\d.]+) (B|KiB|MiB|GiB)\))?')
UNITS = {'B': 1, 'KiB': 1 << 10, 'MiB': 1 << 20, 'GiB': 1 << 30}


class Failed(Exception):
    pass


class Control:
    """Where a job reports to and how it is cancelled: the terminal here, the window's Job in serve()."""
    live = False   # innoextract may draw its own progress bar

    def __init__(self):
        self.cancelled = threading.Event()
        self.proc = None

    def log(self, s):
        print(s)

    def stage(self, s):
        pass

    def progress(self, fraction, current=None):
        pass

    def cancel(self):
        self.cancelled.set()
        p = self.proc
        if p and p.poll() is None:
            p.terminate()


# --- Installer ---------------------------------------------------------------------------------------------------

def install_hint():
    if sys.platform == 'darwin':
        return 'Install it with Homebrew: brew install innoextract'
    for exe, cmd in (('apt', 'sudo apt install innoextract'), ('dnf', 'sudo dnf install innoextract'),
                     ('pacman', 'sudo pacman -S innoextract'), ('zypper', 'sudo zypper install innoextract')):
        if shutil.which(exe):
            return f'Install it with: {cmd}'
    return 'Install it from your package manager or https://constexpr.org/innoextract/'


def find_innoextract():
    path = os.pathsep.join([os.environ.get('PATH', '')] + [p for p in EXTRA_PATH if os.path.isdir(p)])
    exe = shutil.which('innoextract', path=path)
    if not exe:
        raise Failed('innoextract was not found. ' + install_hint())
    return exe


def innoextract_version(exe):
    out = subprocess.run([exe, '--version'], capture_output=True, text=True).stdout
    m = re.search(r'innoextract (\d+)\.(\d+)', out)
    return (int(m.group(1)), int(m.group(2))) if m else None


def installer_parts(path):
    """The installer .exe for a path to it or to one of its .bin parts, and its .bin parts in order."""
    path = os.path.abspath(os.path.expanduser(path))
    if path.lower().endswith('.bin'):
        stem = re.sub(r'-\d+\.bin$', '', path, flags=re.I)
        exes = [p for p in glob.glob(glob.escape(stem) + '.*') if p.lower().endswith('.exe')]
        if not exes:
            raise Failed(f'{os.path.basename(path)} is one of the installer\'s data parts, and its setup .exe is not '
                         'beside it')
        path = exes[0]
    if not os.path.isfile(path):
        raise Failed(f'{path} does not exist')
    if not path.lower().endswith('.exe'):
        raise Failed(f'{os.path.basename(path)} is not an installer: pick the setup_*.exe from GOG')
    stem = os.path.splitext(path)[0]
    parts = {}
    for p in glob.glob(glob.escape(stem) + '-*.bin'):
        m = re.search(r'-(\d+)\.bin$', p, re.I)
        if m:
            parts[int(m.group(1))] = p
    name = os.path.basename(stem)
    # GOG's Oblivion installer is a small .exe and several GB of .bin parts, numbered from 1.
    if not parts:
        raise Failed(f'No {name}-1.bin beside {os.path.basename(path)}: download every part of the offline installer '
                     'from GOG and keep them in one folder')
    gaps = [i for i in range(1, max(parts) + 1) if i not in parts]
    if gaps:
        raise Failed('Missing ' + ', '.join(f'{name}-{i}.bin' for i in gaps) + f' beside {os.path.basename(path)}')
    empty = [os.path.basename(p) for p in parts.values() if os.path.getsize(p) == 0]
    if empty:
        raise Failed(', '.join(sorted(empty)) + ' is empty: download it again')
    return path, [parts[i] for i in sorted(parts)]


def describe(installer):
    """One line on an installer and its parts, shown as soon as it is picked."""
    path, bins = installer_parts(installer)
    size = sum(os.path.getsize(p) for p in [path] + bins)
    return f'{len(bins)} data part{"s" if len(bins) != 1 else ""} found beside it, {size / 2**30:.1f} GB'


def listing(exe, installer):
    """(name, bytes) of every file the installer holds, temporary ones left out."""
    out = subprocess.run([exe, '--list', '--gog', '--exclude-temp', '--color=0', '--progress=0', installer],
                         capture_output=True, text=True, errors='replace')
    if out.returncode:
        raise Failed('innoextract can\'t read this installer:\n' + (out.stderr or out.stdout).strip()[-600:])
    files = []
    for line in out.stdout.splitlines():
        m = FILE_LINE.match(line)
        if m and m.group(2):
            files.append((m.group(1), int(float(m.group(2)) * UNITS[m.group(3)])))
    return files


def run_innoextract(cmd, ctl, on_file=None):
    if ctl.cancelled.is_set():
        raise Failed('Cancelled')
    if ctl.live:
        if subprocess.run(cmd).returncode:
            raise Failed('innoextract failed (its messages are above)')
        return
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace')
    ctl.proc = p
    tail = []
    for line in p.stdout:
        line = line.rstrip()
        if not line:
            continue
        ctl.log(line)
        tail = (tail + [line])[-5:]
        m = FILE_LINE.match(line)
        if m and on_file:
            on_file(m.group(1))
    rc = p.wait()
    ctl.proc = None
    if ctl.cancelled.is_set():
        raise Failed('Cancelled')
    if rc:
        raise Failed('innoextract failed:\n' + '\n'.join(tail))


# --- Game folder -------------------------------------------------------------------------------------------------

def child(folder, name):
    """folder's entry called name, compared case-insensitively, or None."""
    try:
        for e in os.listdir(folder):
            if e.lower() == name.lower():
                return os.path.join(folder, e)
    except OSError:
        pass
    return None


def is_game_folder(folder):
    data = child(folder, 'Data')
    return bool(data and os.path.isdir(data) and child(data, 'Oblivion.esm'))


def find_game_folder(top):
    """The shallowest folder under top that holds Data/Oblivion.esm."""
    for d, _, _ in sorted(os.walk(top), key=lambda w: w[0].count(os.sep)):
        if is_game_folder(d):
            return d
    return None


def folder_size(top):
    n = 0
    for d, _, fs in os.walk(top):
        for f in fs:
            try:
                n += os.lstat(os.path.join(d, f)).st_size
            except OSError:
                pass
    return n


def merge(src, dst, force, counts, skip=lambda name: False):
    """Moves src's contents into dst, matching names case-insensitively; keeps dst's files unless force."""
    os.makedirs(dst, exist_ok=True)
    for name in sorted(os.listdir(src)):
        if skip(name):
            continue
        s = os.path.join(src, name)
        d = child(dst, name) or os.path.join(dst, name)
        if os.path.isdir(s) and not os.path.islink(s):
            if os.path.exists(d) and not os.path.isdir(d):
                raise Failed(f'{d} is a file, the installer has a folder there')
            if not os.path.exists(d):
                os.replace(s, d)
                counts['moved'] += sum(len(fs) for _, _, fs in os.walk(d))
            else:
                merge(s, d, force, counts)
        elif os.path.exists(d) and not force:
            counts['kept'] += 1
        else:
            if os.path.isdir(d):
                raise Failed(f'{d} is a folder, the installer has a file there')
            os.replace(s, d)
            counts['moved'] += 1


def user_folder(dest):
    """Where the port keeps the ini, Plugins.txt and saves for a game in dest (SHGetFolderPathA, without Proton)."""
    if os.environ.get('TES4_USER_DIR'):
        return os.environ['TES4_USER_DIR']
    if sys.platform == 'darwin':
        legacy = os.path.expanduser('~/Library/Application Support/viblivion')
    else:
        legacy = os.path.join(os.environ.get('XDG_DATA_HOME') or os.path.expanduser('~/.local/share'), 'viblivion')
    return legacy if os.path.isdir(legacy) else dest


def place_support(support, dest, log):
    """Copies GOG's __support files (Oblivion.ini, Plugins.txt) where the port reads them, keeping any there."""
    if not support or not os.path.isdir(support):
        return
    base = user_folder(dest)
    for n, rel in SUPPORT.items():
        src = child(support, n)
        if not src:
            continue
        to = os.path.join(base, *rel)
        for f in sorted(os.listdir(src)):
            if not os.path.isfile(os.path.join(src, f)):
                continue
            os.makedirs(to, exist_ok=True)
            if child(to, f):
                log(f'Kept your {os.path.join(to, f)}')
            else:
                shutil.copyfile(os.path.join(src, f), os.path.join(to, f))
                log(f'Added {os.path.join(to, f)}')


def check_game(dest, log):
    data = child(dest, 'Data')
    missing = [f for f in REQUIRED if not (data and child(data, f))]
    if missing:
        raise Failed('The extracted game is missing ' + ', '.join(missing))
    if not all(child(data, f) for f in GOTY):
        log('Note: this is not the Game of the Year Deluxe edition (no Shivering Isles or Knights of the Nine).')


def default_dest():
    if os.path.exists(os.path.join(HERE, 'Oblivion64')):
        return HERE
    return os.path.join(os.path.expanduser('~'), 'Games', 'Oblivion')


def game_binary(dest):
    p = os.path.join(dest, 'Oblivion64')
    return p if os.path.isfile(p) and os.access(p, os.X_OK) else None


# --- Jobs --------------------------------------------------------------------------------------------------------

def check(installer, ctl):
    """Tests every file in the installer against its checksum, without writing any."""
    exe = find_innoextract()
    installer, bins = installer_parts(installer)
    ctl.log(describe(installer))
    ctl.stage('Reading the installer…')
    files = listing(exe, installer)
    sizes = dict(files)
    total = sum(sizes.values()) or 1
    seen = {'done': 0, 'last': None}

    def on_file(name):   # a file's line comes as it starts, so the one before it is done
        if seen['last']:
            seen['done'] += sizes.get(seen['last'], 0)
        seen['last'] = name
        ctl.progress(seen['done'] / total, name)
        ctl.stage(f'Verifying… {seen["done"] / 2**30:.1f} of {total / 2**30:.1f} GB')

    cmd = [exe, '--test', '--gog', '--exclude-temp', '--color=0', installer]
    if not ctl.live:
        cmd.insert(1, '--progress=0')
    run_innoextract(cmd, ctl, on_file)
    ctl.progress(1.0)
    return f'Every one of its {len(files)} files matches its checksum.'


def extract(installer, dest, force, ctl):
    """Unpacks installer's game into dest; returns dest."""
    exe = find_innoextract()
    ver = innoextract_version(exe)
    if ver and ver < (1, 8):
        ctl.log(f'Warning: innoextract {ver[0]}.{ver[1]} is older than 1.8 and may not read this installer.')
    installer, bins = installer_parts(installer)
    ctl.log(describe(installer))
    dest = os.path.abspath(os.path.expanduser(dest))
    os.makedirs(dest, exist_ok=True)
    ctl.stage('Reading the installer…')
    need = sum(size for _, size in listing(exe, installer)) or 1
    free = shutil.disk_usage(dest).free
    if free < need * 1.05:
        raise Failed(f'{dest} has {free / 2**30:.1f} GB free, the game needs {need * 1.05 / 2**30:.1f} GB')
    ctl.log(f'Game folder: {dest}')

    # Unpack beside the destination, so moving the files into it is a rename and not a copy.
    work = tempfile.mkdtemp(prefix='.viblivion-gog-', dir=dest)
    done = threading.Event()
    current = [None]

    def watch():
        while not done.wait(0.4):
            got = folder_size(work)
            ctl.progress(min(got / need, 0.99), current[0])
            ctl.stage(f'Unpacking… {got / 2**30:.1f} of {need / 2**30:.1f} GB')

    try:
        ctl.stage('Unpacking…')
        threading.Thread(target=watch, daemon=True).start()
        cmd = [exe, '--gog', '--exclude-temp', '--color=0', '--output-dir', work, installer]
        if not ctl.live:
            cmd.insert(1, '--progress=0')
        try:
            run_innoextract(cmd, ctl, lambda name: current.__setitem__(0, name))
        finally:
            done.set()
        ctl.stage('Moving files into place…')
        ctl.progress(0.995)
        root = find_game_folder(work)
        if not root:
            raise Failed('The installer holds no Data/Oblivion.esm: is it the 2006 Oblivion (not Remastered)?')
        counts = {'moved': 0, 'kept': 0}
        merge(root, dest, force, counts,
              skip=lambda n: root == work and (n.lower() in NOT_GAME or n.startswith('__')))
        ctl.log(f'Placed {counts["moved"]} files' +
                (f', kept {counts["kept"]} already there (replace them with --force)' if counts['kept'] else ''))
        place_support(child(work, '__support'), dest, ctl.log)
    finally:
        done.set()
        shutil.rmtree(work, ignore_errors=True)
    ctl.stage('Checking the game…')
    check_game(dest, ctl.log)
    ctl.progress(1.0)
    return dest


def tidy(path):
    """path with the home folder shown as ~, for messages; every path read back goes through expanduser."""
    home = os.path.expanduser('~')
    return '~' + path[len(home):] if path == home or path.startswith(home + os.sep) else path


def next_steps(dest):
    if game_binary(dest):
        return f'Oblivion is ready in {tidy(dest)}. Run Oblivion64 there to play.'
    return f'Oblivion is ready in {tidy(dest)}. Extract the viblivion release archive into it, then run Oblivion64.'


# --- Window ------------------------------------------------------------------------------------------------------

def window_available():
    return sys.platform == 'darwin' or bool(os.environ.get('DISPLAY') or os.environ.get('WAYLAND_DISPLAY'))


def open_folder(path):
    subprocess.Popen(['open' if sys.platform == 'darwin' else 'xdg-open', path],
                     stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def play(dest):
    exe = game_binary(dest)
    if exe:
        subprocess.Popen([exe], cwd=dest, start_new_session=True, stdout=subprocess.DEVNULL,
                         stderr=subprocess.DEVNULL)
    return bool(exe)


def pick(kind, start):
    """A path from the system's file picker: {'path': ...}, {} when cancelled, {'error': ...} when there is none."""
    start = os.path.expanduser(start or '')
    folder = start if os.path.isdir(start) else os.path.dirname(start)
    folder = folder if os.path.isdir(folder) else os.path.expanduser('~')
    title = 'Folder to install the game in' if kind == 'folder' else 'GOG Oblivion installer (setup_*.exe)'
    if sys.platform == 'darwin':
        what = 'choose folder' if kind == 'folder' else 'choose file'
        cmd = ['osascript', '-e', 'on run argv', '-e', 'activate', '-e',
               f'POSIX path of ({what} with prompt (item 1 of argv) default location (POSIX file (item 2 of argv)))',
               '-e', 'end run', title, folder]
    elif shutil.which('zenity'):
        cmd = ['zenity', '--file-selection', '--title', title, '--filename', folder + '/']
        cmd += ['--directory'] if kind == 'folder' else ['--file-filter', 'GOG installer | *.exe *.EXE']
    elif shutil.which('kdialog'):
        cmd = (['kdialog', '--title', title, '--getexistingdirectory', folder] if kind == 'folder' else
               ['kdialog', '--title', title, '--getopenfilename', folder, '*.exe *.EXE|GOG installer'])
    else:
        return {'error': 'No file picker here (install zenity or kdialog): type or paste the path instead.'}
    r = subprocess.run(cmd, capture_output=True, text=True)
    path = r.stdout.strip()
    if r.returncode or not path:
        return {}
    return {'path': tidy(path.rstrip('/') if kind == 'folder' and len(path) > 1 else path)}


def inspect(installer, dest):
    """What the window shows under its two fields."""
    out = {'installer': {'text': 'Pick the setup_*.exe from GOG. Its .bin parts must be in the same folder.'}}
    if installer.strip():
        try:
            out['installer'] = {'ok': True, 'kind': 'good', 'text': describe(installer.strip())}
        except Failed as e:
            out['installer'] = {'kind': 'bad', 'text': str(e)}
    d = os.path.expanduser(dest.strip())
    game, binary = bool(d) and is_game_folder(d), bool(d) and bool(game_binary(d))
    if not d:
        out['dest'] = {'text': 'Pick a folder for the game.'}
    elif game:
        out['dest'] = {'kind': 'gold', 'text': 'Oblivion is already here' + (', with viblivion.' if binary else '.')}
    elif binary:
        out['dest'] = {'text': 'viblivion is here: the game goes in beside it (about 5.6 GB).'}
    else:
        out['dest'] = {'text': 'The game goes in this folder (about 5.6 GB).'}
    out['playable'] = game and binary
    out['installed'] = game
    return out


class Job(Control):
    """One install or verify run, as the window sees it."""

    def __init__(self, mode, dest):
        super().__init__()
        self.mode, self.dest, self.lock = mode, dest, threading.Lock()
        self.state, self.text, self.fraction, self.current, self.result = 'running', 'Starting…', 0.0, None, None
        self.lines = []

    def log(self, s):
        with self.lock:
            self.lines.append(s)

    def stage(self, s):
        self.text = s

    def progress(self, fraction, current=None):
        self.fraction = fraction
        if current is not None:
            self.current = current

    def status(self, since):
        with self.lock:
            lines = self.lines[since:]
            end = len(self.lines)
        return {'state': self.state, 'mode': self.mode, 'stage': self.text, 'progress': self.fraction,
                'current': self.current, 'result': self.result, 'log': lines, 'log_end': end,
                'playable': self.state == 'done' and self.mode == 'install' and bool(game_binary(self.dest))}


def launch_window(url):
    """Opens url as a chromeless app window when a Chromium browser is installed, else in the default browser."""
    size = '--window-size=600,800'
    if sys.platform == 'darwin':
        for app in ('Google Chrome', 'Chromium', 'Brave Browser', 'Microsoft Edge'):
            if os.path.isdir(f'/Applications/{app}.app') or os.path.isdir(os.path.expanduser(f'~/Applications/{app}.app')):
                if subprocess.run(['open', '-na', app, '--args', f'--app={url}', size]).returncode == 0:
                    return
    else:
        for exe in ('google-chrome', 'google-chrome-stable', 'chromium', 'chromium-browser', 'brave-browser',
                    'microsoft-edge'):
            if shutil.which(exe):
                subprocess.Popen([exe, f'--app={url}', size], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                                 start_new_session=True)
                return
    webbrowser.open(url)


def serve(installer, dest, force, open_window=True):
    """Serves the window on 127.0.0.1 until it has been closed for a while and nothing is running."""
    token = secrets.token_urlsafe(24)
    ui = {'job': None, 'seen': time.time() + 60}   # a minute for the window to open
    defaults = {'installer': tidy(os.path.abspath(installer)) if installer else '', 'dest': tidy(dest), 'force': force}

    class Handler(http.server.BaseHTTPRequestHandler):
        def log_message(self, *a):
            pass

        def reply(self, body, ctype='application/json', code=200):
            data = body.encode() if isinstance(body, str) else json.dumps(body).encode()
            self.send_response(code)
            self.send_header('Content-Type', ctype + '; charset=utf-8')
            self.send_header('Cache-Control', 'no-store')
            self.send_header('Content-Length', str(len(data)))
            self.end_headers()
            self.wfile.write(data)

        def allowed(self, url):
            # Only this page: the right Host (no DNS rebinding) and the token (no other site posting here).
            if self.headers.get('Host') != f'127.0.0.1:{port}':
                return False
            if url.path == '/':
                return urllib.parse.parse_qs(url.query).get('t') == [token]
            return secrets.compare_digest(self.headers.get('X-Token', ''), token)

        def do_GET(self):
            url = urllib.parse.urlsplit(self.path)
            if not self.allowed(url):
                return self.reply({'error': 'forbidden'}, code=403)
            if url.path == '/':
                return self.reply(PAGE.replace('{{TOKEN}}', token), 'text/html')
            if url.path == '/api/init':
                return self.reply({'values': defaults, 'status': inspect(defaults['installer'], defaults['dest'])})
            if url.path == '/api/status':
                ui['seen'] = time.time()
                job = ui['job']
                since = int(urllib.parse.parse_qs(url.query).get('since', ['0'])[0])
                return self.reply(job.status(since) if job else {'state': 'idle'})
            self.reply({'error': 'not found'}, code=404)

        def do_POST(self):
            url = urllib.parse.urlsplit(self.path)
            if not self.allowed(url):
                return self.reply({'error': 'forbidden'}, code=403)
            try:
                body = json.loads(self.rfile.read(int(self.headers.get('Content-Length') or 0)) or b'{}')
            except ValueError:
                return self.reply({'error': 'bad request'}, code=400)
            inst, d = str(body.get('installer', '')).strip(), str(body.get('dest', '')).strip()
            if url.path == '/api/inspect':
                return self.reply(inspect(inst, d))
            if url.path == '/api/pick':
                return self.reply(pick('folder' if body.get('kind') == 'folder' else 'file', body.get('start')))
            if url.path == '/api/start':
                if ui['job'] and ui['job'].state == 'running':
                    return self.reply({'error': 'already running'}, code=409)
                mode = 'check' if body.get('mode') == 'check' else 'install'
                d = os.path.abspath(os.path.expanduser(d or default_dest()))
                job = ui['job'] = Job(mode, d)
                threading.Thread(target=run_job, args=(job, inst, d, bool(body.get('force'))), daemon=True).start()
                return self.reply({'ok': True})
            if url.path == '/api/cancel':
                if ui['job']:
                    ui['job'].cancel()
                return self.reply({'ok': True})
            if url.path == '/api/open':
                d = os.path.expanduser(d)
                if os.path.isdir(d):
                    open_folder(d)
                return self.reply({'ok': True})
            if url.path == '/api/play':
                return self.reply({'ok': play(os.path.expanduser(d))})
            self.reply({'error': 'not found'}, code=404)

    server = http.server.ThreadingHTTPServer(('127.0.0.1', 0), Handler)
    port = server.server_address[1]
    url = f'http://127.0.0.1:{port}/?t={token}'

    def reaper():   # the window polls; once it stops (closed) and no job runs, stop
        while True:
            time.sleep(2)
            job = ui['job']
            if time.time() - ui['seen'] > 20 and not (job and job.state == 'running'):
                server.shutdown()
                return

    threading.Thread(target=reaper, daemon=True).start()
    print('The viblivion installer is open in a window. If none appeared, open this address in a browser:')
    print('  ' + url, flush=True)
    print('It stops by itself once the window is closed (or press Ctrl+C).', flush=True)
    if open_window:
        launch_window(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        if ui['job']:
            ui['job'].cancel()
    server.server_close()
    return 0


def run_job(job, installer, dest, force):
    try:
        if job.mode == 'check':
            job.result = check(installer, job)
        else:
            job.result = next_steps(extract(installer, dest, force, job))
        job.state = 'done'
    except Failed as e:
        job.result = str(e)
        job.state = 'cancelled' if job.cancelled.is_set() else 'failed'
    except Exception as e:   # shown in the window rather than lost in a terminal nobody reads
        job.result = f'{type(e).__name__}: {e}'
        job.state = 'failed'
    job.log(job.result)


PAGE = r'''<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>viblivion · Install from GOG</title>
<style>
  :root {
    --bg: #0d0d10; --card: #17171c; --raise: #1f1f26; --edge: #2b2b33; --text: #eeebe4; --muted: #8f8d96;
    --gold: #d4ae62; --gold-hi: #e9c983; --gold-lo: #8c703a; --ember: #e2763a; --good: #86c98a; --bad: #ec7d70;
    --serif: "Trajan Pro", "Cinzel", "Cormorant Garamond", "Iowan Old Style", "Palatino Linotype", Palatino, Georgia, serif;
    --sans: -apple-system, BlinkMacSystemFont, "Segoe UI", "Inter", "Cantarell", "Ubuntu", system-ui, sans-serif;
    --mono: ui-monospace, "SF Mono", "JetBrains Mono", "DejaVu Sans Mono", Menlo, monospace;
  }
  * { box-sizing: border-box; }
  html, body { height: 100%; }
  body {
    margin: 0; color: var(--text); font: 14px/1.5 var(--sans); -webkit-font-smoothing: antialiased;
    background:
      radial-gradient(900px 500px at 50% -10%, rgba(226, 118, 58, .16), transparent 60%),
      radial-gradient(700px 400px at 50% 110%, rgba(212, 174, 98, .07), transparent 60%),
      var(--bg);
    display: flex; flex-direction: column; align-items: center; justify-content: center; padding: 28px 18px;
  }
  main {
    width: 100%; max-width: 540px; background: linear-gradient(180deg, #1a1a20, var(--card));
    border: 1px solid var(--edge); border-radius: 18px; padding: 34px 34px 26px;
    box-shadow: 0 30px 80px rgba(0, 0, 0, .55), inset 0 1px 0 rgba(255, 255, 255, .04);
  }
  header { text-align: center; margin-bottom: 28px; }
  .gate { width: 76px; height: 76px; filter: drop-shadow(0 6px 22px rgba(226, 118, 58, .45)); }
  .gate .core { animation: breathe 4s ease-in-out infinite; transform-origin: 32px 40px; }
  @keyframes breathe { 50% { opacity: .78; transform: scale(.97); } }
  h1 {
    margin: 14px 0 4px; font: 600 26px/1 var(--serif); letter-spacing: .42em; text-indent: .42em;
    text-transform: uppercase; color: var(--gold-hi);
    background: linear-gradient(180deg, #f3dca6, var(--gold) 60%, var(--gold-lo)); -webkit-background-clip: text;
    background-clip: text; -webkit-text-fill-color: transparent;
  }
  .sub { margin: 0; color: var(--muted); font-size: 13.5px; }
  .rule { height: 1px; margin: 22px auto 0; width: 70%;
          background: linear-gradient(90deg, transparent, var(--gold-lo), transparent); opacity: .7; }

  .step { display: flex; align-items: center; gap: 10px; margin: 0 0 8px; font-size: 11.5px; font-weight: 600;
          letter-spacing: .12em; text-transform: uppercase; color: var(--muted); }
  .num { width: 20px; height: 20px; border-radius: 50%; display: grid; place-items: center; font-size: 11px;
         color: var(--gold); border: 1px solid var(--gold-lo); letter-spacing: 0; }
  .field { display: flex; gap: 8px; padding: 6px; background: var(--bg); border: 1px solid var(--edge);
           border-radius: 11px; transition: border-color .15s, box-shadow .15s; }
  .field:focus-within, .field.over { border-color: var(--gold-lo); box-shadow: 0 0 0 3px rgba(212, 174, 98, .12); }
  .field input { flex: 1; min-width: 0; border: 0; outline: 0; background: transparent; color: var(--text);
                 font: 13px var(--mono); padding: 6px 8px; text-overflow: ellipsis; }
  .field input::placeholder { color: #55545c; }
  .hint { min-height: 20px; margin: 7px 2px 18px; font-size: 12.5px; color: var(--muted); }
  .hint.good { color: var(--good); } .hint.bad { color: var(--bad); } .hint.gold { color: var(--gold); }
  .hint.good::before { content: "✓  "; } .hint.bad::before { content: "✕  "; }

  .check { display: flex; align-items: center; gap: 10px; margin: 2px 2px 0; color: var(--muted); font-size: 13px;
           cursor: pointer; user-select: none; width: fit-content; }
  .check input { appearance: none; width: 17px; height: 17px; margin: 0; border-radius: 5px; background: var(--bg);
                 border: 1px solid var(--edge); display: grid; place-items: center; cursor: pointer; }
  .check input:checked { background: var(--gold); border-color: var(--gold); }
  .check input:checked::after { content: ""; width: 9px; height: 5px; border: 2px solid #1a150b; border-top: 0;
                                border-right: 0; transform: translateY(-1px) rotate(-45deg); }
  .check:hover { color: var(--text); }

  .actions { display: flex; gap: 10px; justify-content: flex-end; margin-top: 26px; }
  button { font: 600 13.5px var(--sans); border-radius: 10px; padding: 10px 18px; cursor: pointer;
           transition: background .15s, color .15s, transform .05s, box-shadow .15s, opacity .15s; }
  button:active:not(:disabled) { transform: translateY(1px); }
  button:disabled { opacity: .38; cursor: default; }
  .ghost { background: var(--raise); color: var(--text); border: 1px solid var(--edge); }
  .ghost:hover:not(:disabled) { background: #282830; }
  .small { padding: 7px 13px; font-size: 12.5px; border-radius: 8px; }
  .gold { color: #1b160c; border: 1px solid #e6c37c; min-width: 128px;
          background: linear-gradient(180deg, var(--gold-hi), var(--gold)); box-shadow: 0 6px 20px rgba(212, 174, 98, .22); }
  .gold:hover:not(:disabled) { box-shadow: 0 8px 28px rgba(212, 174, 98, .38); }

  #run, #end { text-align: center; padding: 6px 0 2px; }
  .pct { font: 300 64px/1 var(--serif); color: var(--text); letter-spacing: -.01em; }
  .pct small { font-size: 22px; color: var(--muted); margin-left: 4px; }
  .stage { margin: 10px 0 22px; color: var(--muted); }
  .bar { position: relative; height: 10px; border-radius: 99px; background: var(--bg); border: 1px solid var(--edge);
         overflow: hidden; }
  .fill { position: absolute; inset: 0 auto 0 0; width: 0; border-radius: 99px; transition: width .45s ease;
          background: linear-gradient(90deg, var(--ember), var(--gold) 70%, var(--gold-hi));
          box-shadow: 0 0 18px rgba(226, 118, 58, .55); }
  .fill::after { content: ""; position: absolute; inset: 0; animation: sheen 1.6s linear infinite;
                 background: linear-gradient(100deg, transparent 30%, rgba(255, 255, 255, .35) 50%, transparent 70%);
                 background-size: 200% 100%; }
  @keyframes sheen { from { background-position: 150% 0; } to { background-position: -50% 0; } }
  .bar.busy .fill { width: 30% !important; animation: slide 1.2s ease-in-out infinite alternate; }
  @keyframes slide { from { left: 0; } to { left: 70%; } }
  .file { margin-top: 12px; height: 18px; font: 11.5px var(--mono); color: #66656d; white-space: nowrap;
          overflow: hidden; text-overflow: ellipsis; }

  .badge { width: 72px; height: 72px; margin: 4px auto 16px; border-radius: 50%; display: grid; place-items: center;
           font-size: 32px; animation: pop .35s cubic-bezier(.2, 1.4, .4, 1); }
  .badge.good { color: #1b160c; background: radial-gradient(circle at 35% 30%, var(--gold-hi), var(--gold) 60%, var(--gold-lo));
                box-shadow: 0 10px 40px rgba(212, 174, 98, .35); }
  .badge.bad { color: var(--bad); background: rgba(236, 125, 112, .1); border: 1px solid rgba(236, 125, 112, .35); }
  .badge.muted { color: var(--muted); background: var(--raise); border: 1px solid var(--edge); }
  @keyframes pop { from { transform: scale(.4); opacity: 0; } }
  #end h2 { margin: 0 0 8px; font: 600 21px var(--serif); letter-spacing: .04em; }
  #end p { margin: 0 auto; max-width: 420px; color: var(--muted); word-break: break-word; white-space: pre-line; }
  #end .actions { justify-content: center; }

  details { margin-top: 22px; border-top: 1px solid var(--edge); padding-top: 12px; }
  summary { color: #6d6c74; font-size: 12px; cursor: pointer; width: fit-content; list-style: none; user-select: none; }
  summary::before { content: "▸ "; } details[open] summary::before { content: "▾ "; }
  summary:hover { color: var(--text); }
  pre { margin: 10px 0 0; max-height: 170px; overflow: auto; padding: 10px 12px; border-radius: 9px; background: var(--bg);
        border: 1px solid var(--edge); font: 11px/1.55 var(--mono); color: #77767e; white-space: pre-wrap; }
  footer { margin-top: 16px; font-size: 11.5px; color: #55545c; text-align: center; }
  [hidden] { display: none !important; }
</style>
</head>
<body>
<main>
  <header>
    <svg class="gate" viewBox="0 0 64 64" aria-hidden="true">
      <defs>
        <radialGradient id="core" cx="50%" cy="62%" r="55%">
          <stop offset="0" stop-color="#ffe2a0"/><stop offset=".35" stop-color="#f29a45"/>
          <stop offset=".75" stop-color="#b8401c"/><stop offset="1" stop-color="#3a0e06"/>
        </radialGradient>
        <linearGradient id="stone" x1="0" y1="0" x2="0" y2="1">
          <stop offset="0" stop-color="#f0d69c"/><stop offset="1" stop-color="#8c703a"/>
        </linearGradient>
      </defs>
      <path class="core" d="M21 57V33c0-8.5 4.6-15.6 11-19.2C38.4 17.4 43 24.5 43 33v24z" fill="url(#core)"/>
      <path d="M13 57V31C13 18.5 21.2 8.6 32 4c10.8 4.6 19 14.5 19 27v26" fill="none" stroke="url(#stone)" stroke-width="3.2"/>
      <path d="M17 57V32c0-10 6-18.3 15-22.4 9 4.1 15 12.4 15 22.4v25" fill="none" stroke="url(#stone)" stroke-width="1.2" opacity=".55"/>
      <path d="M7 58.5h50" stroke="url(#stone)" stroke-width="3.2" stroke-linecap="round"/>
    </svg>
    <h1>Viblivion</h1>
    <p class="sub">Install Oblivion from your GOG installer</p>
    <div class="rule"></div>
  </header>

  <section id="form">
    <div class="step"><span class="num">1</span>GOG installer</div>
    <div class="field" id="instField">
      <input id="inst" placeholder="setup_the_elder_scrolls_iv_oblivion_….exe" spellcheck="false" autocomplete="off">
      <button class="ghost small" id="pickInst">Browse…</button>
    </div>
    <p class="hint" id="instStatus"></p>

    <div class="step"><span class="num">2</span>Install to</div>
    <div class="field">
      <input id="dest" spellcheck="false" autocomplete="off">
      <button class="ghost small" id="pickDest">Browse…</button>
    </div>
    <p class="hint" id="destStatus"></p>

    <label class="check"><input type="checkbox" id="force"><span>Replace files already in that folder</span></label>

    <div class="actions">
      <button class="ghost" id="verify" disabled>Verify download</button>
      <button class="gold" id="go" disabled>Install</button>
    </div>
  </section>

  <section id="run" hidden>
    <div class="pct"><span id="pct">0</span><small>%</small></div>
    <div class="stage" id="stage">Starting…</div>
    <div class="bar" id="bar"><div class="fill" id="fill"></div></div>
    <div class="file" id="file"></div>
    <div class="actions" style="justify-content:center"><button class="ghost" id="cancel">Cancel</button></div>
  </section>

  <section id="end" hidden>
    <div class="badge" id="badge"></div>
    <h2 id="endTitle"></h2>
    <p id="endMsg"></p>
    <div class="actions">
      <button class="ghost" id="back">Back</button>
      <button class="ghost" id="open">Open folder</button>
      <button class="gold" id="play">Play</button>
    </div>
  </section>

  <details id="details"><summary>Details</summary><pre id="log"></pre></details>
</main>
<footer>Everything stays on this computer. Close this window when you are done.</footer>

<script>
const TOKEN = "{{TOKEN}}";
const $ = id => document.getElementById(id);
let since = 0, view = "form", timer = null, lastState = "idle", jobDest = "";

async function api(path, body) {
  const r = await fetch(path, {
    method: body === undefined ? "GET" : "POST",
    headers: {"X-Token": TOKEN, "Content-Type": "application/json"},
    body: body === undefined ? undefined : JSON.stringify(body),
  });
  return r.json();
}
const form = () => ({installer: $("inst").value, dest: $("dest").value, force: $("force").checked});

function show(v) { for (const s of ["form", "run", "end"]) $(s).hidden = s !== v; view = v; }
function hint(el, s) { el.className = "hint " + (s.kind || ""); el.textContent = s.text || ""; }

function apply(r) {
  hint($("instStatus"), r.installer); hint($("destStatus"), r.dest);
  const play = r.playable && !r.installer.ok;
  $("go").textContent = play ? "Play" : "Install";
  $("go").disabled = !(r.installer.ok || play);
  $("verify").disabled = !r.installer.ok;
}
async function inspect() { apply(await api("/api/inspect", form())); }
function soon() { clearTimeout(timer); timer = setTimeout(inspect, 250); }
$("inst").addEventListener("input", soon);
$("dest").addEventListener("input", soon);

async function browse(kind, input) {
  const r = await api("/api/pick", {kind, start: $(input).value});
  if (r.path) { $(input).value = r.path; inspect(); }
  else if (r.error) hint($(kind === "folder" ? "destStatus" : "instStatus"), {kind: "bad", text: r.error});
}
$("pickInst").onclick = () => browse("file", "inst");
$("pickDest").onclick = () => browse("folder", "dest");

// A file dropped from a Linux file manager carries its path as a file:// URL.
const zone = $("instField");
zone.addEventListener("dragover", e => { e.preventDefault(); zone.classList.add("over"); });
zone.addEventListener("dragleave", () => zone.classList.remove("over"));
zone.addEventListener("drop", e => {
  e.preventDefault(); zone.classList.remove("over");
  const uri = (e.dataTransfer.getData("text/uri-list") || e.dataTransfer.getData("text/plain") || "").split("\n")[0].trim();
  if (uri.startsWith("file://")) { $("inst").value = decodeURIComponent(new URL(uri).pathname); inspect(); }
  else if (uri.startsWith("/")) { $("inst").value = uri; inspect(); }
  else hint($("instStatus"), {kind: "bad", text: "This browser hides dropped files' paths: use Browse… instead."});
});

async function start(mode) {
  jobDest = $("dest").value;
  $("log").textContent = ""; since = 0;
  setProgress(0, null); $("stage").textContent = "Starting…"; $("file").textContent = "";
  $("cancel").disabled = false;
  show("run");
  await api("/api/start", Object.assign(form(), {mode}));
}
$("go").onclick = async () => {
  if ($("go").textContent === "Play") { await api("/api/play", form()); $("go").textContent = "Starting…"; return; }
  start("install");
};
$("verify").onclick = () => start("check");
$("cancel").onclick = () => { $("cancel").disabled = true; $("stage").textContent = "Cancelling…"; api("/api/cancel", {}); };
$("back").onclick = () => { show("form"); inspect(); };
$("open").onclick = () => api("/api/open", {dest: jobDest});
$("play").onclick = async () => { await api("/api/play", {dest: jobDest}); $("play").textContent = "Starting…"; };

function setProgress(f, busy) {
  $("bar").classList.toggle("busy", !!busy);
  $("fill").style.width = (f * 100).toFixed(1) + "%";
  $("pct").textContent = Math.floor(f * 100);
}

function finish(s) {
  const ok = s.state === "done", install = s.mode === "install";
  $("badge").className = "badge " + (ok ? "good" : s.state === "cancelled" ? "muted" : "bad");
  $("badge").textContent = ok ? "✓" : s.state === "cancelled" ? "–" : "✕";
  $("endTitle").textContent = ok ? (install ? "Oblivion is installed" : "Your download is intact")
                                 : s.state === "cancelled" ? "Cancelled" : (install ? "Installing failed" : "Verifying failed");
  $("endMsg").textContent = s.state === "cancelled" ? "Nothing was left behind." : (s.result || "");
  $("open").hidden = !(ok && install);
  $("play").hidden = !s.playable; $("play").textContent = "Play";
  if (s.state === "failed") $("details").open = true;
  show("end");
}

async function poll() {
  try {
    const s = await api("/api/status?since=" + since);
    if (s.log && s.log.length) {
      const pre = $("log"), atEnd = pre.scrollTop + pre.clientHeight >= pre.scrollHeight - 4;
      pre.textContent += s.log.join("\n") + "\n";
      if (atEnd) pre.scrollTop = pre.scrollHeight;
      since = s.log_end;
    }
    if (s.state === "running") {
      if (view !== "run") show("run");
      setProgress(s.progress || 0, (s.progress || 0) === 0);
      if (!$("cancel").disabled) $("stage").textContent = s.stage;
      $("file").textContent = s.current || "";
    } else if (s.state !== "idle" && lastState === "running") {
      setProgress(s.state === "done" ? 1 : s.progress || 0, false);
      setTimeout(() => finish(s), s.state === "done" ? 450 : 0);
    }
    lastState = s.state;
  } catch (e) { /* the script stopped: leave the page as it is */ }
  setTimeout(poll, 350);
}

(async () => {
  const r = await api("/api/init");
  $("inst").value = r.values.installer; $("dest").value = r.values.dest; $("force").checked = r.values.force;
  apply(r.status);
  poll();
})();
</script>
</body>
</html>
'''


# --- Terminal ----------------------------------------------------------------------------------------------------

def ask_path(prompt, default=None):
    s = input(f'{prompt}{f" [{default}]" if default else ""}: ').strip()
    if not s:
        return default
    try:   # a path dragged into the terminal comes quoted or with escaped spaces
        parts = shlex.split(s)
        return parts[0] if len(parts) == 1 else s
    except ValueError:
        return s


def main():
    ap = argparse.ArgumentParser(description='Install Oblivion from GOG\'s offline installer.')
    ap.add_argument('installer', nargs='?', help='setup_*.exe, with its setup_*-N.bin parts beside it')
    ap.add_argument('--dest', default=default_dest(), help='folder to put the game in (default: %(default)s)')
    ap.add_argument('--force', action='store_true', help='replace files already in the folder')
    ap.add_argument('--check', action='store_true', help='verify the installer and its parts, extract nothing')
    ap.add_argument('--gui', action='store_true', help='open the window even when an installer is named')
    ap.add_argument('--no-window', action='store_true', help='with the window, only print its address')
    a = ap.parse_args()
    if a.gui or a.no_window or (not a.installer and window_available()):
        return serve(a.installer, a.dest, a.force, open_window=not a.no_window)
    installer, dest = a.installer, a.dest
    ctl = Control()
    ctl.live = sys.stdout.isatty()
    try:
        if not installer:
            installer = ask_path('Path to the GOG installer (setup_*.exe; you can drag it here)')
            if not installer:
                return 1
            print(describe(installer))
            if not a.check:
                dest = ask_path('Folder to put the game in', dest)
        print(check(installer, ctl) if a.check else next_steps(extract(installer, dest, a.force, ctl)))
    except Failed as e:
        print(f'error: {e}', file=sys.stderr)
        return 1
    except (KeyboardInterrupt, EOFError):
        return 130


if __name__ == '__main__':
    sys.exit(main())
