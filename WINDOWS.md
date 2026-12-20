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
