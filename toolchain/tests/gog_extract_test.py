# Tests toolchain/tools/gog_extract.py (extract-gog.py in the Linux and macOS archives) against a stand-in innoextract
# that lays files out as GOG's Oblivion installer does (Data/ at the root, __support/1 and 2, tmp/, commonappdata/),
# and checks that package_release.py puts it into the Linux archive.
#
#   python3 -I toolchain/tests/gog_extract_test.py [-v]
#
# With GOG_TEST_REAL_INNOEXTRACT=1 it also checks that the innoextract on PATH is found and is 1.8 or newer.
import json, os, re, shutil, subprocess, sys, tarfile, tempfile, time, unittest, urllib.error, urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TOOL = os.path.join(ROOT, 'toolchain', 'tools', 'gog_extract.py')
sys.path.insert(0, os.path.dirname(TOOL))
import gog_extract as g   # noqa: E402


def write(path, data):
    with open(path, 'w') as f:
        f.write(data)


def read(path, mode='r'):
    with open(path, mode) as f:
        return f.read()

NAME = 'setup_the_elder_scrolls_iv_oblivion_goty_deluxe_1.2.0416_gog_v4_(95015)'
GAME = ['Data/' + f for f in g.REQUIRED + g.GOTY] + ['Oblivion.exe', 'Oblivion_default.ini', 'Data/Music/Explore/a.mp3']
SUPPORT = ['__support/1/Oblivion.ini', '__support/2/Plugins.txt']
OTHER = ['__redist/DirectX/x.cab', 'app/goggame-1458058109.ico', 'commonappdata/GOG.com/uninstall.dll', 'tmp/a.dll']
# Stands in for innoextract: --version, --list (with sizes), --test, and extraction into --output-dir.
FAKE = r'''#!PYTHON
import os, sys, time
a = sys.argv[1:]
files = FILES
if '--version' in a:
    print('innoextract 1.9 + fake'); sys.exit(0)
if os.environ.get('FAKE_FAIL'):
    print('Not a supported Inno Setup installer!'); sys.exit(1)
for f in files:
    print(' - "%s" [en-US] (1 KiB)' % f if '--list' in a else ' - "%s"' % f, flush=True)
    if '--output-dir' in a:
        p = os.path.join(a[a.index('--output-dir') + 1], f)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'w') as out: out.write('new ' + f)
        time.sleep(float(os.environ.get('FAKE_DELAY', '0')))
print('Done.')
'''


class Base(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix='gog-test-')
        self.dl = os.path.join(self.tmp, 'dl')
        os.makedirs(self.dl)
        self.exe = os.path.join(self.dl, NAME + '.exe')
        for p, data in ((self.exe, 'MZ'), (self.bin(1), 'part'), (self.bin(2), 'part')):
            write(p, data)
        bindir = os.path.join(self.tmp, 'bin')
        os.makedirs(bindir)
        fake = os.path.join(bindir, 'innoextract')
        write(fake, FAKE.replace('PYTHON', sys.executable).replace('FILES', repr(GAME + SUPPORT + OTHER)))
        os.chmod(fake, 0o755)
        self.env = {k: os.environ.get(k) for k in ('PATH', 'HOME', 'XDG_DATA_HOME', 'TES4_USER_DIR')}
        os.environ['PATH'] = bindir + os.pathsep + os.environ.get('PATH', '')
        os.environ['HOME'] = os.environ['XDG_DATA_HOME'] = os.path.join(self.tmp, 'home')   # no older build's folder
        os.environ.pop('TES4_USER_DIR', None)
        self.saved_extra, g.EXTRA_PATH = g.EXTRA_PATH, ()   # only the stand-in, not a real one from Homebrew
        self.dest = os.path.join(self.tmp, 'Oblivion')

    def tearDown(self):
        g.EXTRA_PATH = self.saved_extra
        for k, v in self.env.items():
            if v is None:
                os.environ.pop(k, None)
            else:
                os.environ[k] = v
        shutil.rmtree(self.tmp, ignore_errors=True)

    def bin(self, n):
        return os.path.join(self.dl, f'{NAME}-{n}.bin')

    def quiet(self):
        ctl = g.Control()
        ctl.lines = []
        ctl.log = ctl.lines.append
        return ctl


