# Plan

The same road as kofxi-atomiswave: first a build that gives back the executable byte for byte from assembly, then the
libraries set apart, then SNK's code turned into C one file at a time, checked at every step.

## Stage 0: set up

- [x] Repository, `.gitignore` (nothing of the disc goes in), `extract.py`, `elfinfo.py`.
- [x] First names (`config/symbol_addrs.txt`), from the native port.
- [x] `make info` on the executable: segments, compiler string, libraries named, prologue count (docs/executable.md).
- [x] SHA-1 of the executable in `config/`, next to the MD5.
- [x] The compiler: four builds of `mwccps2` give 2.4.1.01 (docs/compiler.md); `compiler_id.py` narrows them.
- [x] The tools, checked end to end on a test executable compiled with mwccps2: `mkconfig.py`, splat, `build.py`.

## Stage 1: the cut

- [x] `config/splat.yaml`: one segment at `0x100000` (file `0x100`, `0x305700` bytes): code to `0x359C90`, then data,
      .bss from `0x405700`. .rodata and .data are still one block; they get split with the files (stage 2).
- [x] A census of functions, as `census.py` in kofxi-atomiswave: from the entry point, every `jal`, jump tables, code
      pointers in data, and a sweep for what nothing calls. On a test executable it found exactly the functions the
      compiler made (8 of 8: leaf functions only reached through a table, a switch, a tail call, an unused one).
- [x] Assemble everything back and link: the same bytes as the original (MD5), 22 Dec 2026. From here on, `make` checks
      it each time (about a minute).

## Stage 2: the libraries

- [ ] Sony's EE libraries, by signature: the start-up (crt0), libkernl, libgraph, libdma, libvu0, libpad/libpad2,
      libmc, libcdvd, libsd/libsdr, libipu, libmpeg, sif. CRI's ADX (the movies and the sound streams).
      Metrowerks' run-time (MSL C, the division and 64-bit helpers).
- [x] The compiler: a 3.0.1 build of mwccps2 under wibo, `-O4 -sdatathreshold 0`: three SNK functions match
      (`src/check/compiler_check.c`, `make compiler-check`). Which 3.0.1 build: with more functions.
- [x] A first map of who wrote what (docs/executable.md): SNK's code is 0x12E830-0x1A5908,
      0x1A7B70-0x1A7EB8, 0x203C50-0x20ED00 and 0x2FD030-0x3583B8.
- [x] C units in the build (`config/units.txt`, `tools/build.py`): a C file replaces its range of the assembly and the
      executable must stay identical. First one: `src/game/mcard.c` (0x2FD030-0x2FD0B0), 22 Dec 2026.
- [x] The compiler settled: 3.0.1 b198, options `-O4,p`, run at fixed addresses (docs/compiler.md).
- [x] The census's sweep runs until no gap has a function left; numbers in data that fall inside a function already
      followed are not taken for functions (10,728 functions, 94.7 % of the code reached).
- [x] One C file can fill several ranges: functions that do not match yet stay in assembly between them.
- [ ] The exact edges of each library, and the link order of SNK's files.
- [ ] Data in C units: strings, tables and variables cut from the data block into the files that own them.
- [ ] Units: which functions make a source file (the link order, the constants and string pools each file owns).

## Stage 3: SNK's code as C

Priority, where the native port (kofxi-ps2-port) and kofxi-atomiswave meet:

1. The flow: tasks, scenes, the main loop, the memory card (names already in `symbol_addrs.txt`).
   - [x] The memory card, 0x2FD030-0x301110 (22 Dec 2026): saving, loading, formatting, the checks at boot, the save
         at the end of a game, KDDI's network settings. Nothing left in assembly.
   - [x] The object manager and the current task, 0x1559E0-0x1563D0 (22 Dec 2026).
   - [x] The arcade's C (kofxi-atomiswave) compiled with mwccps2 and carried over, 22 Dec 2026 (docs/arcade.md), then the
         PS2's changes put in by hand where they differ (docs/ps2-differences.md): 1,829 functions match; about 80 more are
         in `src/game/` under `NON_MATCHING`, close to it.
   - [x] First drafts of the short functions (`src/draft/`, `tools/draft/`): 546 in use.
   - [x] All of SNK's code from C, the online mode included, 23 Dec 2026: 3,337 functions, 907,352 bytes.
2. Fighters: the player object (0x600 bytes), actions, the motion player, commands, hitboxes.
3. Teams, gauges, the match, the select screens.
4. Drawing, sound, the menus, the rest.

kofxi-atomiswave's C is the guide: the same game, the same names and structures, another CPU (SH-4) and compiler
(Hitachi SHC). A function understood in one is half done in the other.

## Stage 4: 100 % matching - done, 23 Dec 2026

Every function from C. Functions whose C does not match yet stay in assembly with their C next to them (as in
kofxi-atomiswave), so the program always links and is always checked.

## Stage 5: ports

From the C, with the hardware (GS, VU, IOP sound, the disc) replaced by the port's own code, and the native port's
features (menu, training, controls, International's languages) on top.

A later aim: the PS2's added characters and stages in the Atomiswave version. What each one is made of, and what it would
take, is kept in [ps2-extras.md](ps2-extras.md).
