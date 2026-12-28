# The King of Fighters XI (Atomiswave)

A matching decompilation of *The King of Fighters XI* for Sammy's Atomiswave board, and a native PC port
built from the same source.

- **The arcade program.** Compiled with the compiler SNK used, `src/` gives back the program ROM byte for byte.
  All of SNK's code is C (and a little C++): 77 files, none of it copied from the ROM.
- **The PC port.** The same C compiled for Windows. It is not an emulator. It has music, voices, effects, gamepads
  and an options menu.
- **Changed games for the board.** The addresses are the linker's, so the source can be changed and made into a ROM
  that runs on MAME and Flycast.

**No ROMs, graphics, music, voices, SDK or compiler are included. You need your own copy of the game.** What is
here is a reconstruction of the original program, with its tables and texts. See [NOTICE.md](NOTICE.md).

This project was made with the help of an AI, Anthropic's Claude, directed and tested by a person.

## Play

You need `kofxi.exe` ([build it](BUILDING.md#the-pc-port)) and your own `kofxi.zip`, the ROM set that MAME and
Flycast use. Open `kofxi.exe`: if the zip is not next to it, it asks where it is. The first time it takes the game's files out of it.
**F1** opens the options. [PLAYING.md](PLAYING.md) has the keys and the rest.

## Build

| To get | You need | Command |
|---|---|---|
| The PC port for Windows | MinGW-w64 (32 bits), Python 3 | `make -C port windows` |
| The arcade program, byte for byte | your `kofxi.zip`, Sega's Katana SDK R2.00J | `make rom` |
| A changed ROM | the same | `make mod` |

[BUILDING.md](BUILDING.md) has every step.

| File | SHA-1 |
|---|---|
| `ax3201p01.fmem1`, the program ROM | `cce3897b104f5d923d8136485fc80eb9717ff4b5` |
| The program inside it, decrypted (1,189,920 bytes) | `71bd9ce3108ce2c9f6858d82e5e0339786f5fdff` |

## What is where

| Folder | |
|---|---|
| `src/game` | SNK's code: the fighters, the computer player, the stages, the menus |
| `src/boot` | the start-up, assembly in the original too |
| `atomiswave` | the board's libraries, as matching source, and the tools that read Hitachi's objects |
| `port` | what takes the place of Sega's libraries and of the board on a PC |
| `tools`, `config` | the build, and the tools the decompilation was made with |
| `docs` | [the program](docs/program.md), [matching SHC's code](docs/matching.md), [the port](docs/port.md) |

The names are ours, and say what the code does (`sound_play`, `fighter_turn`); `config/names.tsv` has where each function is. What is
only told apart by its number in a table keeps it (`action_class_12`), and the variables still without a name are called by their address,
`g_` and eight digits. For a better name: `tools/names.py --rename sound_play a_better_name`.

## What is missing

In the port: systems other than Windows. On Linux it builds without a window, for tests.

## Credit

- gibletto's [mvc2-naomi-dc](https://github.com/gibletto/mvc2-naomi-dc): our `syChain.c` follows its version of that
  module. It also showed the way: linking Sega's libraries as they are and writing only the rest.
- ez2torta found out that the kit is Katana R2.00J and the compiler SHC 5.1 Release 13, and SNK's options, and
  worked on part of the board's library (`sx_Coin`, `sx_Credit`, `sx_Gun`, `sx_Input` and others) and on two of the
  tools (`shcmatch.py`, `linkcheck.py`). They are here with their author's permission.
- The Sonic Adventure 2 decompilation, [reshaped/sonic-adventure-2](https://github.com/reshaped/sonic-adventure-2),
  showed how one function of `sg_exck.c` was laid out.
- The facts about the board come from MAME and Flycast. The ROM's cipher was worked out by Andreas Naive and
  Olivier Galibert.
- [wibo](https://github.com/decompals/wibo) runs Hitachi's tools on Linux.

## License

[AGPL-3.0](../LICENSE) for what the authors of this repository wrote. [NOTICE.md](NOTICE.md) says what it does not cover.

If you share it, or something based on it, you must credit it: [the terms](../NOTICE.md#credit-additional-terms).