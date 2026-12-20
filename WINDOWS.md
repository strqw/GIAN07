# GIAN07 Windows build

After generating the solution, open build/GIAN07.slnx in Visual Studio 2026. Select Win32 and Release or Debug, then run GIAN07. This build uses a fixed 1200x900 client area scaled from 640x480 with an 8-bit DirectDraw backbuffer and GDI presentation. The 16-bit mode switch is disabled. Use Alt+F4 to exit.

Before building, copy ENEMY.DAT, GRAPH.DAT, Graph2.DAT, MUSIC.DAT and SOUND.DAT from your own installation into the repository root. These files are excluded from Git.

To generate from a Visual Studio developer prompt in this directory:

    cmake -S . -B build -G "Visual Studio 18 2026" -A Win32
    cmake --build build --config Release
    ctest --test-dir build -C Release --output-on-failure

Source is from https://github.com/pbghogehoge/ssg at 7dcab4f00881e7d9211b3f9d4229a78fe9a509e9. See LICENSE and README.md. MAIN/MAIN.CPP and GIAN07/BOSS.CPP have corrected include paths. The game logic is unchanged. DirectXUTYs/LZ_UTY.cpp and .h implement missing archive and bitstream functions. Native.cpp and MtoB.h provide screenshot support and modern SDK linkage to system DirectInput. New replay files use literal-only compression. Replay compatibility with the old client has not been tested.

Keep the five original DAT files in the project root. Builds copy them alongside the executable. Game data came from the supplied client and is separate from the source license. No client executables, third-party wrappers, previous scores or configuration files are required. Japanese text may appear garbled under a non-Japanese system ANSI code page.

## Optional 2001 music

Run `python Music2001.py` before building to install the 19 SC-88Pro arrangements from [ZUN's MIDI archive](https://www16.big.or.jp/~zun/html/music_old.html). The script verifies each download, preserves the original name-entry tune and saves the unmodified archive as `MUSIC.original.DAT`. To restore the original soundtrack, copy that backup over `MUSIC.DAT` and build again.

## MP3 music

Sound → Music cycles through Off, MIDI and MP3. Use the Shuusou Gyoku recordings from [the SC-88Pro album](https://downloads.khinsider.com/game-soundtracks/album/touhou-zun-s-sc-88pro-midis) in MP3/ before configuring. Disc 7 (arranged) tracks 01–18 map to 01.mp3–18.mp3. Use disc 7 track 20 (Herselves) as 19.mp3 and disc 2 track 20 (Titled Maid) as 20.mp3. Disc 7 track 19 is an alternate Ancients edit. The build copies that folder next to the executable. Fresh configurations select MP3 when all twenty files exist. Existing settings are retained.

Windows MCI plays and repeats each recording. Music room tempo, device switching and note displays are MIDI-specific. Keep MUSIC.DAT for track metadata and MIDI playback. Audio files are excluded from Git.

## Volume

In Sound / Music, select BGM Volume or SFX Volume and use Left or Right to adjust by 5%. Both settings are saved on normal exit. MIDI channel levels and MP3 fades follow the BGM setting. SFX uses the DirectSound attenuation curve from Kioh Gyoku's NewPBGLib/DIRECTX/SOUND/DSTable.cpp.
