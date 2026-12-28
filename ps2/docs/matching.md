# Turning a stretch of SNK's code into C

1. **Pick a unit**: a run of functions of SNK's code (docs/executable.md) from `build/census.tsv`. A source file of SNK's is
   contiguous in the executable, so a unit is first and last address of a run of functions; start small and grow it.
2. **Write the C** in `src/game/<name>.c`, one function per census function, named `func_XXXXXXXX` (or the name in
   `config/symbol_addrs.txt`). Globals, other functions and, for now, strings and tables are `extern` with splat's names
   (`D_XXXXXXXX`), until the data is cut into files too.
3. **Compare** while writing: `python3 tools/fmatch.py src/game/<name>.c --builds mwcps2-3.0.1b210-060308` says which
   functions match and where the first difference is; `--side func_XXXXXXXX` puts the executable's words and ours side by
   side. `--builds all` compiles with every build in `tools/mwcc/` (to tell the 3.0.1 builds apart: docs/compiler.md).
4. **Census**: `make census` after changing tools/census.py; the functions splat cuts come from it.
5. **Link it**: add `src/game/<name>.c START END` to `config/units.txt` and run `make`. `tools/build.py` compiles the file,
   checks its code is as long as the range, cuts the assembly around it and links: the executable must still be
   identical (MD5). It prints how much of SNK's code now comes from C.

## Drafts

