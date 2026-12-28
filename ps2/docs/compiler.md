# The compiler

**SNK's code was compiled with a 3.0.1 build of Metrowerks' mwccps2 (2003-2006), at `-O3` or `-O4`**: the first three
functions written in C (`src/check/compiler_check.c`) come out byte for byte with every 3.0.1 build decomp.me keeps
(b44-030325 to b210-060308) and with none of the others (22 Dec 2026, `make compiler-check`). `func_002FD060` (the
memory card's start, `src/game/mcard.c`) then ruled out every 3.0.1 build before b198: **b198-051011, b205-051227 or
b210-060308**, the last three, which fits the game's date (CRI's libraries are built in Nov-Dec 2005). `card_snapshot_differs` then
differed with b210. The last two were told apart by the arcade's C: some functions only match with b198, none only with b205.
**It is b198-051011**, with `-O4,p` (level 4, speed: loops unrolled) and the options below.

**b198 must run at fixed addresses.** It orders some registers by the addresses of its own structures in memory, so with
the random layout Linux gives each process, the same file compiles to different code from one run to the next (which is
why b205 looked better at first). `fmatch.runner()` starts it with `setarch x86_64 -R -L` (no randomisation, memory handed
out upwards): with that the output is always the same, and it is the one that matches the most functions in every file.
`-R` alone also repeats, but gives other registers in a few functions. On Windows this has not been tried: use WSL.

The executable's `.comment` says **MW MIPS C Compiler (2.4.1.01)**, but that is not the compiler of SNK's code: the four
builds that print that version (below) store to globals through `$at` (`lui at, %hi(x)` / `sw rX, %lo(x)(at)`), which
SNK's code does in 0.3-0.5 % of its `lui` (`tools/compiler_id.py`). The comment comes from another object of the link.

How it was found: `tools/fmatch.py` compiles a C file with each build and compares every function with the executable's
bytes, leaving out the fields relocations fill in.

## The builds that print 2.4.1.01 (22 Dec 2026)

Of the 23 builds of `mwccps2.exe` decomp.me keeps for PS2, four print **MW MIPS C Compiler (2.4.1.01)**:

| decomp.me id | Product | Notes |
|---|---|---|
| `mwcps2-2.4-001213` | 2.4.0 Engineering Build 0017 | zeroes a register with `paddub rd, zero, zero` |
| `mwcps2-3.0-011126` | 2.4.5 PlayStation | zeroes with `daddu rd, zero, zero` |
| `mwcps2-3.0.1-020123` | 2.4.5 PlayStation | the same objects as 011126 in the test |
| `mwcps2-3.0.3-020716` | 2.4.5 PlayStation | the same objects as 011126 in the test |

The others print 2.3.1.01 (2.3.3-000906) or 3.0.0 (every 3.0b and 3.0.1bNN build, 2003-2006). (First thought to rule
those out; the code says otherwise, see above.)
`tools/compiler_id.py` counts the two zeroing patterns in the executable, which splits the four in two groups at once.
The test compiles: `-O2 -nostdinc`, run with wibo 0.7.0 on Linux; each build also has its own `asm_r5900_elf.exe`
(and some `mwldps2.exe`).

## All the candidates decomp.me had

decomp.me (`cromper/cromper/compilers.py`, 22 Dec 2026) has these builds of `mwccps2.exe` for PS2:

| decomp.me id | Build date | Notes |
|---|---|---|
| `mwcps2-2.3-991202` | 1999-12-02 | |
| `mwcps2-2.3.3-000906` | 2000-09-06 | |
| `mwcps2-2.4-001213` | 2000-12-13 | the nearest to 2.4.1.01 by number |
| `mwcps2-3.0-011126` | 2001-11-26 | |
| `mwcps2-3.0.1-020123` | 2002-01-23 | |
| `mwcps2-3.0.3-020716` | 2002-07-16 | |
| `mwcps2-3.0b22-020926`, `3.0b38-030307`, `3.0b50-030527`, `3.0b52-030722`, `3.0.1b44-030325` ... `3.0.1b210-060308` | 2002-2006 | report 3.0.0 |

"2.4.1.01" is the compiler's own version string, which does not always follow the product's numbering. To be found
out in stage 2:

1. The strings the compiler leaves in the executable (`make info`) and in each candidate (`mwccps2.exe -version`).
2. Compiling the same small function with each candidate and the usual options (`-O2`, `-O3`, `-sdatathreshold`,
   `-G0`...) until one gives SNK's instructions exactly.

(Written before the first functions were compiled: the answer is above.)

## Running it

`mwccps2.exe` is a Windows program: on Windows it runs as it is, on Linux and macOS under
[wibo](https://github.com/decompals/wibo) (the same as Hitachi's tools in kofxi-atomiswave). It goes in `tools/mwcc/`,
which git ignores: like the disc, you bring it.

## The options, settled

`-O4,p -flag divbyzerocheck -relax_pointers -sdatathreshold 0`. `divbyzerocheck` puts a `break 7` after a division by a
variable, which the original has in 21 of SNK's functions. `tools/arcade/sweep.py` turned some sixty of the compiler's other
switches on and off over the arcade's C (22 Dec 2026): none makes another function match, and most lose some.