class Parts(Base):
    def test_finds_parts_in_order(self):
        exe, bins = g.installer_parts(self.exe)
        self.assertEqual((exe, bins), (self.exe, [self.bin(1), self.bin(2)]))

    def test_a_bin_leads_to_its_exe(self):
        self.assertEqual(g.installer_parts(self.bin(2))[0], self.exe)

    def test_no_parts(self):
        os.remove(self.bin(1))
        os.remove(self.bin(2))
        with self.assertRaisesRegex(g.Failed, r'No .*-1\.bin beside'):
            g.installer_parts(self.exe)

    def test_gap(self):
        os.remove(self.bin(1))
        with self.assertRaisesRegex(g.Failed, r'Missing .*\(95015\)-1\.bin'):
            g.installer_parts(self.exe)

    def test_empty_part(self):
        write(self.bin(2), '')
        with self.assertRaisesRegex(g.Failed, 'is empty'):
            g.installer_parts(self.exe)

    def test_not_an_exe(self):
        other = os.path.join(self.dl, 'readme.txt')
        write(other, 'x')
        with self.assertRaisesRegex(g.Failed, 'not an installer'):
            g.installer_parts(other)

    def test_no_innoextract(self):
        os.environ['PATH'] = os.path.join(self.tmp, 'nothing')
        with self.assertRaisesRegex(g.Failed, 'innoextract was not found'):
            g.extract(self.exe, self.dest, False, self.quiet())


class Extract(Base):
    def test_installs_the_game(self):
        ctl = self.quiet()
        self.assertEqual(g.extract(self.exe, self.dest, False, ctl), self.dest)
        for f in GAME:
            self.assertTrue(os.path.isfile(os.path.join(self.dest, f)), f)
        for f in ('__support', '__redist', 'app', 'commonappdata', 'tmp'):
            self.assertFalse(os.path.exists(os.path.join(self.dest, f)), f)
        self.assertEqual([f for f in os.listdir(self.dest) if f.startswith('.viblivion-gog-')], [])
        # GOG's __support files go where the port reads them for a game folder.
        self.assertTrue(os.path.isfile(os.path.join(self.dest, 'My Games', 'Oblivion', 'Oblivion.ini')))
        self.assertTrue(os.path.isfile(os.path.join(self.dest, 'Local', 'Oblivion', 'Plugins.txt')))

    def test_keeps_existing_files_unless_forced(self):
        os.makedirs(os.path.join(self.dest, 'data'))   # another case on a case-sensitive file system
        mine = os.path.join(self.dest, 'data', 'Oblivion.esm')
        write(mine, 'mine')
        os.makedirs(os.path.join(self.dest, 'Local', 'Oblivion'))
        plugins = os.path.join(self.dest, 'Local', 'Oblivion', 'Plugins.txt')
        write(plugins, 'my mods')
        ctl = self.quiet()
        g.extract(self.exe, self.dest, False, ctl)
        self.assertEqual(read(mine), 'mine')
        self.assertNotIn('Data', os.listdir(self.dest))   # merged into data, not beside it
        self.assertTrue(any('kept 1 already there' in s for s in ctl.lines), ctl.lines)
        g.extract(self.exe, self.dest, True, self.quiet())
        self.assertEqual(read(mine), 'new Data/Oblivion.esm')
        self.assertEqual(read(plugins), 'my mods')   # the player's load order, even with force

    def test_tes4_user_dir(self):
        os.environ['TES4_USER_DIR'] = os.path.join(self.tmp, 'user')
        g.extract(self.exe, self.dest, False, self.quiet())
        self.assertTrue(os.path.isfile(os.path.join(self.tmp, 'user', 'Local', 'Oblivion', 'Plugins.txt')))

    def test_innoextract_failure_leaves_nothing(self):
        os.environ['FAKE_FAIL'] = '1'
        try:
            with self.assertRaisesRegex(g.Failed, 'Not a supported Inno Setup installer'):
                g.extract(self.exe, self.dest, False, self.quiet())
        finally:
            del os.environ['FAKE_FAIL']
        self.assertEqual(os.listdir(self.dest), [])

    def test_check_reports_progress(self):
        ctl = self.quiet()
        seen = []
        ctl.progress = lambda f, current=None: seen.append(f)
        self.assertIn(f'{len(GAME + SUPPORT + OTHER)} files', g.check(self.exe, ctl))
        self.assertEqual(seen, sorted(seen))
        self.assertEqual(seen[-1], 1.0)