`src/draft/` holds functions no one has written by hand yet. A program made them: [m2c](https://github.com/matt-kempster/m2c)
turns the assembly into C, small rewrites are tried until it compiles to the same bytes, and those that do are gathered
by address, one file per 4 KB of code (`199000.c`; `199000_2.c` when two functions declare the same thing differently).
They link like any other C, so the executable stays identical, but they are only a start: fields are offsets
(`FIELD(p, s16, 0x100)`), many variables are addresses, and a type may be only one that happens to give the same code. To make them again or try more: clone m2c into
`tools/m2c`, then `tools/draft/draft_first.py`, `draft_sigs.py`, `draft_climb.py MAXSIZE TRIES OUT.json [earlier.json...]` and
`draft_merge.py build/draft/*.json` (results in `build/draft/`; it needs `clang-format`). When a
function is understood it moves to a file of its own under `src/game/`, with names and structures.

Things learnt so far:

- Options: `-O4,p -nostdinc -sdatathreshold 0` (`-O4,p` is level 4 optimising for speed: loops are unrolled 8 times, as
  the checksum loops at 0x2FD2C0 show); build b198, run at fixed addresses (docs/compiler.md; `MWCC_BUILD` picks another).
- Variables that live together are often one structure: written as separate globals, the compiler keeps a value it just
  stored in a register; as members of a structure, it loads it again, as SNK's code does (`McMsg` in `mcmsg.c`).
- A pointer set once and used for several calls is folded into each address unless it is assigned where it is first used
  (`func_00127120(p = D_0115F080, ...)` in `mcard.c`).
- A function that does not match yet stays under `#ifdef NON_MATCHING` at the end of its file (fmatch.py compiles with it,
  the build without it), and its range stays in assembly: the unit ends before it.
- Every function starts on 16 bytes, padded with `nop`; the link puts the padding back (`subalign: 16`).
- `*(int *)1 = 1;` is how SNK stops the program after an error message (an unaligned store: `swr`/`swl` at 1 and 4).
- kofxi-atomiswave's C is the same game: a function's logic often reads the same, only the CPU and compiler differ.
- Local variables whose address is passed (`&result`) get their stack slots in reverse order of declaration: the first
  declared is the highest. Declaring them in the order the slots go down fixes the offsets.
- The libmc functions (`sceMcGetInfo`, `sceMcGetDir`, `sceMcSync`...) are Sony's: names in `config/symbol_addrs.txt`.
  `sceMcTblGetDir` is declared aligned on 64 bytes; without it the stack frame comes out smaller.
- SNK passes the task to go on to as an `int`: the card's message functions take `(int msg, int next)` and the calls
  cast the function (`TASK(f)` in `include/game/mcard.h`). Written as a pointer, the compiler sets the message number
  before the addresses; as an `int`, after them, in the call's delay slot, as SNK's code does. It took the whole card
  code: 9 functions matched once the prototypes changed.
- `switch` compares its cases in the reverse of the order they are written: cases written -1, 0, -2 are tested -2, 0, -1.
- One C file can fill several ranges (several lines in `config/units.txt`): tools/build.py renames each function's
  section after it (tools/elfsections.py) and places the functions one by one, so a function that does not match yet
  stays in assembly between two ranges of the same file. The build checks every function sits where the original has it.
- Branches that jump to a branch (`b` to a `b` to the end) come from a `return` after an `if`/`else` whose other branch
  goes back round the loop (0x2FF470, case -2); with `break` the compiler folds them.
- A `switch` lays out its cases in the order written, but tests them in the reverse order. A case whose code comes
  after all the others (after `default`) is usually `case N: break;` with its code after the switch (card_find_save).
- `$at` against `$v0` in a comparison says how it was written. `a >= b` computes into `$v0`; `a > b - 1` or `b <= a`
  (which the compiler turns into "not b > a") uses `$at`: `found > 2`, not `found >= 3` (0x2FEA80); `size <=
  block->size`, not `block->size >= size` (0x156070). Swap the sides before trying anything else.
- A local used again for something else changes the registers of its first use: 0x156140 matches only when the loop's
  `next` also holds `block->next` afterwards.
- `if (x) return a; return b;` and `if (x) v = a; return v;` differ in the last branch (`bnel` against `bne`).
- The order in which locals are declared, with no value at the declaration, decides registers when nothing else does:
  the checksums (0x2FD2C0) match with `i, j, p, q` declared first and set afterwards. Worth trying every order.
- An array inside a structure, read through a pointer kept in a local (`S *q = (void *)a; q->e[i].x`), adds index + base;
  through a cast in the expression, or a pointer to the element, base + index.
- A small local passed by address sits at the end of its word (`0x1F($sp)`); at its start (`0x1C`), it is an array.

## What usually separates the arcade's C from the PS2's

When a function of kofxi-atomiswave does not match, in the order worth trying (`tools/arcade/ed.py` applies an edit and keeps
it only if no other function of the file is lost):

- Code added for the PS2: a check of the mode or of "no teams" (docs/ps2-differences.md). A block of the original with no
  counterpart in ours is almost always this.
- The type of a parameter: `andi`/`dsll32` before a call that the original does not have (or the reverse) means the
  prototype's type is another. Change it in the prototype, the definition and the variable passed, all at once.
- `lh`/`lhu`, `lb`/`lbu`: the field's sign. `lw` where ours has `lh`: the field is an int.
- `& ~0x40` keeps the constant in a register; `& 0xFFBF` does not.
- `(1 << i) << 2`, not `1 << (i + 2)`; `g & (1 << i)`, not `(1 << i) & g`: the order of the operands shows.
- `f(x); if (r)` against `if (r = f(x))`; `if (a) {...} else if (b) {...}` against `if (a && ...)`.
- The order of a call's arguments: floats and integers go to separate registers, so a prototype with the floats in another place
  still works, but the scheduler shows it.
- `float sqrtf(float);` is compiled to `sqrt.s`.
- A loop over a table whose address ours keeps in a register for later loops: the original walked a pointer.

## Found on 22 December 2026

- **Variable arguments.** The toolchain's macros, now in `include/game/lib.h`: `va_start` is `__builtin_next_arg(last)` less
  8 bytes for each register the named arguments left free (`__builtin_args_info(2)` counts the ones taken), and `va_arg` is
  `*(type *)((ap += 8) - 8)`. The form of `va_arg` matters: as `(ap += 8, *(type *)(ap - 8))` the steps are folded together.
  The action commands (`actcmd.c`) read their arguments through the same `va_list`.
- `x > 4` and `x >= 5` give different code (`slti $at` and `slti $v0`).
- `a += v` and `a = v + a` give different code when `a` is a short.
- The place of a declaration decides its register. Moving the `unsigned short` variables of a function to the end of the
  list was enough for `script_cmd_owner_action_by_stance`.
- A variable wider than the one it is copied to leaves an `andi` at the copy: `unsigned short c; unsigned char k = c;`.
- One struct on the arcade can be several variables here (`backup.c`). A function can match alone and still fail once linked:
  the build is the check that counts.
- A variable declared `int` and read as `(short)x` is read again after a store through a pointer to the same kind of
  struct; declared `short` it is not (`draw_stage_quad`).
- Loops over the partners' tasks run to `g_game_settings == 1 ? 8 : 16`, not to 8.
- `flag = f(); if (flag)` keeps the `andi` that `if (f())` loses when `f` returns an `unsigned char`.
- **Calls without a prototype.** SNK's PS2 files often call a function without declaring it, and C then passes each `float` as a
  `double`: the code calls `0x1224C0` (`fptodp`) for each one and hands it over in an integer register. The declaration has to
  be `void f();`. This is what looked like a conversion to `unsigned long` before.
- A counter and the array it counts, when the counter is read again after storing in the array, are one struct
  (`motion.c`'s two queues).
- `n + a + i` and `i + (n + a)` give different loops: the first is computed each time, the second is stepped.

## Found on 23 December 2026

- **The size of the file.** The compiler gives some functions other registers when the source file (without what it includes)
  goes over certain sizes: `name_entry_side` matches from 32768 bytes on, `character_load` between some 130 and 390 KB. A good part of
  the last functions only match from 160000 bytes on (`gauge.c`, `ribbon.c`, `team.c`...). Where the
  text is does not matter: a comment at the end of the file is enough. SNK's files were longer than ours. `config/source_sizes.txt`
  gives a file a least size, and `tools/build.py` compiles it from a copy with a comment at its end.
- Early exits written as `if (a || (b && c)) return;` can leave `b; nop` and dead copies of instructions all over the function: the
  last clean-up is not done. One `if (...) return;` for each test is what the original has (`clip_sprite_draw_scaled`).
- `x -= d; f(x);` does not extend a `short` again before the subtraction, as `f(x - d)` does.

## The folder it is compiled in

The compiler also takes other registers when the names of its folders are longer or shorter: `nameentry.c` matched in one folder and
not in another. So `tools/build.py` runs it from copies in `/tmp/kofxi-ps2-compile` and `/tmp/kp`, whose names are as long as those of
the folders where every file was found to match. With that the repository can be anywhere. (On Windows it is run where it is.)
