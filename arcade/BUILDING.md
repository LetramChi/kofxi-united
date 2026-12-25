# Building

The PC port and the arcade program are built apart, and each needs different things.

## The PC port

It needs no file of the game. On Linux (Debian, Ubuntu, or WSL on Windows):

    sudo apt install make python3 gcc-multilib gcc-mingw-w64-i686
    make -C port sdl            # once: SDL 3, for the graphics card (cmake, ninja, git and g++-mingw-w64-i686)
    make -C port windows        # build/port-windows/kofxi.exe
    make -C port                # build/port/kofxi: Linux, without a window, for tests

The code is 32-bit and cannot be built as 64-bit: SNK's structures keep addresses in 32 bits.

Checks (the first one needs `python3-pycparser`):

    make -C port check          # the prototypes agree and every variable is in its place
    python3 tests/cart.py       # what reads kofxi.zip
    build/port/kofxi --no-window --random 1 --frames 20000      # with your kofxi.zip in the folder you run it from

## The arcade program

Tested on Linux. You bring:

| What | Where it goes |
|---|---|
| Your `kofxi.zip`, or its `ax3201p01.fmem1` | `rom/` |
| `_SETUP.1` from Sega's Katana SDK R2.00J (SHA-1 `ce6fe367869f2243631ff60337adca140cdbb05b`) | anywhere |
| [wibo](https://github.com/decompals/wibo), to run Hitachi's tools on Linux | anywhere |

    sudo apt install make python3 binutils
    pip install dclimplode                  # to open the SDK's archive
    make SETUP1=path/to/_SETUP.1 sdk        # once: the compiler, libraries and headers, into build/katana
    make WIBO=path/to/wibo rom

It takes a few minutes. It has to end like this:

    build/kofxi_sdk_built.bin: 1189920 bytes desde 8C010000  sha1 71bd9ce3108ce2c9f6858d82e5e0339786f5fdff
    MATCH
    ...
    the same as the original ROM

`build/ax3201p01.fmem1` is the ROM. The SDK's installer is a 16-bit program that does not start on today's Windows;
`make sdk` reads its archive and takes the three folders the build needs.

If you also have the libraries of Katana R10.1 (`C:\katana\Lib`, zipped), `make R10ZIP=path/to/Lib.zip sdk-r10` lets
18 modules more come from a library. The result is the same.

## A changed game

    make WIBO=path/to/wibo mod

makes `build/mod.fmem1` with the example, a line of text at the top of the screen (`SIGNATURE` in
`src/game/credit.c`). For your own changes, put them between `#ifdef NAME` and `#endif` and say where they are:

    make WIBO=path/to/wibo mod DEFINES=NAME FILES="src/game/one.c src/game/two.c"

In a copy of your `kofxi.zip`, put it in the place of `ax3201p01.fmem1`. For now there is room for 224 bytes more
than the original; past that the build stops and says so.
