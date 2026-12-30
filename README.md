# Phase Distorter

**An EarthBound / Mother 2 PC port, written in C++20.**

Phase Distorter brings EarthBound (US, English) and Mother 2 (Japanese) to a
native desktop application for Linux, Windows, and MacOS. It includes keyboard and
controller input, audio, persistent saves, a Settings window, and
widescreen presentation with offscreen actor preloading.

Version **0.6** is a development release. The default gameplay path runs each
game's compiled program. An experimental `--native-session N` route continues
a battery-save slot using the native engine; full native integration remains
in progress. Both paths use assets imported from the player's own supported ROM.
ROMs and extracted gameplay asset packs are not included. You must supply your
own copy before playing. The launcher and window icons derive from the provided
Saturn artwork.

[v0.6 patch notes](releases/Phase-Distorter-0.6-patch-notes.md) · [Screenshots](#screenshots) · [Installation](#installation) · [ROM setup](#first-launch-and-rom-setup) ·
[Controls](#controls-and-display) · [Building](#building-from-source) ·
[Saves](#saves-settings-and-updating) · [Troubleshooting](#troubleshooting)

## Changes since 0.5

Download [version 0.6](https://github.com/TheRunaway5/Phase-Distorter/releases/tag/0.6) for Windows, Linux or macOS.

* Widescreen room loading now handles a stale enemy count after a map reset.
  This fixes missing objects after resting at the Good Night Bench in Dungeon Man.
* Native Continue on Linux now handles menu titles without the crash seen
  when opening Status in the Debian 12 build.
* At 120 FPS the renderer spaces out frames after a slow game update. The
  game and audio clocks keep their original rates.
* **F1 → Display → Integer scaling** centers the largest whole-number
  enlargement that fits, with borders when needed. Turn off the CRT filter
  for sharp pixels. If the window is smaller than the source, the picture
  scales down to fit. You can also pass `--integer-scaling`.
* **F1 → Display → Custom shader** accepts a path or a dropped shader file.
  See the [GLSL guide and example](cpp/docs/custom-shaders.md).
* [Portable mode](#portable-mode) keeps game data with the application.
* Use `--msu-dir PATH` for [local MSU-1 PCM tracks](cpp/docs/msu-audio.md).
  Tracks without a replacement use the game's own audio.
* Use `--party-name 1:George` for an optional [US party display name](cpp/docs/party-names.md)
  of up to six letters. The original save format stays intact.

## Screenshots

Expanded scenery and original pixel art at **16:9, 21:9 and 32:9**, with the
optional CRT filter switched off and on. Each pair captures the same gameplay
frame. Click an image to see it at full resolution and compare the crisp pixels
with CRT softness, scanlines and the aperture grille.

### Widescreen · 16:9

Threed's streets, signs and streetlights in a wider view.

| CRT off | CRT on |
| --- | --- |
| [![Threed at 16:9 with CRT off](docs/screenshots/threed-16x9-no-crt.png)](docs/screenshots/threed-16x9-no-crt.png) | [![Threed at 16:9 with CRT on](docs/screenshots/threed-16x9-crt.png)](docs/screenshots/threed-16x9-crt.png) |

### Ultrawide · 21:9

Twoson's shops, riverside scenery and NPCs across an expanded town view.

| CRT off | CRT on |
| --- | --- |
| [![Twoson at 21:9 with CRT off](docs/screenshots/twoson-21x9-no-crt.png)](docs/screenshots/twoson-21x9-no-crt.png) | [![Twoson at 21:9 with CRT on](docs/screenshots/twoson-21x9-crt.png)](docs/screenshots/twoson-21x9-crt.png) |

### Super ultrawide · 32:9

A sanctuary cave panorama, including the sparkling boss encounter marker.

**CRT off**

[![Sanctuary cave at 32:9 with CRT off](docs/screenshots/sanctuary-32x9-no-crt.png)](docs/screenshots/sanctuary-32x9-no-crt.png)

**CRT on**

[![Sanctuary cave at 32:9 with CRT on](docs/screenshots/sanctuary-32x9-crt.png)](docs/screenshots/sanctuary-32x9-crt.png)

## Installation

### Downloaded a release ZIP?

1. Download the [Windows](https://github.com/TheRunaway5/Phase-Distorter/releases/download/0.6/Phase-Distorter-0.6-windows-x86_64.zip),
   [Linux](https://github.com/TheRunaway5/Phase-Distorter/releases/download/0.6/Phase-Distorter-0.6-linux-x86_64.zip), or
   [universal macOS](https://github.com/TheRunaway5/Phase-Distorter/releases/download/0.6/Phase-Distorter-0.6-macos-universal.zip) ZIP.
2. Use **Extract All** or your archive manager to extract the entire application
   folder. **Do not run the application from inside the ZIP.** Keep its files
   together.
3. On Windows, open **`Phase Distorter.exe`** and keep **`SDL2.dll`** beside it.
   On Linux, open **`Phase Distorter`** and keep **`lib/`** beside it. The supplied
   Linux build needs **glibc 2.36 or newer** and desktop OpenGL. On macOS 11 or
   newer, drag **Phase Distorter.app** to Applications. It includes Apple silicon
   and Intel code plus SDL2, and uses the macOS OpenGL framework. The app is
   ad-hoc signed, without Developer ID signing or notarization; the first launch
   may require **Privacy & Security → Open Anyway**.
4. If ROM setup appears, import your own supported EarthBound or Mother 2 ROM.
   A previous import in your external user-data directory can skip this step;
   no ROM or imported asset pack is included in the download.
5. During play, use **Settings (F1) → Assets** to switch games or manage their
   default caches. Save in-game before switching. **Fullscreen (F11)** and the
   other display settings are available from the gameplay bar.
6. Use the game's normal save mechanism and exit normally. Saves live outside
   the extracted folder. Back up your `.srm` files before updating, then extract
   the next release into a fresh folder; see [save locations](#saves-settings-and-updating).

Platform archives are stored only in **`releases/`**:

| Package | Contents |
| --- | --- |
| `releases/Phase-Distorter-0.6-windows-x86_64.zip` | Native Windows application, SDL2 runtime, optional shortcut setup, instructions and licenses |
| `releases/Phase-Distorter-0.6-linux-x86_64.zip` | Native Linux application with private C++ support, SDL2 runtime, optional menu setup, instructions and licenses |
| `releases/Phase-Distorter-0.6-macos-universal.zip` | Universal macOS app for Apple silicon and Intel with SDL2, instructions and licenses |

Each ZIP contains one fresh application folder:
`Phase-Distorter-0.6-windows-x86_64/` or
`Phase-Distorter-0.6-linux-x86_64/`. Extract the entire ZIP and open the native
application inside that folder. These runnable packages
contain the required application files but no ROMs, imported gameplay asset
packs, saves, or source/build trees. Supply your own supported ROM on first
launch. Each ZIP includes `README.txt`, a file manifest and checksums;
`releases/SHA256SUMS` records the archive hashes, including retained older versions.

For the repository-style executable layout, download the
[combined v0.6 launcher ZIP](releases/Phase-Distorter-0.6-launchers-multiarch.zip)
and extract its versioned application folder.
It includes all three platforms, `launch.sh` / `launch.bat`, runtimes and shortcut
setup. macOS users open the included `Phase Distorter.app`. The repository
`launchers/` folder contains the v0.6 Windows and Linux binaries.
Each v0.6 bundle includes `VERSION` and `PATCH-NOTES.md`.

### Running from the source repository

Download this repository as a ZIP and extract it, or clone it if you also want
the full source snapshot. Keep the directory structure intact. The supplied
native applications live in **`launchers/linux/bin/eb_cpp`** and
**`launchers/windows/bin/eb_cpp.exe`**. Open the appropriate executable directly,
or use `./launch.sh` on Linux or `launch.bat` on Windows; those scripts prefer a
local build when one exists. Windows keeps `SDL2.dll` in the same `bin/` folder;
Linux libraries and their notices live in `launchers/linux/lib/`.

The root `install-linux.sh` and `install-shortcuts.vbs` scripts also support this
layout. The platform instructions and play commands below refer to an extracted
release ZIP, where the executable is named `Phase Distorter` or
`Phase Distorter.exe`. Source-build commands start from the repository folder
containing this README.

### Windows (x86-64)

1. Put the extracted folder somewhere convenient, such as
   `C:\Games\PhaseDistorter`.
2. Double-click **`Phase Distorter.exe`**.
3. Complete the ROM import described below.

Keep the supplied **`SDL2.dll`** beside **`Phase Distorter.exe`** in the top-level
folder. To select a game explicitly, use `--game earthbound` for English or
`--game mother2` for Japanese; for example, from Command Prompt:

```bat
"Phase Distorter.exe" --game mother2
```

You can create a desktop shortcut directly to the executable. Optional
**`install-shortcuts.vbs`** setup can also be double-clicked to create Desktop
and Start Menu shortcuts with the Saturn icon; those shortcuts target the
native executable. Keep the project folder in place, or rerun setup after
moving it. The supplied Windows executable has been tested under Wine;
native Windows testing remains outstanding.

### Linux (x86-64)

The supplied binary requires **glibc 2.36 or newer**, desktop OpenGL support,
and your system's desktop graphics/window/audio libraries. SDL2 2.32.10 is
supplied in **`lib/`**; keep that directory beside the executable. C++ support
is linked privately into the application, allowing graphics drivers to load
their own system runtime. Graphics drivers and glibc remain system components.
This baseline also covers glibc 2.37 hosts; physical Steam Deck acceptance
remains unverified. Use the [Linux source build](#linux-build) for older systems.

Open **`Phase Distorter`** directly from your file manager. If extraction removed
its executable permission, enable that permission in the file's properties or
run the following in a terminal:

```sh
chmod +x "Phase Distorter"
"./Phase Distorter"
```

Use `--game earthbound` for English or `--game mother2` for Japanese, such as
`"./Phase Distorter" --game mother2`. Install the appropriate OpenGL graphics
driver and missing system desktop libraries through your distribution's package
manager if needed.

To add **Phase Distorter** with its Saturn icon to your application menu, run:

```sh
chmod +x install-linux.sh
./install-linux.sh
```

This optional setup installs a per-user menu entry that runs the native
executable directly, with English/Japanese actions and the icon. It does not
require administrator access. Keep the project folder in place or rerun the
installer after moving it. Both platforms also use the icon on the game window
and Windows embeds it in the executable.

The application remembers the last game selected. The supplied native
executables run the release snapshot. Source builds are separate; run
their executable or install the build as described below.

### Optional developer launch scripts

The existing `launch*.sh` and `launch*.bat` files remain available as developer
shortcuts. They prefer a local executable in `build/cpp/` when present, otherwise
they use the supplied platform package. The `launch-earthbound` and
`launch-mother2` variants select English and Japanese respectively, while the
general variant restores the last selected game. Paths are relative to each
script, and command-line arguments are forwarded to the executable.
`install-shortcuts.bat` remains an optional command-line wrapper for Windows
shortcut setup. None of these scripts is required to play.

## First launch and ROM setup

1. Open **`Phase Distorter`** on Linux or **`Phase Distorter.exe`** on Windows.
2. In the setup window, browse for your own ROM, drag it into the window, or
   enter its path.
3. Select **Import**. Phase Distorter validates the file, extracts the required
   assets to your user-data directory, and starts the game.

Import each game separately to play both. The Japanese version uses Mother 2's
original program, text, fonts, and assets. The two games have separate asset
packs and saves. After a successful import, later launches use the local pack;
the original ROM file is no longer needed at startup. Importing does not alter
the ROM or executable.

Only these retail images are supported. Each is **3,145,728 bytes** without a
copier header; a `.smc` image with an additional 512-byte header is also accepted.
Hashes below refer to the image without that header.

| Game | Language | SHA-256 |
| --- | --- | --- |
| EarthBound (US) | English | `a8fe2226728002786d68c27ddddf0b90a894db52e4dfe268fdf72a68cae5f02e` |
| Mother 2 (Japan) | Japanese | `1f8cfd13177d86b0eb2c8adcf9e1a4f0ec8966fa1583072b65a1b1c0e7961a5d` |

Modified ROMs, translation patches, prototypes, and other revisions are not
supported by this release. ROM download links and game assets are not provided.

Import is also available from the command line. For example, on Linux:

```sh
"./Phase Distorter" --import-rom "/path/to/your/mother2.sfc" --import-only
"./Phase Distorter" --game mother2
```

Or from Windows Command Prompt:

```bat
start /wait "" "Phase Distorter.exe" --import-rom "C:\path\to\your\mother2.sfc" --import-only
"Phase Distorter.exe" --game mother2
```

The Windows import command uses `start /wait` so the GUI application finishes
importing before Command Prompt proceeds to the next command.

Use `--assets "/path/to/game.ebpak"` to choose a different asset-pack location
when importing or playing. An explicitly selected game must match the ROM or
pack supplied. Invalid imports leave an existing valid pack intact.

## Controls and display

| Action | Keyboard | Controller position |
| --- | --- | --- |
| Move | Arrow keys | D-pad / left stick |
| SNES B / A | Z / X | Bottom / right face button |
| SNES Y / X | A / S | Left / top face button |
| SNES L / R | Q / W | Left / right shoulder |
| Start / Select | Enter / Right Shift | Start / Back |
| Settings window | F1 | — |
| Fullscreen | F11 | — |
| Close Settings / quit | Escape | — |

Controller defaults follow button position. On the SNES Nintendo Switch Online
controller, A, B, X, Y, L, R, Select, Start and the D-pad match their SNES buttons.
Open **Settings (F1) → Controller** to see the connected controller and live
button inputs, remap any SNES button, adjust the left-stick deadzone, or restore
defaults. Changes apply immediately and are saved beside the display preferences
in a `.controllers` file; `--no-config` disables saving both sets of preferences.
Closing the window also exits the game. Once a game is loaded, the top bar offers
**Settings (F1)** and **Fullscreen (F11)**. In windowed mode the picture fits below
the bar. In fullscreen the bar hides until the pointer reaches the top edge, then
overlays the picture without resizing it. Settings opens a floating window; while it is open, keyboard and
controller input is captured by the window and the game continues running. The
initial ROM import view appears before gameplay and does not show this bar.

In Settings' **Display** tab, enable widescreen and choose the original
aspect, 4:3, 16:10, 16:9, 21:9, the window's aspect, or a custom ratio. Preferences
persist between desktop sessions. The **Diagnostics** tab shows frame, CPU,
sound, and timing information.

For Steam Deck's [1280×800 display](https://www.steamdeck.com/en/tech), enable
**Widescreen** and select **16:10 (Steam Deck)**. To start in fullscreen with
this ratio, use `--aspect 16:10 --fullscreen` as the Steam launch options, or run:

```sh
"./Phase Distorter" --aspect 16:10 --fullscreen
```

The expanded game view fills the 16:10 screen. Fixed intro artwork keeps its
authored aspect ratio, then returns to the selected view.

The optional **Variable refresh rate (VRR)** checkbox uses native-rate pacing
with vsync, capped below the monitor maximum. Enable VRR in your monitor and
graphics settings first; the checkbox controls application pacing. It defaults
to off and is saved between sessions. `--vrr` / `--no-vrr` override it.
Fixed-refresh 60/120/240 Hz displays use a stable 60 Hz cadence with matching
playback audio. Expensive overworld entity updates also receive extra CPU
capacity. Overworld sprite images use host-managed storage, with nearby NPC
and enemy artwork prepared for wide views. `--original-timing` restores the
original CPU budget, scene timing and sprite storage for comparisons.
See [timing behavior and verification](cpp/docs/timing.md).

**F1 → Debug** provides infinite health and PSI/PP at **999/999**, noclip, and
an **Enemies ignore you** switch that prevents overworld pursuit and contact
battles. **Player does max damage** uses the damage routine's 65,535 maximum
for successful player attacks while preserving immunity and zero-damage rules.
Story battles still work. The searchable teleport picker includes all
**385 named map areas**, including interiors, dungeons and endgame locations,
plus every scripted warp and door landing: **1,472 choices** in total.
Select a destination and press **Teleport now**; the screen fades fully to black
before loading the area, then fades back in. Check Ness, Paula, Jeff and Poo
as desired and press **Apply party**; keep at least one playable member.
Guest companions stay with the party. Teleports and party changes wait until
free movement is available, so close dialogue or finish the current battle.
These are debug actions and can affect saved progress; entering an area does
not complete its story events. Cheat switches reset when restarting or switching
games. See [debug tool details](cpp/docs/debug-tools.md).

**F1 → Debug → Save state snapshots** saves the current moment under a name.
Select a snapshot to load it or delete it with confirmation; **Refresh snapshots**
rereads the list. The list shows names, creation dates and frame numbers and
survives restarts. Loading also restores its cheat switches. Snapshots are kept
separately for EarthBound and Mother 2 and require matching game content.

Widescreen renders additional scenery while preserving the original game
camera, movement and collision. NPC, enemy and prop artwork is prepared around
the selected view independently of gameplay activation. Active actor graphics
remain available past the original screen edges; gameplay keeps its original
activation region and appearance conditions.
PSI effects, including Rockin, fill the wider canvas while targeted effects stay
aligned with their enemy. Battle backgrounds stay wide throughout the exit fade,
and Lumine Hall's scrolling wall text adapts to the wider picture. Forest borders
and the void around caves and rooms extend naturally without forcing the display
camera away from the player. Short road tunnels, including those to Threed and
Fourside, and the desert traffic strip retain camera boundaries; constrained
areas narrower than the selected view use side borders. Command boxes, the
carried-money counter and gameplay windows authored at the left inset follow
the wider view's left edge, keeping their original size. Dialogue and the party
HUD retain their authored positions in the centered native view.

Fixed intro artwork, including **The War Against Giygas!**, uses a centered 4:3
view instead of repeating into the margins. The selected wider view returns
after that scene. Static and palette flashes retain the same card dimensions
and receive temporal smoothing when the photosensitivity filter is enabled.
The Mother 2 logo screen extends its background into the
widescreen margins while keeping the original logo and copyright centered;
the artwork itself is not stretched or repeated.

Pass command-line display options directly to the executable:

```sh
"./Phase Distorter" --game mother2 --debug --aspect 16:9
"./Phase Distorter" --aspect window
"./Phase Distorter" --no-config --no-widescreen
```

In Windows Command Prompt, use `"Phase Distorter.exe"` with the same options.
`--help` lists all options, including frame limits, screenshots, audio capture,
and deterministic input playback.

For a repeatable windowed input run, combine `--input-script FILE` with
`--replay-only`. Physical game buttons are then ignored while window controls
and Settings still work. `--buttons MASK` supplies the initial held state;
script entries replace it at their hardware-frame boundaries. Without
`--replay-only`, physical game buttons combine with scripted or held buttons.

### Imported assets and switching games

Open **Settings → Assets** to see the default EarthBound and Mother 2 asset
caches. **Clear cached assets** asks for confirmation, then removes only that
game's default `earthbound.ebpak` or `mother2.ebpak`. The current game continues
using assets already loaded in memory. Your original ROM, battery saves,
preferences, custom asset-pack paths, and the other game's cache stay intact.
Only regular cache files are cleared; directories and symbolic links are
rejected. Selecting the cleared game with its default cache opens ROM setup
again.

**Switch game** also asks for confirmation and restarts into the chosen game.
Use the game's normal save mechanism first. With normal save persistence
enabled, the current battery RAM is written before restarting. The selected
game loads its own default cache, or opens ROM setup if it has not been
imported. Fullscreen and display preferences carry across the switch.

Intentional selection from this menu uses the chosen game's default cache even
if the application was launched with `--assets` or `EB_ASSET_PACK`. Custom pack
files are never deleted by these controls.

### Optional photosensitivity filter

The **Photosensitivity filter** in **F1 → Display** is **disabled by default**
and works independently of widescreen. It uses the SNES Classic EarthBound
filter's 80% brightness ramp and quantized temporal feedback for PSI and Giygas.
The feedback persists across native frames, including prayer returns; host
redraws do not advance it. Battle backgrounds, effects and widescreen margins
are filtered. Enemy sprites and visible text windows retain their original
colors and brightness, including window borders, fills, and prompts. Moving,
changing or removing enemy artwork leaves no photosensitivity feedback trail.
The original framebuffer remains intact.

The setting is saved with your display preferences. To enable it before the
first game frame, use:

```sh
"./Phase Distorter" --reduce-flashing
```

Use `--no-reduce-flashing` to override a saved enabled setting. The Windows
executable accepts the same flags. `--presentation-screenshot` and `--gl-screenshot` capture
the adjusted image; `--screenshot` retains the original framebuffer for checks.

The pixel processing has been compared directly with the SNES Classic's
EarthBound filter. Separate Wii U output and physical display parity remain
unverified. See [filter behavior and verification](cpp/docs/photosensitivity.md).

Higher frame rates are available under **F1 → Display → Frame rate**: Native, 90–300 FPS, or Uncapped (`--fps 0`). **Direct scene rendering** draws verified overworld backgrounds and sprites at fractional positions without blending completed frames; gameplay and audio retain their original speed. It adds one game frame of visual latency. Battles and unsupported effects retain native frames. Use `--native-frames` to disable smoothing, or `--interpolation` for legacy image-based generation. See [timing and verification](cpp/docs/timing.md).

**F1 → Debug → Experimental frame pacing** can prioritize game updates over extra high-FPS draws. It defaults off, remembers your choice, and may lower displayed FPS. Native frame-rate mode is unaffected.

**CRT Filter** in **F1 → Display** adds a flat CRT-Lottes Fast treatment:
scanlines, aperture-grille phosphor detail and compensated brightness, without
curvature, rounded corners or temporal trails. It works with native and direct
scene rendering, leaves the settings overlay sharp, and is saved separately from
frame rate. It defaults off; use `--crt` or `--no-crt` to override the saved choice.
The public-domain [upstream shader](https://github.com/libretro/glsl-shaders/blob/a8136d8b8b5c6375296f833e7e81efa15ed76f11/crt/shaders/crt-lottes-fast.glsl)
is credited and bundled with the source; the executable embeds its flat adaptation.


## Building from source

The standalone repository contains the C++ implementation and generated C++
program sources for both games. Building requires a **C++20 compiler**, **CMake
3.20 or newer**, **SDL2 development files**, and **desktop OpenGL development
files**. **Python 3 is required by the default test-enabled configuration.**
A game-only build can disable tests and omit Python.

Build from this repository's root using `cmake -S .`, as shown below. No ROM,
assembler, Rust toolchain, or parent source checkout is needed to compile the
standalone version. A ROM is still required for the first asset import before
playing.

### Linux build

On Debian/Ubuntu, install the build and test dependencies:

```sh
sudo apt update
sudo apt install build-essential cmake ninja-build pkg-config python3 libsdl2-dev libgl-dev xvfb
```

Then build, run the tests, and launch:

```sh
chmod +x build-linux.sh
./build-linux.sh -G Ninja
ctest --test-dir build --output-on-failure
./build/cpp/eb_cpp
```

The build script uses four parallel jobs by default. Set
`CMAKE_BUILD_PARALLEL_LEVEL=2` before running it to use fewer jobs. It accepts
additional CMake configuration arguments, such as `-DEB_BUILD_TESTS=OFF`.
After a successful build, it also refreshes `launchers/linux/bin/eb_cpp` from
`build/cpp/eb_cpp`, including when the compiled application is already up to date.

The equivalent direct commands are:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
cmake --build build --target refresh_launchers
```

The freshly built executable is available in both `build/cpp/eb_cpp` and
`launchers/linux/bin/eb_cpp`. Other Linux distributions need the
equivalent compiler, CMake, SDL2, and OpenGL development packages.

### macOS universal build

With Xcode command-line tools, CMake and Python 3 installed, run:

```sh
bash cpp/tools/build-macos.sh
```

This builds a pinned SDL2 runtime and the app for both `arm64` and `x86_64`,
then creates an ad-hoc signed `build/macos-release/Phase Distorter.app` and a
macOS release ZIP. It targets macOS 11 or later and uses native OpenGL.
Run `bash cpp/tools/test-macos-release.sh` to exercise the extracted release.
The GitHub macOS release workflow tests the same universal app on both CPU types.

### Linux release compatibility build

Release maintainers use Debian 12's glibc 2.36 baseline, GCC 12, and the
same SDL2 2.32.10 version. The container definition pins the base image and
checks the SDL source archive hash. Build from the repository root:

```sh
docker build --platform linux/amd64 -t phase-distorter-linux-compat \
  -f cpp/tools/linux-compat.Dockerfile cpp/tools
docker run --rm --user "$(id -u):$(id -g)" --env HOME=/tmp \
  --mount "type=bind,source=$PWD,target=/src" \
  phase-distorter-linux-compat sh -eu -c '
    cmake -S . -B build/linux-glibc236 -G Ninja \
      -DCMAKE_BUILD_TYPE=Release \
      "-DCMAKE_CXX_FLAGS=-march=x86-64 -mtune=generic" \
      -DCMAKE_PREFIX_PATH=/opt/phase-distorter-sdl2 \
      "-DCMAKE_EXE_LINKER_FLAGS=-static-libstdc++ -static-libgcc -Wl,--exclude-libs,ALL"
    cmake --build build/linux-glibc236 --parallel 4
    SDL_AUDIODRIVER=dummy LIBGL_ALWAYS_SOFTWARE=1 \
      ctest --test-dir build/linux-glibc236 --output-on-failure
  '
```

The static C++ runtime is private to the application. This avoids loading an
older shared libstdc++ ahead of a newer system graphics driver's runtime.
A named title command avoids a GCC 12 coroutine-temporary double-free in the
experimental native battle menu. Before packaging, refresh the
launcher from this build and stage SDL2 from `/opt/phase-distorter-sdl2/lib/`
in the same container. Keep runtime provenance and license records current;
use `--linux-static-cxx-runtime` when packaging this build, and record its
provenance separately from the original Linux release. Ordinary
local source builds can continue using their own system libraries.

### Windows build

Install [MSYS2](https://www.msys2.org/) and open its **UCRT64** terminal. Complete
its initial package update, then install the native build tools and SDL2:

```sh
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-SDL2 mingw-w64-ucrt-x86_64-python
```

If the update asks you to close the terminal, reopen UCRT64 and finish updating
before installing the packages. These commands use the native tools described
in [MSYS2's CMake guide](https://www.msys2.org/docs/cmake/) and its
[SDL2 package](https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-SDL2).

Change to the extracted repository folder. For example, a Windows folder at
`C:\Games\PhaseDistorter` is `/c/Games/PhaseDistorter` in this shell:

```sh
cd /c/Games/PhaseDistorter
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
cmake --build build --target refresh_launchers
ctest --test-dir build --output-on-failure
./build/cpp/eb_cpp.exe
```

The `refresh_launchers` target copies `build/cpp/eb_cpp.exe` to
`launchers/windows/bin/eb_cpp.exe` with its matching `SDL2.dll` when SDL2 exposes a
shared-library target. A build made with a different toolchain may need that
toolchain's runtime DLLs when launched outside its shell.

If CMake cannot locate SDL2, add
`-DSDL2_DIR="/path/to/SDL2/lib/cmake/SDL2"` to the configure command. Use SDL2
libraries matching your compiler and architecture.

### Optional installation of a source build

Running either the supplied executable or the executable in `build/cpp/`
requires no separate install step. To prepare a directly runnable source-build
package, use:

```sh
cmake --install build --prefix dist
```

This produces **`dist/Phase Distorter`** on Linux or
**`dist/Phase Distorter.exe`** with its matching **`SDL2.dll`** on Windows.
Open that executable directly. You can choose another writable destination;
for example, on Linux:

```sh
cmake --install build --prefix "$HOME/.local/opt/phase-distorter"
"$HOME/.local/opt/phase-distorter/Phase Distorter"
```

On Windows, use a writable destination such as:

```sh
cmake --install build --prefix "C:/Games/PhaseDistorter-installed"
```

Run `Phase Distorter.exe` from that destination and keep its runtime DLLs beside
it. CMake places the native application at the install prefix and dependency
sources/notices and icons under `share/eb_cpp/`; no shell or batch launcher is
needed. Installation does not bundle your imported assets or saves.

### Tests

```sh
ctest --test-dir build --output-on-failure
```

The eleven default tests do not require game assets. OpenGL and panel tests need
a display; on Linux, CTest uses Xvfb automatically when available. Optional
translation fixtures explicitly skip when their assembler tools are absent.
Those tools are not required to build or run Phase Distorter. Additional
scene/gameplay tools require your own imported pack.

To build only the application and its libraries:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DEB_BUILD_TESTS=OFF
cmake --build build --parallel 4
```

## Saves, settings, and updating

Version 0.6 retains the existing `ebsrc/EarthBoundCpp` application-data location:

| Platform | Default directory |
| --- | --- |
| Windows | `%APPDATA%\ebsrc\EarthBoundCpp\` |
| Linux | `${XDG_DATA_HOME:-$HOME/.local/share}/ebsrc/EarthBoundCpp/` |
| macOS | `~/Library/Application Support/ebsrc/EarthBoundCpp/` |

These are the normal locations chosen by
[SDL's user-data API](https://wiki.libsdl.org/SDL2/SDL_GetPrefPath); the program
prints the selected save path when running.

| File | Purpose |
| --- | --- |
| `earthbound.ebpak` / `mother2.ebpak` | Imported assets for each game |
| `earthbound.srm` / `mother2.srm` | Separate battery-backed game saves |
| `display.cfg` | Display preferences and last selected game |
| `snapshots/earthbound/` / `snapshots/mother2/` | Named save-state snapshots |

Use the game's normal save mechanism, then exit Phase Distorter normally to
write its battery RAM to disk. These are game saves, not emulator save states.
`--save FILE`, `--assets FILE`, and `--config FILE` select custom locations;
`--no-save` and `--no-config` disable the corresponding persistence. Headless
runs do not save SRAM unless a save path is explicitly supplied.

Back up the `.srm` files before updating. Extract a new version into a separate
folder and launch it; the default user-data directory stays outside the project
folder. If using custom paths, keep passing those same paths. Removing the
project folder does not remove default saves, imported packs, or preferences.
A fresh download may therefore play immediately if your external user-data
directory already contains an imported pack from an earlier run. That does not
mean the new directory or release ZIP contains game assets.

### Portable mode

Create an empty file named `portable.txt` beside the
executable, or launch with `--portable`. On macOS put the marker beside the
`.app` bundle. Choose a writable folder. The application creates `portable/`
next to it and uses that folder for imported assets, battery saves, settings,
controller mappings and snapshots. Explicit file paths still take precedence.

Portable mode starts with separate data. To continue an existing game, close
the application, back up the files in the default directory above, and copy
the ones you want into `portable/` with the same layout. When moving or
updating the application, keep the marker and the entire `portable/` folder.
To switch back, remove the marker and omit `--portable`. The application
doesn't copy or merge the two sets of files automatically.

## Troubleshooting

| Problem | What to check |
| --- | --- |
| Import rejects the ROM | Check its supported revision, size, and SHA-256 above. Patched ROMs are unsupported. |
| The game or language does not match | Pass `--game earthbound` or `--game mother2` and use its matching asset pack. Each game requires its own import. |
| Linux reports a missing `GLIBC_*` version | Use the v0.6 Linux ZIP (glibc 2.36 baseline), or build from source on that machine. The original v0.3 ZIP requires glibc 2.43. |
| Linux reports permission denied | Run the `chmod` command in the Linux installation section. |
| Windows reports `SDL2.dll` missing | Restore the matching DLL beside the executable you are running. |
| The window closes immediately | Run the native executable from a terminal or Command Prompt to read the error. |
| Keyboard/gamepad controls stop working | Close Settings with F1 or Escape; it captures physical input while open. |
| Display preferences cause trouble | Launch with `--no-config --no-widescreen` to use the original view for that session. |
| CMake cannot find SDL2 | Install the development package or set `SDL2_DIR` as described above. |

For a Windows startup log, run these commands in Command Prompt:

```bat
start /wait "" "Phase Distorter.exe" > phase-distorter.log 2>&1
type phase-distorter.log
```

## Project status and source layout

Phase Distorter compiles the original game and sound-program instruction sites
into C++ and provides the hardware, display, input, audio, and asset-import
support they need. The release's `generated/` directory is versioned source;
normal builds do not regenerate it. Retail data is supplied only through local
ROM import.

| Location | Contents |
| --- | --- |
| `cpp/` | C++ implementation, tests, tools, documentation, and dependencies |
| `generated/` | Compiled-program C++ sources and import layouts for both games |
| `releases/` | Runnable Windows/Linux ZIPs and archive checksums |
| `launchers/linux/bin/` | Supplied Linux native application |
| `launchers/linux/lib/` | Bundled Linux shared runtimes and their provenance/licenses |
| `launchers/windows/bin/` | Supplied Windows native application and its matching SDL2 DLL |
| `launchers/*/share/` | Platform icons and dependency notices/source |
| `launch*.sh` / `launch*.bat` | Optional developer shortcuts with local-build priority |
| `build-linux.sh` | Linux CMake build helper |
| `install-linux.sh` / `install-shortcuts.vbs` | Optional Saturn-icon menu/desktop shortcut setup targeting the native applications |
| `cpp/resources/` | Derived Saturn platform icons and release instruction templates |
| `SHA256SUMS` | Checksums for the release snapshot |

The port is still in development. Whole-game equivalence and cycle-accurate
hardware behavior have not been established; some timing and intermediate
animation differences remain. See the [verification record](cpp/STATUS.md),
[translation architecture](cpp/TRANSLATION.md), and [release notes](CHANGELOG.md)
for the tested behavior and known limits. The assembler-based development
commands in `cpp/README.md` describe the original development checkout; use this
README's root-level commands for the standalone repository.

For bug reports, include your platform, game/language, version, reproduction
steps, and any terminal error. Do not attach ROMs or extracted game assets.

The implementation includes comments explaining module ownership, hardware
contracts, rendering boundaries, asset validation, and test coverage. Begin with
the [source navigation guide](cpp/docs/source-navigation.md) for module ownership,
original assembly provenance and the CPU register naming crosswalk.
[`desktop_application.cpp`](cpp/src/desktop_application.cpp) composes the run;
[`GameSession`](cpp/include/eb/game_session.hpp) owns simulation without SDL,
[`PresentationPipeline`](cpp/include/eb/presentation_pipeline.hpp) owns picture
history and host pacing, and [`DesktopDisplay`](cpp/include/eb/desktop_display.hpp)
owns the window and input. The scene renderer reads hardware through
[`SceneReadView`](cpp/include/eb/scene_read_view.hpp), while
[`asset_store.hpp`](cpp/include/eb/asset_store.hpp) defines the ROM import boundary.
To regenerate the icons, first place the source artwork at `saturn.png` in the
project root, then run `python3 cpp/tools/make_app_icon.py` with ImageMagick 7's
`magick` command installed. The original artwork file is not required for
ordinary builds, which use the checked-in derived icons.

After updating the native executables in `launchers/*/bin/` and Linux runtimes
in `launchers/linux/lib/`, maintainers can validate and recreate the whitelisted
runnable packages using Python 3:

```sh
python3 cpp/tools/package_release.py --patch-notes releases/Phase-Distorter-0.6-patch-notes.md --linux-static-cxx-runtime --macos-app "build/macos-release/Phase Distorter.app" --include-launchers --check
python3 cpp/tools/package_release.py --patch-notes releases/Phase-Distorter-0.6-patch-notes.md --linux-static-cxx-runtime --macos-app "build/macos-release/Phase Distorter.app" --include-launchers
```

The packager writes versioned archives and the combined launcher snapshot to
this snapshot's `releases/` directory. Platform archives contain the branded
native executable and its runtime dependencies together for direct launching.
The combined folder retains `launchers/` and the root launch/shortcut scripts;
it accepts repeat packaging with identical inputs and rejects changes to an
existing versioned folder. It preserves executable permissions
and records payload hashes relative to each archive's application folder. It excludes working-tree
assets and rejects supported ROMs or imported packs even if renamed. `--check`
validates the inputs without writing archives.

Source attribution and dependency licenses are documented in
[NOTICE.md](NOTICE.md). Phase Distorter is an independent project and is not
affiliated with the original games' rights holders.
