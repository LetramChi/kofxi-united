# kofxi-ps2

A matching decompilation of The King of Fighters XI for PlayStation 2 (Japan, SLPS-25660, v1.03):
the game's executable (`SLPS_256.60`, MD5 `336650d6c0dd2a84dca7910ac134e20d`) rebuilt byte for byte
from C, with the compiler SNK used, Metrowerks CodeWarrior for PlayStation 2 (mwccps2 3.0.1, build 198).
Native ports come later, from that C.

It is the PlayStation 2 sibling of [kofxi-atomiswave](../arcade), the same game on
Sammy's Atomiswave, and works the same way. The native port that plays today, built with a static recompiler, is
kofxi-ps2-port (an earlier port, not public); it goes on as it is until the C here can replace it.

Nothing of SNK's, Sony's, CRI's or Metrowerks' is in this repository. You bring your own disc and
compiler; everything made from them goes to `build/`, which git ignores.

## Where it stands

**All of SNK's code comes from C** (23 Dec 2026: 3,337 functions, 907,352 bytes), compiled with Metrowerks and linked in
place of its assembly; the executable is still identical to the original (MD5):

- `src/game/`, 2,040 functions. Most of it is [kofxi-atomiswave](../arcade)'s C, the
  same program on the arcade board, with the PS2's names, structures and types ([docs/arcade.md](docs/arcade.md)). The
  memory card, the object manager and the added characters' own code were written here.
- `src/draft/`, 1,297 functions that compile to the same bytes. They have names, but their structures are still a program's: a
  start, not finished code. The online mode (0x204000-0x20E000, 0x342000-0x351C90) is here.

Seven of them, for the PS2's vector unit, are assembly inside their C file: instructions C has no way to write
(`src/draft/309000.c`, `309000_2.c`, `30B000_2.c`). The blocks under `NON_MATCHING` in `src/game/` are the arcade's
versions, kept to compare; what is built is the PS2's, in `src/draft/`. Sony's, CRI's and KDDI's libraries, the rest of
the executable, are not decompiled. What is left is to read it: structures and comments for the drafts.

How to add more: [docs/matching.md](docs/matching.md). What the PS2 version changed in the game, as the code shows it:
[docs/ps2-differences.md](docs/ps2-differences.md). Its added characters and stages: [docs/ps2-extras.md](docs/ps2-extras.md).

**Stage 1 done: `make` cuts the executable into assembly and links it back identical to the original** (MD5 matches),
10,728 functions found by the census. The compiler is known: Metrowerks' mwccps2 3.0.1 b198, with which the
first three SNK functions written in C come out byte for byte (`make compiler-check`). SNK's own code is about 907 KB of
the 2.4 MB; the rest is Sony's, CRI's and KDDI's libraries. What the executable is made of (layout, compiler
build, Sony SDK 3.1.0, CRI ADX and Sofdec) is in [docs/executable.md](docs/executable.md). What is here:

- `tools/extract.py` takes `SLPS_256.60` out of your `.iso` (or `.chd`, with MAME's `chdman`) and checks it is
  the original executable. A translated or modded disc (KOF XI International, Mad Gear) is refused: this
  rebuilds the original, and the mods come later as changes to the C.
- `tools/elfinfo.py` shows what the executable is made of: its segments, the strings that name the compiler
  and the libraries, a first count of functions.
- `tools/compiler_id.py` and `tools/fmatch.py` find the compiler: the first by the instructions it favours, the second by
  compiling C with each build and comparing every function with the executable (docs/compiler.md).
- `tools/census.py` finds the functions from the code itself, as in kofxi-atomiswave: from the entry point and the named
  ones, every `jal`, tail calls, switch tables (Metrowerks' `lui`/`addiu`/`addu`/`lw`/`jr`), code pointers in data, and a
  sweep of the gaps (Metrowerks starts each function on 16 bytes). The functions go to splat with their addresses.
- `tools/mkconfig.py` writes splat's configuration from the executable (its headers, the loaded block, .text/.data,
  $gp); `make split` cuts it into assembly with splat, `tools/build.py` assembles and links it back and compares it with
  the original.
- `tools/setup.py` downloads binutils for the R5900, wibo and the compilers into `tools/` (git ignores them).
- `config/symbol_addrs.txt` has every name given to a function or a variable, and its address; `tools/names.py` looks
  them up and changes them everywhere. What has none is still `func_0012A4F0` or `D_009BD9C0`.

## What you need

- Your own image of the Japanese disc (`.iso` or `.chd`), or the `SLPS_256.60` already taken out of it.
- Python 3.10 or newer, and `pip install -r requirements.txt` (splat, spimdisasm, rabbitizer: all MIT).
- `make setup` (`tools/setup.py`): binutils for the R5900 (decompals), wibo to run the Windows compiler on Linux, and the
  builds of Metrowerks' `mwccps2.exe` that decomp.me keeps. See [docs/compiler.md](docs/compiler.md).
- Linux, or WSL on Windows, for `make` (the tools are Python and run on Windows too).

## Use

```
pip install -r requirements.txt
make setup                                             # binutils, wibo, compilers into tools/
make DISC="/mnt/d/2/King of Fighters XI, The (Japan).iso" extract   # takes out and checks the executable
make info                                              # what it is made of, and which compiler build
make                                                   # stage 1: cut, put back together, compare
```

## Stages

See [docs/plan.md](docs/plan.md).

0. **Set up:** extract and check the executable; find out its layout, compiler and libraries.
1. **The cut:** split the executable into assembly (splat) and put it back together byte for byte.
2. **The libraries:** find Sony's libraries (libgraph, libdma, libpad, libmc, libsd...), CRI's (ADX) and Metrowerks' run-time,
   which are linked as they are, and set them apart from SNK's code.
3. **SNK's code as C**, one file at a time, starting where the native port and kofxi-atomiswave need it most:
   fighters, commands, hitboxes, teams, the flow of a match.
4. **100 % matching**: every function from C, no assembly left.
5. **Ports** from the C: Windows first, with the native port's work (menu, training, controls) on top.

## Credits

Made with the help of an AI, Anthropic's Claude, directed and tested by a person.

The names in `config/symbol_addrs.txt` come from the native port's research, which builds on ATG's notes
([KOFXI Mad Gear Edition](https://github.com/ATG213/KOFXI-Mad-Gear-Edition)), odabugs'
[kof-combo-hitboxes](https://github.com/odabugs/kof-combo-hitboxes) and Vans's
[KOF XI International](https://github.com/vans1belmont/kofxi-international). See [docs/sources.md](docs/sources.md).

## License

[AGPL-3.0](../LICENSE), the same as kofxi-atomiswave, for what this project's authors wrote. It does not cover the game:
see [NOTICE.md](NOTICE.md).
If you share it, or something based on it, you must credit it: [the terms](../NOTICE.md#credit-additional-terms).

A fan project, unrelated to SNK or Sony. The King of Fighters XI belongs to its owners.