class Window(Base):
    """The page and its API, through the script run as players run it."""

    def setUp(self):
        super().setUp()
        os.environ['FAKE_DELAY'] = '0.05'
        self.proc = subprocess.Popen([sys.executable, '-I', TOOL, '--no-window', '--dest', self.dest],
                                     stdout=subprocess.PIPE, text=True)
        for line in self.proc.stdout:
            m = re.search(r'(http://127\.0\.0\.1:\d+)/\?t=(\S+)', line)
            if m:
                self.base, self.token = m.groups()
                break

    def tearDown(self):
        del os.environ['FAKE_DELAY']
        self.proc.terminate()
        self.proc.wait()
        self.proc.stdout.close()
        super().tearDown()

    def call(self, path, body=None, token=None, host=None):
        headers = {'X-Token': self.token if token is None else token, 'Content-Type': 'application/json'}
        if host:
            headers['Host'] = host
        req = urllib.request.Request(self.base + path, headers=headers,
                                     data=None if body is None else json.dumps(body).encode())
        try:
            with urllib.request.urlopen(req, timeout=10) as r:
                return json.loads(r.read())
        except urllib.error.HTTPError as e:
            e.close()
            return {'http': e.code}

    def test_page(self):
        with urllib.request.urlopen(f'{self.base}/?t={self.token}', timeout=10) as r:
            self.assertIn(b'Install Oblivion from your GOG installer', r.read())

    def test_refuses_other_pages(self):
        self.assertEqual(self.call('/api/init', token='wrong'), {'http': 403})
        self.assertEqual(self.call('/api/init', host='attacker.example'), {'http': 403})
        with self.assertRaises(urllib.error.HTTPError):
            urllib.request.urlopen(self.base + '/?t=wrong', timeout=10).close()

    def test_install_through_the_window(self):
        self.assertEqual(self.call('/api/init')['values']['dest'], self.dest)
        bad = self.call('/api/inspect', {'installer': os.path.join(self.dl, 'nope.exe'), 'dest': self.dest})
        self.assertEqual(bad['installer']['kind'], 'bad')
        self.assertTrue(self.call('/api/inspect', {'installer': self.exe, 'dest': self.dest})['installer']['ok'])
        self.assertEqual(self.call('/api/start', {'installer': self.exe, 'dest': self.dest}), {'ok': True})
        seen = []
        for _ in range(600):
            s = self.call('/api/status?since=0')
            seen.append(s['progress'])
            if s['state'] != 'running':
                break
            time.sleep(0.05)
        self.assertEqual(s['state'], 'done', s.get('result'))
        self.assertEqual(seen, sorted(seen))
        self.assertTrue(os.path.isfile(os.path.join(self.dest, 'Data', 'Oblivion.esm')))
        self.assertTrue(self.call('/api/inspect', {'installer': '', 'dest': self.dest})['installed'])


class Package(unittest.TestCase):
    """package_release.py puts the script in the Linux archive, executable, as extract-gog.py."""

    def test_linux_archive(self):
        tmp = tempfile.mkdtemp(prefix='gog-pkg-')
        try:
            root = os.path.join(tmp, 'repo')
            for rel in ('toolchain/tools/package_release.py', 'toolchain/tools/gog_extract.py',
                        'src/ThirdParty/volk/volk.h', 'src/ThirdParty/vma/vk_mem_alloc.h'):
                os.makedirs(os.path.dirname(os.path.join(root, rel)), exist_ok=True)
                shutil.copyfile(os.path.join(ROOT, rel), os.path.join(root, rel))
            shutil.copytree(os.path.join(ROOT, 'toolchain', 'glyphs'), os.path.join(root, 'toolchain', 'glyphs'))
            for rel, data in (('build/linux/Oblivion', 'elf'), ('build/linux-deps/licenses/SDL2-LICENSE.txt', 'l'),
                              ('toolchain/ffmpeg-linux-x86_64/LICENSE.txt', 'l'),
                              ('toolchain/ffmpeg-linux-x86_64/lib/libavcodec.so.61', 'so')):
                os.makedirs(os.path.dirname(os.path.join(root, rel)), exist_ok=True)
                write(os.path.join(root, rel), data)
            bindir = os.path.join(tmp, 'bin')   # strip would reject the stand-in binary
            os.makedirs(bindir)
            write(os.path.join(bindir, 'strip'), '#!/bin/sh\n')
            os.chmod(os.path.join(bindir, 'strip'), 0o755)
            env = dict(os.environ, PATH=bindir + os.pathsep + os.environ.get('PATH', ''))
            subprocess.run([sys.executable, '-I', os.path.join(root, 'toolchain', 'tools', 'package_release.py'),
                            'linux-x86_64', 'test', '--out', os.path.join(tmp, 'dist')],
                           check=True, env=env, stdout=subprocess.DEVNULL)
            with tarfile.open(os.path.join(tmp, 'dist', 'viblivion-test-linux-x86_64.tar.gz')) as t:
                info = t.getmember('extract-gog.py')
                self.assertTrue(info.mode & 0o111, oct(info.mode))
                self.assertEqual(t.extractfile(info).read(), read(TOOL, 'rb'))
                readme = t.extractfile('VIBLIVION-README.txt').read().decode()
                self.assertIn('extract-gog.py', readme)
        finally:
            shutil.rmtree(tmp, ignore_errors=True)


@unittest.skipUnless(os.environ.get('GOG_TEST_REAL_INNOEXTRACT'), 'set GOG_TEST_REAL_INNOEXTRACT=1')
class RealInnoextract(unittest.TestCase):
    def test_found_and_new_enough(self):
        exe = g.find_innoextract()
        self.assertGreaterEqual(g.innoextract_version(exe), (1, 8), exe)


if __name__ == '__main__':
    unittest.main()
