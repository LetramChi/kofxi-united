# The arcade version's C

[kofxi-atomiswave](../../arcade) has all of SNK's code for the Atomiswave in C. The
PlayStation 2 version is the same program carried over: compiled with mwccps2, about half of the arcade's functions give
the PS2's code as they are, and most of the others differ in a few ways that repeat. So that C is where `src/game/` comes
from, except for the files written here (the memory card, the object manager).

## How it is done (`tools/arcade/`)

They are the scripts the work was done with, not a finished tool: they expect the arcade's repository in `/tmp/aw` and
write to `/tmp/x`, where they are copied to be run. `export KOFXI_PS2=` the folder `ps2` of this repository first.

1. `awcomp.py` compiles every arcade file with mwccps2 (`long` is 64 bits there: it becomes `int`).
2. `pair.py`, `exact.py` find the PS2 function each one is most like, and which are equal byte for byte.
3. `resolve.py` learns names from the equal ones: what the arcade calls `member_task_of` is what the PS2 calls at the same
   place, `member_task_of`; so with variables, and with the functions in tables of pointers. `soft.py` does it with the
   ones that are only alike.
4. `tune.py` changes types, then small things of each function, and keeps what makes more functions match.
5. `port.py` writes `src/game/*.c` with the PS2's names and checks each function and each table against the executable;
   `link.py` puts their ranges in `config/units.txt`.

A function that does not match yet is in its file too, under `#ifdef NON_MATCHING`, with its address: the build leaves
the assembly there. The names of fields carry their place on the arcade (`w496`), which is not always the PS2's.

## What changes from the arcade to the PS2

- **The player's block** (`teams`, `0x9BDB50`): 0x248 bytes, 504 on the arcade. Offsets 0-43 the same, 44-55 two more,
  56-83 the same, 84-207 16 more, 208-239 48 more, from 240 on 80 more. The fighter's object is the same in both.
- **Signs.** The SH-4 only loads signed bytes and shorts, so the arcade's C cannot tell; the PS2's code does (`lhu`/`lh`).
- **Arguments of action commands** take 8 bytes each, 4 on the arcade (`SKIP`, `BACK` in `actcmd.c`).
- **Random numbers**: `njRandom()`, from 0 to 1, where the arcade has `rand() / 32768`.
- **The absolute value** is a function of SNK's (`game_fabsf`), not the instruction.
- Sega's libraries are functions with the same names that do the work with Sony's (`njSetTexture`, `syMalloc`, `gdFsOpen`).

## What the second pass of tuning found

- **A type belongs to the whole road a value takes.** A parameter that is `unsigned short` on the PS2 only shows when its
  prototype, its definition and the locals that feed it change together, in every file (`tools/arcade/flow.py`). One at a
  time, each change looks like a step back.
- **Two or three types at once**: a callee's parameter with a field, for example (`tools/arcade/pairs.py`).
- **Members' tasks** are inside the player's block: `teams[i]` + 0x78 + 4 * member, not a table of their own.
- **Early returns**: `if (!x) return 0; else {...}` on the arcade is often `if (x) {... return x;} return 0;` here
  (`shapes` in `tools/arcade/tune2.py`).
- **Twins**: the PS2 keeps copies of a few functions (two random ones, 0x19F120 and 0x19F230, for example) and each caller
  uses one of them. `port.py` reads which from the original's code and gives that caller the right name.

## What the PS2 adds

Large functions that stay a few instructions away mostly have something new in them, which has to be read in the original:

- `D_0092F35A`, `g_game_settings`: read by many fight functions as a way of playing the arcade does not have.
- `D_009E9780`: a mode number. 1, 3 and 5 leave the round another way (`func_0019EAF0`), 7 keeps some of the round's voices
  quiet and skips guard damage, 13 lets two players have the same colours.
- `teams[].l176` and `l208` have 16 entries, not 8.
- Rounding: `a - (b + c)` where the arcade has `a - b - c`; `x & ~n` where it has `x & 0xFF..`.
