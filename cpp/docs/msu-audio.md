# Use local MSU-1 music

Start Phase Distorter with a folder of your own PCM tracks. For example, from
a Linux source build, run

```sh
./build/cpp/eb_cpp --game earthbound --msu-dir "/path/to/my/pack"
```

The same option works with `--game mother2` and `--native-session N`.
Omit it to keep the original soundtrack. No music comes with this feature.

## Prepare a pack

- Put files directly in the selected folder. Name each file by its decimal
  game track ID, for example `175.pcm` or `MyPack-0175.PCM` for the title
  screen. The driver uses IDs 1 through 191. Rename files if your pack uses
  another numbering scheme.
- Use one file per ID. If several match, the first filename in path order
  wins. The game scans the folder at launch.
- Use [MSU-1 PCM files](https://zumi.neocities.org/stuff/msu1_notes/).
  Each file begins with the four ASCII bytes `MSU1` and a little-endian
  32-bit loop position measured in stereo frames from the start of the
  audio. The remaining bytes hold signed 16-bit little-endian stereo at
  44,100 Hz, left channel first. Use a loop position of zero to repeat from
  the start. A position beyond the last frame is invalid.

If a file is missing, unreadable or malformed, the game plays the original
audio for that track. A partial pack is fine. No ROM patch or data file is
required. The option supports soundtrack replacement only. It does not
provide MSU-1 data streaming, video or compatibility with ROM patches.

## What to expect

The sound driver selects the music track, controls the start and stop, and
can request a short or long fade. While a replacement plays, the game
combines its PCM with voices the driver assigns to sound effects. It omits
the shared echo return to avoid replaying the original music. Source
instrument and tempo changes within a song are not applied to the PCM.

The replacement stream follows the 32 kHz game audio clock. Playback and
`--wav` use the same mix. Loading a machine snapshot restarts the selected
PCM track from the beginning. The snapshot retains the original sound
processor state and contains no external PCM data.
