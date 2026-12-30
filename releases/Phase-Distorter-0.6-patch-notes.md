# Phase Distorter 0.6

For Windows x86-64, Linux x86-64 and macOS 11 or later on Apple silicon and Intel.
Choose the ZIP for your platform. The combined launcher ZIP contains all three.

## Room loading and frame timing

- Fixed a widescreen room reload that could leave NPCs and objects missing after
  enemies were removed. The Good Night Bench and four other objects now remain
  active after resting in Dungeon Man. If an old snapshot already has missing
  objects, reload the room or resume from before the rest.
- Checked that the first-floor Twoson department store clerks stay loaded when
  walking away and returning, including the 16:10 layout. The original Steam
  Deck report still needs confirmation on that hardware.
- Fixed a Linux crash in the experimental Native Continue status screen.
  Equipment and PSI menus now use the same corrected title handling.
- Improved frame spacing at 120 FPS after a slow game update. Game and audio
  clocks keep their original rates. Heavy scenes can still cause spikes.

## Display options

- **F1 → Display → Integer scaling** keeps pixels square and centers the
  largest whole-number enlargement that fits. Expect borders on some displays.
  At 1080p with 16:9 gameplay, the picture is 1592 × 896 at 4×. Disable the
  CRT filter for sharp pixels.
- **F1 → Display → Custom shader** accepts a path or a dropped file. Choose
  **Load / Reload** to apply a single GLSL 1.20 fragment shader. **Clear**
  restores the previous display filter. See the
  [shader guide and example](https://github.com/TheRunaway5/Phase-Distorter/blob/0.6/cpp/docs/custom-shaders.md).

## Optional features

- Create an empty `portable.txt` next to the executable or macOS app, or
  launch with `--portable`. Imported assets, saves, snapshots and settings
  go into a nearby `portable/` folder. Choose a writable location. Back up
  and copy over any existing data you want to keep using.
- `--msu-dir PATH` plays [your own MSU-1 PCM tracks](https://github.com/TheRunaway5/Phase-Distorter/blob/0.6/cpp/docs/msu-audio.md).
  Missing or invalid tracks fall back to the original audio. The 32 kHz mix
  retains sound effects and omits shared echo during replacement playback.
  Loading a snapshot restarts the external track.
- `--party-name 1:George` sets a [US party display name](https://github.com/TheRunaway5/Phase-Distorter/blob/0.6/cpp/docs/party-names.md)
  of up to six letters. Use numbers 1 through 4 and repeat the option for
  other members. The original naming screen and five-letter save fields stay
  intact. Keep the option in a shortcut to reuse it.

## Updating

Back up your saves and extract to a fresh folder. Normal save and asset
locations are unchanged. Supply your own supported EarthBound or Mother 2 ROM.
No game data or replacement soundtrack is bundled. The macOS app is ad-hoc
signed and has no Apple notarization.
