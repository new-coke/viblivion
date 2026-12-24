# viblivion

[![Download](https://img.shields.io/github/v/release/new-coke/viblivion?style=for-the-badge&label=Download&color=6E6E73)](https://github.com/new-coke/viblivion/releases/latest/)  [![Discord](https://img.shields.io/badge/Discord-Join-5865F2?style=for-the-badge&logo=discord&logoColor=white)](https://discord.gg/Uevs4psh8g)

A native 64-bit port of The Elder Scrolls IV: Oblivion (1.2.0416) for Windows, Linux, macOS and Nintendo Switch,
built from a source reconstruction of the original game.

Built on [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno). All
decompilation credit goes to that project.

Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered. No game data
included.

## Highlights

- Native on Windows, Linux and Mac on Vulkan, and a deko3d backend on Switch.
- 64-bit: big mod lists no longer run out of memory.
- Fewer open-world stutters.
- No frame cap, stable physics at any frame rate.
- Video settings apply live, with resolution scale, adaptive resolution and UI scale.
- HDR and anti-aliasing together.
- Controller support in every menu, with an on-screen keyboard and Xbox, PlayStation, Switch or Steam Deck button prompts.
- OBSE script mods work without OBSE. OBSE plugins (.dll) won't load because they patch the original 32-bit exe.
  I'll look to port over the most popular plugins' features.
- 45 to 60 fps handheld on Switch.

## Building

Build steps for every platform, plus debugging and lint, are in the wiki's
[Building the project](https://github.com/new-coke/viblivion/wiki/Building-the-project). Code conventions are in the
[Developer Style Guide](https://github.com/new-coke/viblivion/wiki/Developer-Style-Guide).

## Running

Download your platform's archive from [Releases](https://github.com/new-coke/viblivion/releases). Each has a
VIBLIVION-README.txt with the steps. Windows, Linux and macOS need Vulkan 1.2; the Switch renders on deko3d.

- Windows: extract into your Oblivion folder and run Oblivion64.exe.
- macOS 13.3 or newer: extract into a folder holding the game's Data, run xattr -dr com.apple.quarantine on that folder
  once, then double-click Oblivion64.
- Linux: extract into your Oblivion folder and run ./Oblivion64. Needs glibc 2.35 or newer (Ubuntu 22.04, Debian 12,
  Fedora 36).
- Switch: extract to the SD card root and copy your Data folder to /switch/oblivion/Data. Launch from the Homebrew
  Menu, opened by holding R while starting a game.

Saves, Oblivion.ini and Plugins.txt are the original game's: My Games\Oblivion on Windows, and on Linux the Steam Proton
prefix of a Steam install. Elsewhere they go in the game folder. A folder an earlier build made
(~/.local/share/viblivion, macOS ~/Library/Application Support/viblivion) is still used, and VIBLIVION_USER_DIR
overrides all of these.

## Expanded plugin lists and saves

The game reads classic saves and remaps forms when plugins change order. It keeps the classic save format
through 254 active plugins when all filenames, global data and region weather fit the original limits.
Larger lists, extended FormID handles, filenames over 255 bytes or more than 8,191 globals require version 1.
More than 8,191 region weather entries require version 2. Keep a copy of your classic save before switching
to an extended load order. Older builds and save editors may be unable to read the new formats.

For OBSE scripts, iterate from 0 through `GetNumLoadedMods - 1` with `GetNthActiveModName`.
`GetNthModName` takes a slot number and returns an empty string at the reserved slot 255.
Using it with the same loop skips the last plugin when more than 255 plugins are active.
To look up a plugin form across sessions, save the defining plugin name and the six hexadecimal digits
from `GetLocalFormIDString`, then pass both to `GetFormFromMod`. `GetFormIDString` and
`GetRawFormIDString` return runtime IDs. For a `string_var` named `runtimeKey`, use
`GetFormFromMod "Example.esp" "$runtimeKey"`. An eight-digit `FE` handle belonging to that plugin
in the current session takes priority over a matching local ID. Otherwise the command looks up
the low six digits as a local ID. Handles can refer to different forms after a reload.

## Generated Oblivion LOD and face textures

The engine resolves generated assets automatically when plugins move. For object LOD it
matches a mod's placed references in the world and cell, and can rebuild eligible distant
placements from the active plugins. Face textures are looked up in the defining plugin's
directory. Mod terrain meshes are checked against the active landscape, including flat tiles.
For missing or ambiguous distant terrain, the engine caches a coarse tile built from that
world's landscape elevations, vertex colors, and ground materials for the current session.

## Settings

Most settings change in-game, in the Video and Controls menus. Oblivion.ini keys added by the port:

- [Display] iMaxFPS=0: frame cap, 0 for none
- [Display] bShowFPS=0: show rolling FPS and average frame time in the top-right corner
- [Display] iRefreshRate=0: fullscreen refresh rate in Hz, 0 for the driver default
- [Display] bNativeResolution=1: render at the display's own resolution
- [Display] iSceneScale=100: resolution scale in percent
- [Display] bAdaptiveResolution=0: lower the resolution scale to hold the frame rate
- [Display] fAdaptiveTargetFPS=0: frame rate adaptive resolution holds, 0 for iMaxFPS or else 60
- [Display] iAdaptiveMinScale=60: lowest resolution scale adaptive resolution drops to
- [Display] iUIScale=100: interface size in percent, 75 to 150
- [Display] bShowStats=0: performance overlay, toggled with L + R + Minus on a pad
- [Display] bFSR=0: upscale a scaled scene with AMD FSR instead of bilinear filtering; Switch only, on in its preset
- [Display] iFSRQuality=0: FSR mode, 0 sharpening over a bilinear upscale (about 1 ms a frame), 1 FSR 1's
  edge-adaptive upscale too (about 5 ms, a little more detail); Switch only
- [Display] fFSRSharpness=0.2: FSR sharpening in stops, 0 the sharpest; Switch only
- [Controls] fJoystickLookSensitivity=0.002: stick look sensitivity, apart from the mouse's
- [Controls] fJoystickLookAccelStart=0.5, fJoystickLookAccelTime=0.4: stick look starts at half speed and reaches
  full speed after 0.4 seconds; a time of 0 turns it off
- [Controls] bSwapJoystickLookAxes=0: swap look axes on a joystick that reports them the other way round
- [Controls] bAnalogMovement=1: move at the stick's angle, 0 for the original 8 directions
- [Controls] iConsoleKey=41: the console's key as a DirectInput code (41 is the key left of 1)
- [Controls] MenuTransferOne=001DFF04, MenuTransferAll=002AFF05, MenuDropOne=001DFF08, MenuDropAll=0038FF05: the
  item shortcut modifiers as keyboard, mouse and controller bytes (FF unbound); set in Options > Controls
- [HAVOK] bPhysicsInterpolation=1: fixed-step physics drawn with interpolation, when iUpdateType=0

Controls bound to a raw joystick are stored in the same [Controls] values, in the first byte. Language packs can
translate the port's Controls menu texts in Data\Menus\strings.xml, under keys starting with an underscore.

On Switch, bNativeResolution is 0 and bAdaptiveResolution 1, plus:

- [Switch] bAutoResolution=1: 720p handheld, 1080p docked
- [Switch] iRenderScale=100: percent of that resolution
- [Switch] iHandheldGpuMHz=460: handheld GPU clock

Environment variables the port reads, apart from developer-only ones:

- VIBLIVION_USER_DIR: the folder holding saves, Oblivion.ini and Plugins.txt, in place of the one named above
- VIBLIVION_VOICE_DEBUG=1: log the voice files the lookup tries (DebugView on Windows, stderr on Linux and macOS,
  viblivion.log on Switch)

## Credits

- [gnarlyman](https://github.com/gnarlyman) and [EchoEclipseWolf](https://github.com/EchoEclipseWolf), the project's
  other main developers.
- Everyone else who has contributed a fix or reported a bug.
