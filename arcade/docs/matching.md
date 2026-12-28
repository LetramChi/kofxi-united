# Matching SNK's C with SHC 5.1 Release 13

What KOF XI's code taught so far, for whoever writes the next file. Options for every SNK file:
`-cpu=sh4 -endian=little -fpu=single -division=cpu -optimize=0 -macsave=0` (`tools/cmatch.py`).

## How to work

    tools/cmatch.py src/game/FILE.c build/kofxi.bin --awsdk atomiswave          # per function
    tools/cmatch.py ... --side | grep '!='                                     # ours | ROM
    tools/sh4dis.py build/kofxi.bin START END --awsdk atomiswave                 # the ROM, named
    tools/cdiff.py src/game/FILE.c build/kofxi.bin --awsdk atomiswave            # only what differs,
                                                                               # aligned (long functions)
    tools/textlines.py build/kofxi.bin START END                               # a menu's text tables as C

A file counts only when every instruction matches, every relocation points where the ROM's does
and its constants match. `make gameobjs` takes such files into the link; `make link-sdk` must
still give the ROM's SHA-1.

## Where one file ends

- `bsr` goes only to a function of the same file (defined before or after); a `jsr` to SNK code
  means another file, or a call through a pointer.
- SHC's register allocator carries its state from one function to the next. A function that is
  right except for which scratch register holds a value usually belongs in the same file as the
  function before it: `game_init` only matches after `board_setup` (`gameinit.c`).
- A file's code starts 4-aligned; a function at an address that is 2 mod 4 is never a file's first.

## How the ROM tells what the C was

- **Array element or variable.** For a test like `if (x & 0x100)` or a store `x = 3`, SHC loads
  an array element's address before the constant, but a plain variable's or a struct member's
  after it. `g_debug_bits[0]` and `g_8C189134[i]` are arrays; `g_backup.s0` (block 1 of the
  backup) is a struct of separate bytes, not `unsigned char[12]`.
- **Member array.** `g_backup.btn[i] = v` loads `v` before the struct's address and adds
  the index to it; a plain array loads its address first. That is how the backup blocks turned
  out to be one struct (`BACKUP`: settings, buttons, two score tables).
- **Struct member or variable.** A plain variable written and then read keeps its address in a
  register; a struct member is loaded again. `g_board_config.mode` is why `BOARD_CONFIG` is a struct.
- **One expression, one address load.** `a != 0 && a != 1 && ...` loads `a`'s address once;
  separate statements load it each time.
- **`&&` or nested `if`.** They compile to the same jumps but leave SHC's registers in a
  different state for what follows: `shot_swap` matches only with nested `if`s.
- **`c++; if (c >= m)` or `if (++c >= m)`.** Same instructions, other registers: as a statement
  of its own, the new value stays in its register and the comparison loads `m` into a fresh
  one (the GAME SETTINGS cursor).
- **`switch` defaults.** An empty `default: break;` is one more `bra` at the end of the switch;
  the ROM shows which switches had one.
- **Short arithmetic.** `(unsigned short)n - 1` reads the low half of `n` (`mov.w`) and adds
  `0xFFFF`; `n - 1` reads the whole word and adds `#-1`.
- **Locals.** The first declared local gets the highest stack offset. Space that nothing uses
  (`long unused[2]`) is still in the frame, and the frame size has to match.
- **Return.** A function with a `return` statement has a second, dead epilogue after it; a
  `void` function shows it too when it ends with an explicit `return;`.
- **Initialised local arrays.** `long a[4] = { 0, 6, 12, 18 };` keeps the values in the file's
  constants (C) and copies them with `quick_evn_mvn` on entry: the constants tell the values.
- **Signed or unsigned.** In `a + b` which operand SHC loads first depends on their types
  (`director.c`: the loader matches only with `unsigned long` base and offset).
- **`(unsigned short)(x - 1)`** with `x` a short member is `mov.w`, then `add` of `0xFFFF`
  from the pool; `(unsigned short)x - 1` is `add #-1`.
- **Float parameters** go in `fr4`, `fr5`... and are saved in the frame in declaration order
  among the others: the stack offsets give the order of int and float parameters.
- **Operand order.** `a ^ b` loads `b` first: the ROM's `xor r2,r3` with `r2` loaded first means
  the C had the other operand on the left.
- **Loops.** `for (i = 0; i < 5; i++)` tests at the bottom with `cmp/ge #5`; `i <= 4` with `cmp/gt`.
- **Structs passed by value.** The size of the copy (`slow_mvn` with `r0`) is `sizeof` the type:
  KOF XI's `SX_SM_COIN` is 7 bytes (atomiswave's has 5). 16-byte records of longs copy with
  `quick_evn_mvn`, 12-byte records of bytes with `slow_mvn`.
- **Variadic calls.** The last named parameter goes on the stack with the rest:
  `sxConfigSetAreas(3, 0, 1, 3)` pushes 3, 1, 0, then the count 3; there is no `r4`.
- **Float sums.** `fadd fr3,fr2` adds into `fr2`, the left operand: when the ROM loads the
  struct member into `fr3` first and the vertex into `fr2`, the C is `p->v[2].x + w->w`.
- **Array of structs or one struct.** `g.v[i].x = ...` adds `i * 12` to the base at the store
  (through `r0`); `g[0].v[i].x = ...` loads the base first and adds `i * 12` before reading the
  value. The globals the sprite task copies its corners into are arrays (`QUAD g[]`).
- **A global struct's field.** `g.b9` folds the field into the literal (`=g+9`, then `@r3`);
  `g[0].b9` loads the base and reads `@(9,r1)`. Most of SNK's global records are arrays read at
  `[0]` (`PLAYER g_teams[]`, `short g_select_time_full[]`): when the ROM loads the base and uses a
  displacement, or loads straight into the register that receives the value (`mov.l =g,r0;
  mov.w @r0,r0`), write `g[0]`. A plain `long` passed to a call loads its address into `r2`
  first (`mov.l =g,r2; mov.l @r2,r4`).
- **`0xFFFF` into a short.** An `unsigned short` result keeps `mov.l =0000FFFF`; a `short` one
  becomes `mov #-1`. Returning the `unsigned short` from a `short` function adds no `extu.w`.
- **Far breaks.** In a switch longer than 4 KB a `break` becomes `mov.l =end; jmp`; the same
  `break` near the end is a `bra`. Nothing to write differently.
- **`else` after `return` or `break`.** The instructions are the same with or without the
  `else`, but the register SHC picks next is not: after `if (a) { ...; return; }` the next
  statement starts the allocator over, while `} else if (b)` / `} else { ... }` carries on from
  the end of the block above. When a statement after such a block is off by one register
  (`r3` for the ROM's `r2`), chain it with `else`. SNK's script runners are written this way
  (dirtask.c).
- **Pointers into scripts.** Reading several fields through a local pointer: a `SCRIPT *`
  reloads the pointer for each field; an `unsigned short *d` read as `d[2]`, `d[3]`... keeps it
  in a register (`mov.w @(4,r2)`, `@(6,r2)`).
- **Pairs of globals.** Two shorts written one after the other (`g_camera`, `g_8C27CAAA`) can be
  one struct (`POS16`): the code is the same, the registers after it are not.
- **Initialised data.** A file's own data (section D) can be written in C and is placed by
  the references to it, like its constants: demo.c defines `char *g_8C128098[] = { "ran_000.lz" }`
  and an `NJS_TEXLIST`. A list read at `[0]` loads straight into the argument register
  (`mov.l =g,r4; mov.l @r4,r4`). The order of the C section follows the source: a literal used
  in a function comes where that function is; a `const` object defined between two functions
  comes there, and its own string after the strings of the data defined before it.
- **Where a file ends, from its constants.** The string literals of initialisers (a `const`
  pointer's text, a data table's file names) come after all of a file's other constants. So
  the first constant after such a string starts the next file even when the code runs on: the
  table `{1, 2, 4, 8, 16}` at 0x8C110528 after demo.c's `"Rannyu_Movie.Mdp"` is select.c's (then called chara.c).
- **A trailing `return;` moves literal pools.** Besides the dead epilogue it leaves after the
  pool, SHC counts it when it decides whether the literals still pending at the end of one
  function can wait for the next one's pool. Without it select.c's `select_start` looked too long
  and the pool of `select_go` came out between the two functions; with it the ROM's layout
  comes back.
- **Floats.** SHC 5.1 reads `0.001f` one step low (0x3A83126E); the ROM has 0x3A83126F, so the
  literal is written `0.0010000001f`.
- **The callee's parameter types show in the caller.** A `short` argument read with
  `mov.w @(d,rn),r0` is moved to another register before the push (`mov r0,r3`); a `long` one is
  pushed from r0. A product going to an `unsigned short` parameter is `mulu.w`, to a `short`
  one `muls.w`. In select.c, giving `batch_add_turned_quad` its `short` parameters fixed the registers of a
  whole call (and the frame then needed one more unused local at the top).
- **Loops to `sizeof a / sizeof a[0]`** compare unsigned (`cmp/hs`) even with a signed index; a
  loop to a plain number compares signed (`cmp/ge`). The same index in the same function can
  show both.
- **A `break;` after the last case is not free.** It still emits a `bra` to the end of the switch,
  and that can move where SHC dumps the literal pool. When the ROM falls out of the last case
  with no jump, leave the `break;` out (select.c, the leader select's debug teams).
- **`(long)` on an unsigned index in a sum** changes the order of the loads: in font.c's
  `message_font_make`, `(long)i + n + a` (with `i` unsigned) loads `n`, `i`, `a` like the ROM; `i + n + a`
  starts from `a`.
- **`} else if (x) {` after `if (!r) { return 0; }`** also fixed the registers of a `syFree`
  block (`message_font_make`), as with the `else` after `return` above.
- **`&&` and nested `if`s** are not the same: after `if (a && b) { x = i; }` SHC reloads `i`,
  after `if (a) { if (b) { x = i; } }` it keeps the register that `b` used (game.c's
  `stage_music`).
- **`if (!f()) break;` and `if (f()) {...}`**: the first is `tst; bf; bra` to the end of the
  switch, the second a plain `bt` over the block. When the ROM jumps over a `bra`, write the
  `break` first (rndload.c `next_stage_picture_load`, `member_files_load`).
- **A run of `return`s**: `if (a) { return 2; } if (b) { return 0; } return 1;` and the
  `else if` chain give the same jumps but not the same registers after them; try both
  (game.c `round_winner`).
- **A field read as an array element** (`f->l1164[4] |= 256` for the flags at 1180) loads the
  constant before the field and the offset twice, as the ROM does; the plain field does not
  (rndload.c `member_change_task`). `&f->x156[0]` and `f->x156` likewise differ in the registers
  after the call they are passed to.
- **Two statements, one variable**: `m = f(); m = m & 3;` keeps the value in `r0`, where
  `m &= 3;` reads it back from the frame.
- **A float constant SHC reads one bit off**: `182.04444f` comes out 0x43360B60, the ROM's
  0x43360B61 (65536/360) needs `182.04445f`.
- **A `bra` to the final `return 0;`** instead of an epilogue of its own means the checks were
  nested `if`s around the rest of the function, not early `return 0;`s (continue.c
  `side_may_continue`). An `&&` chain may also have to be split in two `if`s to give the ROM's
  registers.
- **More floats SHC reads low**: `0.00024414062f` gives 0x397FFFFF; 1/4096 (0x39800000) has to
  be written out in full, `0.000244140625f`.
- **A file's whole data block in C.** When a file's data holds the lists of file names its
  strings come from, the strings only come out in the C section if the data is written in C,
  so continue.c defines its whole 620-byte data block, the tables as plain `unsigned long`
  words copied from the ROM, in address order.
- **The next file can start with no constants.** continue.c's constants end with its
  initialiser strings, and `"FREE PLAY"` comes after them, yet the function that uses it
  (`draw_credits_line`) is reached with `bsr` from `credits_frame`. So the next file starts at
  `credits_frame` (called only with `jsr`), whose first functions use no strings.
- **`x->b == 0` against `!x->b`.** On a byte field the two give the same instructions but not
  the same registers afterwards: credit.c's tests of the credit setting (`set->b0 == 0`,
  `set->b1 != 0`) and of a box's six edges (`r->b8 == 0 && ...`) only match written out.
- **Arguments are evaluated right to left, floats among them.** A draw call whose ROM loads
  `fr7`, `fr6`, `r7`, `r6`, `fr5`, `fr4` in that order has the prototype
  `(void *, void *, float x, float y, long, long, float, float, long, long)`; with the floats
  last the same call loads them in another order (credit.c `draw_cell`).
- **SHC keeps one copy of a string literal per file.** credit.c prints `"FREE PLAY"` twice and
  the C section has it once.
- **Empty functions show as a gap.** credit.c's last drawing function came out 14 bytes short of
  the next one: the ROM has `credit_nothing1(long a) {}` and `credit_nothing2(void) {}` in between.
- **The file end from a pool, again.** `coin_error`'s constants sit right after its `rts`, where
  in one file SHC would have left them for the next function's pool: `credit.c` ends there and
  `demoscr.c` (the demo's script commands) starts at 0x8C0D64FC, its constants after
  `"FREE PLAY"`.
- **A table's real type.** `demo_cmd_free_object` was one register off (`r3` for the ROM's `r2`) with
  `long g_demo_pictures[][3]`; it matches with the pictures' own type, `g_demo_pictures[n].tl.textures`.
- **`q = &a->tl` against `q = a`.** Taking the address of a first member gives the same
  instructions as copying the pointer, but the registers after it differ: demoplay.c's
  `demo_textures_task` matches only with a picture's textures as `{ NJS_TEXLIST tl; long }`.
- **`p = (char *)((long)p + off)` against `p += off`**: same `add`, other registers after it
  (demoplay.c `demo_loads_count`).
- **An `unsigned long` in a sum forgets the index register.** In `i + base`, with `base`
  unsigned, SHC reloads `i` for the next argument, as the ROM; with both signed it reuses the
  register (demoplay.c `demo_texture_tiles`).
- **A bare `return;` in a function that returns a value** leaves whatever was in `r0`
  (demoplay.c `demo_picture_was_read`); `return i;` loads it.
- **Initialiser strings follow the order the tables are defined in**, `const` or not: the
  strings of demoplay.c's `g_8C1315F8` (data) sit between those of two `const` tables, so it
  is defined between them.
- **`if (a && b)` and `if (a) { if (b) {` rotate the registers differently** past the test, though
  the branches are the same: effect.c's `effects_frame` wants five of its tests nested and one
  joined, camera.c's `camera_up_for_jumps` all of them nested.
- **`!x` and `x == 0` in an early return** leave the rotation in a different place for the
  statements after it (demodraw.c wants `w->b172 == 0`), and `&t[i].tl` adds the table's address
  to the offset where `&t[i]` adds the offset to the table's address.
- **`a && b` against nested `if`s also moves a literal pool**: the code is the same length, but the
  pool is flushed two instructions later (picture.c's `draw_picture_tiles`).
- **Two bytes of `0000` between a function's end and the next's start on a multiple of 4** is a
  file boundary too: functions of one file are only aligned to 2 (checks.c and sideflag.c).
- A `switch` through a table on an `unsigned char` widens it (`extu.b`) before the range check;
  without that `extu.b` the variable is a plain `char` (entry.c's `g_story_step`).
- **Globals cleared together are one struct.** leader.c clears 40 bytes at 0x8C368994 with
  `syMemSet` and then writes its longs and bytes one by one; as one `RESULT` struct the
  registers and the literal pools come out as in the ROM, as separate globals they do not.
  A sum of members of one struct is loaded right operand first: the ROM's pool order
  (0x8C3689A8 before 0x8C36899C) needs `r.l8 + r.l20 + ...`, not `r.l20 + r.l8`.
- **An array member stored through a variable index**: `(&r.b34[0])[i] = x;` computes the
  address before `x`, as the ROM does; `r.b34[i] = x;` computes `x` first (leader.c
  `victory_result`).
- **A local table with an initialiser** (`char *names[40] = {...}`) is copied from the C
  section with `quick_mvn`; its strings go with the other initialiser strings at the end of the
  file's C section, after those of the file's data defined earlier in the source (leader.c's
  `g_8C130450` file names come before the menu's fighter names).
- **The value of an assignment as the target**: `(w2 = f)->w0 = w2->w0 + x;` keeps the
  pointer just stored in its register as the place to store to and reads `w2` back for the
  sum, as the ROM does; `w2 = f; w2->w0 = w2->w0 + x;` reads it back twice (chrpal.c
  `helper_start`).
- **Three floats passed as a struct pointer**: `ANG *ang` with `ang->y` and `long *ang` with
  `ang[1]` load the pointer into different registers after a call (chrpal.c `point_turn`).
- **The order of float products**: in `a * b + c * d` SHC loads and multiplies in the order
  written, so each of the eight orders of a two-product sum gives different registers; try
  them one statement at a time, keeping the best, and then two neighbours together (chrpal.c
  `point_turn`, a rotation of six such sums).
- **A `bsr` from a later function marks the same file**: `rndend.c` seemed to end after
  `character_color_byte`, whose pool would not match; `fighter_color_row` calls it with `bsr`, and in the next
  file the pool falls where the ROM has it. A pool that cannot be matched may mean a wrong
  file boundary.
- **A call that should be `bsr` but is `jsr`** in the ROM means the callee is in another
  file, even when it is close enough: that is how `game.c`'s end was found.
- **Jump tables need every case.** SHC makes a `braf` table only when the case labels are
  dense; a table of 17 entries where 6 to 16 go to the default means `case 6:` ... `case 16:`
  are all written before `default:` (rndend.c `scene_after_stage`).
- **An `else` before the last block** costs a `bra` that the ROM may not have: when a branch
  ends in `return`, write what follows without `else`; it can also change the registers of the
  block after it.
- **A default that shares a case** (`case 2: default:`) shows as two branches to the same code.
- **`if (!x)` and `if (x == 0)`** compile to the same instructions, but the block after them
  starts its scratch registers at a different point of the r3/r2/r1 rotation. When a whole
  then-block is off by one register, try the other spelling (select.c has both).
- **`a - b` stored in a `short`** drops the `extu.w` of `b`, since only 16 bits are kept. When the
  ROM extends both operands first, write `(long)(a - b)`.
- **SHC remembers what a register holds.** After `r = expr;` the next statement can use the
  register the value is still in (`f(i, r, 1)` passes r0 without reloading `r`), and a constant
  such as 504 loaded before a branch can be reused after it.
- **`2.0f` loads as `fldi1` + `fadd`.**
- **A constant index into a global array folds into the literal**: `g_8C18F200[1]` loads
  `=8C18F201`, `g_leader_portraits[1]` loads `=8C18EF34`. A store to such an element loads the address
  before the value, unlike a store to a plain variable.
- **`bsr` reaches only ±4 KB.** A call to a function farther away in the same file is a `jsr`
  through the literal pool, like any outside call. A `jsr` is not a file boundary.
- **Where a file ends, found from its data.** The strings that initialize a file's D data go at
  the very end of its C section, after the strings of its functions. So when a D table points at
  strings that sit after a group of functions' strings, that table and those functions are one
  file (select.c: the character select's texture names follow the order select's strings, so
  the character, leader and order selects are one file). The link tells too: a non-zero
  alignment pad in C (`relleno no nulo`) means the file goes on past where we stopped.
- **`&&` against nested `if`s.** With `if (a && b && c) { ... }` the body starts with nothing in
  the registers: a constant tested in `c` is loaded again. With nested `if`s the body can reuse
  it. Also, an `else if` chain whose tests are `&&` chains jumps to the next test on any failure.
- **One file, one prototype.** Once functions are in the same file, a callee and its callers
  share one prototype; take the types the callee's own code shows (a `short` parameter is stored
  with `mov.w`, a `char` with `mov.b`, an `unsigned short` read back with `extu.w`) and check the
  callers still match.
- **The register rotation carries over from one function to the next.** SHC's scratch registers
  (r3, r2, r1) start each function where the previous one left them, so a function that is
  right can come out one register off because of how the one before it ends. player.c's
  `fighter_afterimage` only matched once `fighter_init` above it passed `&p->x1528[0]` instead of
  `p->x1528`. Compiling the function alone tells it apart from a real difference.
- **A far conditional jump is `bt`/`bf` plus `bra`.** `bt`/`bf` reach 256 bytes; past that SHC
  branches over a `bra`. So `tst; bt next; bra end` is often just `if (x) { ... a long body ... }`
  (or nested `if`s), not an empty `if` in an `else if` chain. The two give the same code but not
  the same literal pools: an empty block's `bra` is a place where SHC may dump the pool, a far
  jump's `bra` is not (player.c, `take_command_normal`).
- **Array elements against plain fields.** `p->fl[k] |= c` / `&= c` on a `long` array put the
  constant first and reload the offset for the store; a plain field with `&=` puts the offset
  first. `x = x | c` on a char loads the base twice; `|=` once. A short array's `+= f()` takes the
  offset straight into the register (`mov.w =off,r8`). A struct of short fields that the ROM
  clears with `add #52` for some and `mov #54,r0` for others is an array (`short a52[2][3]`), and
  two loops over 1164+4i and 1176+4i are two `long` arrays, not one.
- **The callee's parameter type decides the extension.** An `unsigned short` passed to a `long`
  parameter gets `extu.w`, to a `short` one nothing; a call with no prototype extends too.
- **`if (x)` against `if (x != 0)`**, like `!x` and `x == 0`, changes the registers of what
  follows. So does the type of an index local (`unsigned long port` against `long port`), and a
  `volatile` local that is stored and never read again (`fighter_voice_frame`).
- **`q = p` against `q = &p->first_field`.** Copying a pointer of the same type lets SHC reuse the
  register; taking the address of the first field keeps the copy apart (`fighter_walk_back_in`).
- **Overlapping fields shift everything after.** When the generated struct gets a field inside
  another one (922 inside the sprite block at 788), every later offset moves; keep the struct
  generator's overlap check on.


- **After a `then` that returns, `else if` and a plain `if` differ.** The code is the same; the
  register rotation after it is not.
- **Pointer arithmetic: `(unsigned long)ptr + n` against `(char *)ptr + n`** loads the operands in
  a different order.
- **A store with a decrement: `g--; a[g] = t;` against `a[--g] = t;`** loads in a different order
  (task.c, `task_give_back`).
- **`sizeof` makes a compare unsigned.** `size + sizeof(BLK) <= b->size` gives `cmp/hi`, with a
  plain `8` it gives `cmp/gt`.
- **`while (1)` against `for (;;)`**: the same loop, but different registers after it
  (`heap_give_back`). A chained store `b = b->next = nb;` is one instruction shorter than two
  statements (`heap_pack`).
- **`&g[i]` against `&g[i].first_field`.** Indexing a global array gives `sts macl,rA; mov.l =g,rB`
  and then `add rB,rA` for `&g[i]` (the product is the destination) but `add rA,rB` for
  `&g[i].field` (the array's address is). So a pointer whose add goes into the array register is
  `(T *)&g[i].first_field` (pad.c, `pad_buttons_clear`).
- **A global array inside a struct allocates differently from a plain one.** pad.c's
  `map[g_backup.btn[k]] = ...` only matched with the backup struct's member array, not with an
  `unsigned short g_8C189134[5]` at the same address. When a global's address falls inside a
  struct already known, use the struct.
- **`if (a && b) x;` against `if (a) { if (b) x; }`**: the same code, different registers after.
  Try the nested form when the rotation is off just after a `&&` (pad.c, `pads_frame`,
  `pad_to_game`).
- **An unused local still takes its slot**: a gap in the frame is a declared, unused variable.
  A local struct shows its size by the gaps too (pad.c's 28-byte port state).
- **`if (x & 0xFF)` against `if ((unsigned char)x)`**: an `unsigned short` field tested by its
  low byte comes out `extu.w; extu.b` only with the mask.
- **A pointer just stored is reused without a reload**, so `(a = p->rec)->x = c;` and
  `a = p->rec; a->x = c;` differ by one reload.
- **A string no code uses still takes its place among the constants.** pad.c's C section has
  "PORT %02d" before the debug screen's strings with nothing pointing at it; a bare
  `"PORT %02d";` statement puts it there and generates no code (an `if (0)` would leave a
  `bra`).
- **`x++; if (x == c)` against `if (++x == c)`**: the first keeps the value in the register it was
  stored from (`extu.b r3,r0`), the second loads it straight into r0 for `cmp/eq #imm`.
- **A macro shows in the rotation.** `if (!(A && B) || !C)` and `if (!A || !B || !C)` give the
  same branches, but the last test of the first gets the next register in the rotation and of
  the second reuses the base. command.c's state tests (`fl[2] & 0x20000 && fl[2] & 0x80000`)
  only matched grouped so.
- **More statements that only move the rotation:** `x == 0` against `!x`; an `else if` after a
  branch that returns or breaks; a dead `break;` after a `continue` in a `case`; `init;
  while (1)` against `for (init;;)`.
- **`default: break;` and an empty `else {}` each leave a `bra`.** A `bra` to the next
  instruction in the ROM is often one of them.
- **No prototype, wider arguments.** A call before the callee is declared promotes `unsigned
  short` and `unsigned char` arguments (`extu`); command.c's `command_read` has none before its
  first call, and is `int`.
- **One-element arrays compute the address first.** A byte field written `c->b30[0] = x` loads
  `c`, adds 30, then computes `x`; a plain field computes `x` first. Fields read with a constant
  index other than 0 use `@(r0,Rn)`.
- **`(v >> 0) & 31`** (a field-extracting macro with shift 0) keeps the word load where `v & 31`
  narrows it to a byte load.
- **`return d = expr;`** stores and returns with the value already in r0, then a second
  epilogue. A non-`void` function ending in `return;` returns whatever r0 holds (command.c's
  `command_check_direction2` returns its callee's result that way).
- **`x = f(); r = x;` against `r = x = f();`**: both store from r0, but only the first reloads `r`
  for the test that follows (command.c's `recovery_entered`).
- **An `else` after a branch that returns keeps the constants of the test.** `if (ch < 35)
  { ...; return 0; } else { ch -= 35; ... }` subtracts the 35 still in r2 (`sub r2,r3`); the
  same code without the `else` reloads it as `add #-35` (`motion_feed`).
- **`if (c) continue;` is a far jump.** `if (a != b) continue;` and `if (!r) continue;` give
  `bt`/`bf` over a `bra` to the loop's end even when it is close; the loop body written inside
  `if (a == b) { ... }` gives a plain `bf` (`throw_escape_entered`).
- **Forward calls in the same file are `bsr`.** A call to a function defined further down still
  becomes a `bsr` once that function is in the file; while it is missing the call is a `jsr`,
  so a partial file differs only there.
- **A global written as `g[0] = x` loads its address first** (`mov.l =g,r2; mov.l @(..),r3;
  mov.l r3,@r2`); a plain `g = x` loads the value first. howto.c's `g_message_tasks` is an array.
- **`m = m & c` against `m &= c`**: same code, but the plain assignment leaves the rotation where
  the next statement starts again at r3 (howto.c's `any_button_held`, the loop increment).
- **Strings in initializers come after the function's other constants.** A function's local
  array initializers (copied with `quick_odd_mvn`/`slow_mvn`...) are placed with its constants,
  but the strings they point to, and those of global tables, follow later, in the order the
  initializers appear; identical strings are stored once. So a global table of file names
  defined just before the function puts its names between the function's initializer blocks
  and the names of its own local arrays (howto.c).
- **`cmp/hs` against a constant is a `sizeof` bound.** A loop `i < 9` on a `long i` compiled
  with `cmp/hs` compares against `sizeof(table) / sizeof(table[0])` (unsigned); the same
  function's `i < 3` uses `cmp/ge` (howto.c's `HOW_TEX`).
- **Varargs pass the last named parameter on the stack.** `f(long a, long b, ...)` gets `a` in r4
  and `b` pushed with the variable arguments (motion.c's `effect_code_start`).
- **Arguments to the right of a nested call** are evaluated first and pushed, then popped into
  r6/r7 after the inner call. A plain variable is not pushed (it is loaded after the call), but
  an array member that decays to a pointer is: motion.c passes `o->unk0`, the fighter's first
  member, where a plain `o` would not match.
- **A function called before its definition, with no prototype, must be defined `int`**
  (`Type mismatch` otherwise), and its arguments get the default promotions.
- **`unsigned short` compares use `cmp/hs` on the sign-extended words** (no `extu.w`); one side
  `long` brings the `extu.w` back.
- **A narrower destination narrows the load**: `q->b49 = a->w32` reads only the low byte of
  `w32`, `m->w0 = m->w60 + m->l64 * 2` reads only the low word of `l64`.
- **A literal pool can land after the next function.** The last constant of motion.c's
  `motion_step_read` sits in the pool after `motion_is_over`'s first `rts`; the match appears only once the
  next function is written.
- **Byte arrays show in `+=`.** An array element's `x += c` reloads the offset for the store
  (`mov #19,r0` twice), a plain field's does not; motion.c's bytes 18-19 are an array and 20-21
  plain fields.
- **A local array keeps nothing in registers.** Two words read into `long v[2]` are each stored
  and reloaded; the same into two plain locals reuse the register (motion.c's `part_cmd_speed_accel`).
- **Globals that are struct members are never kept in registers.** Every read of
  `g_screen_limits_x.left` reloads the address, where a plain global's address register is reused;
  the stage edges, the camera corner and who is at each edge are structs (motion.c's
  `fighters_keep_in_stage`, stage.c's `stage_start`). The literal is the member's own address.
- **An explicit `return;` at the end of a `void` function** leaves the dead second epilogue and
  moves the literal pool to the end of the function; without it SHC may dump the pool after
  an earlier `bra` (stage.c's `stage_of_round`).
- **A byte table indexed by an expression with a call** (`g[j][(r + i) % n + 1]`) computes the
  index first; a struct member `g[j].ids[x]` keeps `&g[j]` in r8 across the call instead.
- **`(unsigned short)v >> 0`**, a byte-extracting macro with shift 0, keeps `extu.w` where a
  plain `(unsigned short)v` narrows to a byte load.
- **Solved later:** motion.c's `fixed_mul` (a 16.16 multiply): an `int` among `long`s, see
  "From closing depth.c, stagedir.c and motion.c".
- **SHC truncates float literals.** It reads the decimal and drops the extra bits toward zero, so
  `11.8f` comes out 0x413CCCCC and `0.001f` 0x3A83126E, where the ROM has the correctly rounded
  0x413CCCCD and 0x3A83126F. Write a decimal just past the value: `11.8000002f`,
  `0.00100000005f` (stage.c). Constant divisions (`1.0f / 1000.0f`) round the same way.
- **`if (c) continue;` against `if (!c) { … }` moves the pool.** Both give the same code when
  the body is long (`bt` over a `bra` to the loop's end), but SHC only counts a real `continue`
  as a place where the literal pool can go. With the body wrapped in an `if`, the pool lands at
  the previous `bra` (the loop's first jump, or the end of a then-branch); with a `continue`, it
  waits for the `continue`. In stage.c's `stage_pieces_make` and `stage_objects_make` the ROM wraps the body.
  The register rotation after that point follows the pool, so fix the pool first.
- **A plain global's address stays in a register across `if`s; a struct member's does not.**
  stage.c's flags word (0x8C2179C4) is reloaded into the next register for every test in the
  ROM, so it is declared as a one-member struct (`STAGEFLAGS`). If a run of tests on one global
  reuses `r3` where the ROM reloads into `r2`, try that first.
- **After a `bsr`, the next register depends on the argument.** With an array member that decays
  (`w->m316`, declared `SMOT m316[1]`) the call still uses up a register and the code after it
  starts at `r1`; with `&w->m316` it starts again at `r3`. stage.c's `stage_objects_make`.
- **A `void` function that ends with an explicit `return;` can put its pool between the two
  epilogues** (`stage_objects_make`), not only after them.
- **Array elements and globals behave differently.** `h[0] & 0x20000000` loads the address
  before the constant and, for `tst #imm`, loads the address straight into `r0`; a plain
  global or a struct member loads the constant first. The debug pad (0x8C18929C) is an array
  (stagedir.c's `debug_stage_menu`).
- **A varargs function with one named parameter gets everything on the stack.** SNK's debug
  print `fixed_font_print(x, y, fmt, ...)` reads all its arguments with `va_arg`; declaring it
  `void fixed_font_print(long x, ...)` pushes them all, as the ROM does.
- **`if (f() != 1) break;`, not `if (f() == 1) { … }`, inside a `switch`**, when the ROM jumps
  straight to the end of the switch (`bt` over a `bra`) instead of to the `break` after the
  body (stagedir.c's loader).
- **Solved later:** stagedir.c's `case 3` constant from `r0`: a dead second `break;` at the end
  of `case 2:`, see "From closing depth.c, stagedir.c and motion.c".
- **`(g + 1)[i]` folds the 1 into the address; `g[i + 1]` adds it to the index.** The ROM's lens
  flare loads `&key[1].a` from the pool and indexes it by `i` (stagedir.c's `lens_flare_task`).
- **Floats in data are truncated too**: `0.74f` → `0.74000001f`, `0.85f` → `0.85000003f`,
  `0.97f` → `0.97000003f`, `0.8f` → `0.80000002f`, `0.6f` → `0.60000003f`,
  `0.4f` → `0.40000001f`. `0.65f`, `0.84f`, `0.9f`, `0.7f` come out right as they are.
- **A pointer into an array member (`&w->f[i]`) loads the base before the index**; `w + i` or
  `&w[i]` on a plain pointer computes the index first (stagedir.c's snow).
- **SHC keeps a float in `fr12` across a call** when the expression needs it after the call
  (`y = cam.y0 + rand() * k`): it saves `fr12` in the prologue, with no `register` keyword.
- **A 2-byte zero before a 4-aligned function is a file boundary.** stobj.c ends at
  0x8C08A56A with a `0000` pad; the movement commands at 0x8C08A56C are a file of their own.
- **A pointer to a struct and a `short *` give different registers.** Reading `f->x`, `f->y`
  through `FIGHTER *` leaves the next comparison in `r3`, as in the ROM; `f[0]`, `f[1]` through
  `short *` moves it to `r2` (stevent.c's `object_cmd_goto_fighters_in_box`). When a whole function is one register
  off from some point on, look at the types of the pointers read just before it.
- **`cmp/hs` on two values loaded with `mov.w` and no `extu`**: cast one side,
  `(unsigned long)a >= b` with both `short` (stevent.c's `object_cmd_goto_after`, `object_cmd_goto_after_random`).
- **Unused locals take their slots.** A frame whose first read lands 2 or 4 bytes below where
  ours does has an unused local declared first (`short w10;` in `object_cmd_child`).
- **`if (a && b) n++; else if (c && d) n++;`** sends a failed `b` to the `else`; nested `if`s
  send it to the end (`object_cmd_goto_fighter_at`).
- **`g.x0 + x` loads `x` first; `x + g.x0` loads the global first** (`object_cmd_place`).
- **A call can be a `jsr` to a function 1.2 KB back in the same file**: `object_child_start` calls
  `object_reset` that way, while `object_event_frame` reaches `object_event_clear` with a `bsr`. A `jsr` there is
  not a file boundary by itself; `object_reset` is in the same file (the next function's
  registers only match after it).
- **A D table's length shows which functions a file has.** The event table at 0x8C12A9F0 has
  61 entries, not 60: the last one points at 0x8C08CEB0, so that command is in stevent.c and
  the next file starts after it. Search the ROM for a function's address to find its table.
- **Floats in data, spelled for SHC.** SHC truncates when it reads a decimal, so write the
  shortest decimal that is at or just above the float's exact value and below the next float:
  `10.6000004f`, `9.8000002f`, `3.70000005f`; `10.4f`, `11.2f` come out right as they are
  (depth.c's table).
- **Two `unsigned char`s are compared without `extu`:** `mov.b` and then `cmp/hi` or `cmp/hs`
  (sign-extended bytes keep their unsigned order). depth.c's `depth_set_row`.
- **`(a & 12) >> 2` gives `shlr2` only when `a` is unsigned**; with `long a` it is `shar`.
- **`z = n * k; z = t[i] - z;` keeps the product in a register and stores it first;**
  `z = t[i] - n * k` loads `t[i]` first, and with `+` becomes an `fmac` (depth.c).
- **Solved later:** depth.c's `depth_next_or` `default:` address in `r2`: a dead `break;` after
  `return z0;`, see "From closing depth.c, stagedir.c and motion.c".
- **Code after a `return` survives only behind a label.** `sprite_is_visible` returns 1 and then
  still has its old test; SHC drops unreachable code unless a label (`skip:`) stands in front
  of it.
- **`g << 3` on a `long *` gives `shll2; shll; shll2`;** `g << 5` on a byte pointer, `g * 32`,
  or `d += g` on a 32-byte struct all give `shll2; shll2; shll` (`sprite_send_rows`).
- **An initialized local runs in declaration order:** `unsigned long col = 0;` declared before
  a `float tbl[16] = {...}` stores 0 before the table is copied from the constants
  (`sprite_draw`).
- **A struct field's address is folded with the offset:** `(g_pixel_blocks + 31) & ~31` loads the
  constant `8C21B21F` from the pool.
- **SHC sorts the terms of a float sum: sums that are not plain locals first, plain locals
  last.** `(float)y[0] + (fy - y[0]) - (fy - y[0]) * g + floor` comes out as `(fy - y) -
  (fy - y) * g + y + floor` whatever the order or brackets in the source. A struct member
  counts as "not plain": with the corners in `struct { short y[4]; short x[4]; } q;` the ROM's
  order (`q.y[0]` first) appears. When float terms come out in another order than the ROM's,
  look for a local that is really a struct (`sprite_draw`).
- **`if (a && b)` and `if (a) { if (b) {` give the same instructions but not the same pool
  position.** `fighter_draw` matched except for a pool one instruction late until
  `if (!(x & A) && !(x & B))` became two nested `if`s. When only a pool is off by an
  instruction, try the other form of the conditions before it.
- **`x == 0` and `!x` can differ by a register** in an `else if` chain (`part->c24.b4 == 0`).
- **`l = expr; switch (l)` keeps the value in `r1`, stores it and copies it to `r0`;**
  `switch (l = expr)` computes it in `r0`.
- **Pointers read with `*(unsigned long *)p; p += 4;` as two statements** load, store, reload
  and add; `*p++` adds first and reads at `-4`. The byte reads of `fighter_draw` use `*p2++`,
  its word and long reads use two statements, on the same `unsigned char *`.
- **A whole-file check matters more than a per-function one**: an explicit `return;` missing
  from `sprite_send_and_draw` (its double epilogue) only showed as the next function starting 10 bytes
  early.
- **A function that starts at an address that is not a multiple of 4 is still the same
  file.** `lnk` aligns each object to 4, so SNK's `fdebug.c` cannot end at 0x8C092DEE or
  0x8C093A22. A file linked before it is whole leaves two zero bytes where the ROM has code;
  such a file carries `@unfinished` in its header and stays out of the link.
- **A copy-pasted twin can keep the original's variable.** `texture_queue2_run` (the second texture
  queue) sets the texture from the *first* queue's records in its case 2; a text substitution
  of the first runner came out 4 bytes short (one pool word less) until that slip was put back.
- **A store through a field's address differs from a plain store**: `*&x->b60 = 0` adds the
  offset to the pointer and stores with `mov.b r3,@r2`; `x->b60 = 0` stores with `@(r0,r3)`.
- **`-p->y + a + b` keeps its `fneg` only through a struct pointer.** With `float *p` and
  `-p[1] + a` SHC turns it into `a - p[1]`. The line helpers take their points as
  `NJS_POINT2 *`.
- **A call to a function defined later in the same file is a `bsr`** only once that function
  is written; until then it compiles to `jsr` and the caller is 8 bytes longer per call. Add
  empty stand-ins in a scratch copy to check the caller first.
- **A pool flushed where the next function could have shared it marks a file's end.**
  `draw_pieces`'s last constants sit right after its `rts` at 0x8C0948F2, and `level_from_setting`
  starts aligned: written in the same file, SHC left those constants for the pool inside the
  next function and the file came out 10 bytes short. `fdebug.c` ends at 0x8C0948FC.
- **Scalars or an array, by how the first one is read.** Past offset 60, `p->ang[0]` adds the
  offset to the pointer (`add #80,r3; mov.l @r3,r1`) and a plain field reads indexed
  (`mov #80,r0; mov.l @(r0,r3),r3`). The pieces' three angles are plain fields, and so is the
  byte at 60 of a sprite's source (`x->b60 = 0` indexed; `*&x->b60 = 0` for the one store that
  goes through its address).
- **`z + a[i].z` and `a[i].z + z` differ when `z` is a float parameter**: SHC loads the left
  operand last. With a converted integer, `a[i].centre.x + (float)x` converts first.
- **Two bytes at fixed places in a frame are an array.** `fixed8_to_float` keeps the high byte at 0
  and the low one at 1; two `unsigned char` locals land at 3 and 2. `unsigned char b[2]` puts
  them where the ROM has them.
- **A function that returns `char` evaluates `*pa - *pb` right to left**; the same returning
  `long` reads `*pa` first (`memory_compare`).
- **A byte parameter shows at the call**: passing an `unsigned char` to a `long` parameter
  adds an `extu.b`; the ROM's calls to `sxCreditSetFlag` have none, so its port is a byte.
- **`fl[2] &= m` reloads the offset for the store, a plain field does not**, and `fl2[0] &= m`
  (index 0 past offset 127) loads indexed and stores through the added address.
- **`n++; if (n >= 32)` and `if (++n >= 32)` differ further down**: the code of the test is
  the same, but the constant loaded right after takes another register (`script_fighter_frame`).
- **A table walked in bytes.** `p += 2; p += k * 2;` on an `unsigned short *` shifts twice;
  the ROM's single `shll2` and its `add #2` before the read come from a `char *` (`p += 4;
  p += k * 4; p += 2; v = *(unsigned short *)p;`).
- **`x >> 16` on a signed long is `shlr16` + `exts.w`**; a `(short)` cast on top adds the
  second `exts.w` (`aim_at_target`'s speed). On an unsigned long it is `shlr16` alone.
- **Two floats that are never reused from a register are an array.** `d20 = a - b; d24 = b - a;`
  keeps `b` in its register for the second line; the ROM reloads it. `float d[2]` does
  (`turn_to_target`), and the branches and pools further down fall into place with it.
- **A short local at an even word of its long is two shorts.** A lone `short x` after pointers
  lands at offset 2 of its slot; at offset 0 there was another short declared before it.
- **The names come from the linker's map, not from what a function seems to do**: 0x8C0FC6A0,
  called with `|y| / |x|` to get an angle, is the library's `acos`.
- **A value just stored is reused from its register only through `&a[0]`.** `st = &o->x[0];
  f(*p, st);` passes the register (`mov r3,r5`); `st = o->x;` reloads it. The same form as an
  argument (`f(&o->x1528[0])`) leaves the rotation where the ROM has it for what follows.
- **Debug points are a `float pt[10]`**, not five `{x, y}`: stored through a struct the values
  come in other registers (`script_cmd_wait_rival_between`).
- **A narrowing argument shows the callee's type.** A `short` local passed to an `unsigned
  char` parameter is loaded with `mov.b`; the ROM's `mov.w` at the call says the parameter is
  a `short`, and the callee's own `mov.b` read is its assignment to a byte.
- **`x += e` evaluates `e` first; `x = (float)x + e` does not.** With a float product on the
  right, the compound form multiplies, then converts `x` and adds (`fadd`); spelled out, SHC
  converts `x` first and folds the product in with `fmac` (`script_cmd_aim_owner`).
- **`b |= (unsigned char)n` on a byte past offset 127** reads the short through its address
  and keeps the byte indexed; without the cast SHC adds the offset to the pointer first.
- **SHC's register rotation carries from one function to the next.** A function that matches
  when compiled first in its file but not in its place is thrown off by something above it,
  not necessarily the function just before (`permute.py --where` shows after which functions
  it comes out right). `partner_frame` was fixed by a dead `return 0;` after the last `return`
  of `memory_compare`: no code, one step of the rotation.
- **Strings in a data initializer go at the end of the file's constants.** "BaseFont.pvr"
  sits right after fdebug.c's own formats, so the texture name that points to it (and the
  data around it, 0x8C12B080-0x8C12B0AF) is fdebug.c's, not record.c's.
- **`x = a - 1` into an `unsigned char` field adds a pooled 255**, not `#-1`.
- **A plain field past offset 127 changed with `+=` goes through its address** (`mov.w X,r0;
  add r0,r3; mov.w @r3`); the first element of an array there goes indexed. For reads it is the
  other way round.
- **A global passed straight as an argument and loaded into the argument register is an
  array element** (`g_round_timer[0]`); a plain global goes through another register first.
- **Of a three-term `&&`, SHC's code for SNK's source nests the first term only**: `if (a) { if
  (b && c) {...} }` (`script_wait_action`); fully nested or flat both differ.
- **The census can miss a function**: 0x8C09D298, a command of the table, was not in it. Check
  a table of pointers against what is written.
- **A wait test with the stage's or the screen's edges uses them as `LIMITS` structs**
  (`top, bottom, left, right`); with plain globals the address goes to another register.

From sndmem.c (the sound, 0x8C09F4FC-0x8C0A3614):

- **`bsr` reaches 4 KB.** A call to a function of the same file further than that is a `jsr`
  through the pool, so a `jsr` only marks another file when the callee is within reach
  (`sound_common_load`'s `jsr` to `sound_bank_load`, 0x780 away, is how sound.c ends; `sound_fade_task`'s to
  `adx_repair_or_stop`, 0x14E8 away, is not). A later function of the same file is a `bsr` too.
- **A one-case `switch` with a `default`** compiles as `cmp/eq; bt case; bra default`, which
  looks like a far `if`. `switch (o->kind) { case 1: ... break; default: break; }` and
  `switch (stage) { case 1: ... default: ... }` both fixed a whole function's pools.
- **A byte that is a struct member** (its pool word is the struct plus an offset) gives other
  code than a plain byte: `4 - m` is `neg; add #4`, and a value stored is read back through r0.
  `g_game_settings` (the settings) and `g_sound_volumes` (the volumes) are structs.
- **`sizeof` in a constant changes the registers.** The ADX work sizes only match through the
  SDK's `ADXT_CALC_WORK` macro, whose `sizeof(short)` makes the expression unsigned.
- **A variadic function takes its last named parameter on the stack**: `effect_code_start(code, a,
  ...)` gets `code` in r4 and everything else pushed.
- **A narrow parameter shows in the caller**: no `extu.b` before `sdShotPlay`'s arguments means
  they are `char`; an `extu.b` before `character_table72` means its parameter is wider than the byte
  passed.
- **`slot = f(); if (slot != 255)`** against `if ((slot = f()) != 255)`: same code, other
  registers after it.
- **8C0FC934 is `sprintf`** (one catalogue named it `sscanf`: same 60 bytes).
- **Locals no one reads still take their place** in the frame: copy-pasted functions keep the
  same unused buffers (`sound_play_level` and `music_play`).

From closing depth.c, stagedir.c and motion.c:

- **A second `break;` gives no code but moves the registers on**, like a `default: break;`
  does. depth.c's `depth_next_or` has one after `return z0;`; stagedir.c's two loaders have
  `break; break;` at the end of `case 2:`. When a `case` starts one register off and the code
  before it is right, try a dead `break;` at the end of the case above.
- **Two values read into an array are not kept in their registers.** In `part_cmd_speed_accel` the two
  words went to `long v[2]`: as two `long`s, SHC kept the first in r3 and gave the second
  another register. The sign is the order in the frame: an array's first element is the
  lower one, two variables declared in the order they are read are the other way round.
- **`permute.py --where` and `--alone` read differently now**: a function that never comes
  out right after any function above it has a difference of its own (the three above did).
- **`int` and `long` are not the same to SHC's registers.** `fixed_mul` (the fixed-point
  multiply) only matches with `int l8` among `long` parameters: with one type all through,
  SHC keeps `b` in r1 from one product to the next; with the mix it holds r1 but loads `b`
  again each time. Some 7000 variants of casts and operand order did not find it; a table of
  `int`/`long` for each parameter and local did at once. When a value is loaded again though
  a register seems to hold it, try the other 32-bit type on one of the variables.


From team.c (the first file after sndmem.c):

- **An array is told by its read-modify-write.** `fl[k] &= m` with `k` not 0 loads through an
  added address and stores indexed with the offset loaded again; a plain member past 127 does
  both indexed. That showed the fighter's flags at 1164 as `long fl[6]`, and the gauge at 1244
  as `gauge[0][1]` of command.c's `short gauge[2][3]`: as a plain `short`, the `+=` before a
  call took the offset through `r0` (`mov.w X,r0; mov r0,r8`) where the ROM loads it straight
  into `r8`.
- **A pointer to the middle of a struct is a member struct.** `q = (char *)p + 1190` with
  `q->gauge[i][j]` at `q + 52` is `&p->h`, a struct of the 74 bytes from 1190; the accesses
  through `p` (`p->h.w1192`) give the same code as before.
- **`v = v & 1` and `v &= 1` compile differently**; so do `if ((q = p)->x <= left)` (reuses the
  register) and two statements.
- **The frame shows the declarations**: the first local declared gets the highest offset, a
  `char` sits at the top byte of its slot, and a gap is a local no one reads (`long unused;`,
  `char unused[10]`). Copy the gaps as they are.
- **`if (p) { … }` around the whole body, not `if (!p) return;`,** when the ROM jumps to the
  one epilogue at the end instead of having a second one after the test (`hit_damage`).
- **A function with no `return` at the end lacks the second epilogue** the ROM has after every
  function's body: end a `void` function with `return;` when the ROM shows two.
- **SHC cuts decimal float constants down**, in code as in data: `0.67f` comes out one bit
  below the ROM's `0x3F2B851F`, `1.6f` one below `0x3FCCCCCD`. Write enough digits to land at or
  above the float (`0.670000017f`, `1.6000000239f`).
- **Extra arguments are passed and never read**: `hit_damage` calls the three damage functions
  with a ninth argument (a pointer to its hit record) none of them uses. The callee's frame
  shows only what it reads; the caller's pushes show the whole prototype.
- **A `bsr` to a function past the file's last one means the file goes on.** `hit_damage`
  called `score_add` with `bsr`; until that function was in the file SHC emitted a `jsr` and a
  pool entry, four bytes too many.
- **Where the file ends**: at 0x8C0A5EC8 the code turns to task state machines (`8C079B32`
  sets a task's function), and the next file's constants (`"gauExDirector"`) start right after
  team.c's 30 bytes at 0x8C1114B4; its data (0x8C12B598) right after the 496 of team.c's
  tables.


From parttask.c and exdir.c:

- **Zero padding between two functions is a file boundary.** At 0x8C0A5FD2 the ROM has a `0000`
  word before the next function: SHC does not align functions inside a file, the linker aligns
  each file's section to 4 and fills with zeros. The five task functions before it are a file
  of their own (parttask.c).
- **A call with no prototype in scope.** In exdir.c's timer `batch_add_turned_quad(..., x, y + hh, ...)`
  loads `y` into r0, moves it to a temporary, loads `hh` into r0 and only then builds the sum in
  r7 (`mov r1,r7; add r0,r7`), a sequence found nowhere else in the program. Some 2000 rewrites
  of the expression and the types did not give it; declaring the function `void batch_add_turned_quad();`
  did, and the whole file matched at once. When an argument is built through r0 and a temporary
  where a prototyped call targets the argument register, try the old-style declaration.
- **A struct member of an array element keeps its offset in a register.** `g[0].y` (with
  `struct {float x, y, z;} g[3]`) is `mov.l =g,r0; mov #4,r1; fmov.s @(r0,r1)`; a global struct's
  member or `g[0][1]` of a 2D array folds into the literal (`=g+4`). The same holds for bytes past
  15: `g_teams[0].b43` is `mov.l =g; mov #43,r1; mov.b @(r0,r1)`.
- **Counters and flags that are array elements** (`cnt[0]++`, `g_attribute_colors_flags[0] &= ~1`) load the
  address again for the store, or take other registers than a plain variable; when a plain
  global's read-modify-write is off by a register or a reload, try it as `x[0]`.
- **`if (a) { if (b) {` and `if (d != 0)`** fixed the timer's register rotation and the literal
  pool that follows it; `permute.py` found both (with `unsigned short` for a local).
- **`(pv + 1)[i * 2]` is `i * 32 + 20`**, `pv[i * 2 + 1]` adds the 1 to the index first.
- **An empty `if` still compiles** (`cmp/ge; bf next`): `if (hits >= 2) { }` in the
  announcements task.


From loader.c and memstate.c:

- **A `jsr` to a function within `bsr` reach marks another file.** memstate.c's end was found
  this way: `throw_begin` calls `hitreact_nothing` with `bsr` but `throw_state_clear` and `fighter_mark_flags`
  (3.5 KB away) with `jsr`, so the boundary lies between them; `fighter_mark_flags`'s pool closing at
  0x8C0AC80C put it exactly there.
- **The last named parameter of a variadic function goes on the stack.** With
  `void effect_code_start(long code, long a, ...)` the call `effect_code_start(52, x, 0, 0)` puts 52 in r4
  and pushes x, 0, 0; with `(long code, ...)` SHC pushes 52 too.
- **`&p->x1528[0]` against `p->x1528`** again: the same bytes, but only the first leaves the
  register rotation where the next function expects it (memstate.c's fifteen state functions).
  The same goes for `syMemSet(&p->x1312[0], ...)`.
- **Flag tests outside, pointer tests inside.** `if ((fl & 16) && (...) && e1 && e0)` came out
  right instruction for instruction, but the literal pools fell one instruction late; the ROM
  has `if ((fl & 16) && (...)) { if (e1 && e0) { ... } }` (memstate.c's link mover, four times).
- **An empty `else { }`** leaves a `bra` to the end after the `then` block: `fighter_link` wraps
  its body in `if (count < 32) { ... } else { }`.
- **`if (t) { if (t->work == p)`** and **`if (...) { return -1; } else { return x; }`** fix the
  register the next statement starts with, where `&&` and a plain fall-through do not.
- **A function returning a byte from a table as `long`** loads it with `mov.b` and `extu.b`; as
  `unsigned char` it leaves out the `extu.b`.
- **`va_arg(ap, char)`** with the compiler's own `<stdarg.h>` gives loader.c's
  `file_slots_status_of` exactly, including the 4-byte rounding of each argument.

From hitreact.c:

- **A dense switch needs its labels.** `switch (c) { case 0: case 2: case 3: case 10: case 12:
  c = 2; break; case 13: default: break; }` gives a chain of `cmp/eq`; the ROM's `braf` table
  (14 entries) comes only when 1, 4-9, 11 and 13 are written out as labels before `default`.
  With the table in place, the next function's literal pool, which had been flushing one case
  early, fell where the ROM has it.
- **`if (x == 0)` against `if (!x)`** for a `char` field: the same bytes, but the store that
  follows starts one register later (`p->b1407 = 2` in `hit_stop_set`).
- **`} else if (` against a new `if (`** after a block that ends in `return`: the same code,
  but the registers of the second test differ (`throw_begin`).
- **`&p->x652[0]`** again for an array member passed to a function (`palette_request`): with
  `p->x652` the next statement's registers rotate differently.
- **`if (q = p->p1308)`** keeps the value in r1 and tests it there; the ROM reloads it, so the
  C was `q = p->p1308; if (q)`. `if (n = ...)` with no reload does appear (`hit_take`).
- A one-case `switch (x) { case 0: ...; break; default: break; }` shows up again as
  `extu.b; cmp/eq #0; bt; bra`, with a second `bra` for the empty `default`.

From reactscr.c:

- **A pool that will not wait, or waits when it should not, can mean the file ends elsewhere.**
  `step_ends_motion` (a one-line function right after `reaction_zero`) kept dumping its pool at once,
  where the ROM leaves it for the next function's; no rewrite helped, because SHC's choice
  depends on where it thinks the function stands in its file. `reaction_zero` to `step_ends_hit`
  turned out to be the end of hitreact.c, and reactscr.c starts at 0x8C0AE700. The same test
  found reactscr.c's end: its last pool came out after the next function (`round_pose_reset`), which
  the ROM has dumped before it, so `round_pose_reset` starts another file.
- **`k = f(i); keys |= g(k, 2);`** keeps `k` in r0 for the second call (`mov r0,r4` after the
  store), the same as the ROM; `g(k = f(i), 2)` loads the arguments in the other order.
- **A table of member positions read as `[side][i]`** is `long [][3]` (12 bytes a row), even
  where player.c declares the same data `[2][6]`.

From bullet.c:

- **Two padding bytes before a function mark a file's start.** SHC packs functions on 2-byte
  boundaries inside a file; the linker starts each file on 4. `0000` at 0x8C0B089E, right
  before `partner_throws_frame`, ended rndpose.c there.
- **Two locals compared right after one is stored**: `y = ...; if (x != y)` keeps `y` in r0;
  the ROM reloads both, which is what an array gives: `id[1] = ...; if (id[0] != id[1])`.
- **A parameter declared `long` in the prototype** makes the caller extend a byte argument
  (`extu.b`) and add `-112` with `add #-112` rather than through a pooled `0xFF90`.

From hitbox.c (being written):

- **`p->w932 = p->w932 | 32`** reloads the fighter and goes through r0 (`or #32,r0`, then
  `add` and `mov.w r0,@r2`); `p->w932 |= 32` loads 32 into another register. The ROM has the
  first.
- **The same with locals**: `v = tab[k]; v = v + 128;` keeps `v` in r0 for the add, where
  `v += 128` reloads it; `lvl = lvl - 1` (a byte) adds a pooled 255 where `--lvl` gives
  `add #-1`; `k = k & 240` matches where `k &= 240` does not.
- **A table of boxes inside a struct**: `&g->box[i]` loads the pointer before the index, as
  the ROM does; `(BOX *)g + i` computes the index first.
- **`if (s2 != s1) { ... }` around a loop's body, not `if (s2 == s1) continue;`**: the
  `continue`'s `bra` is a place where SHC may leave the literal pool, and the ROM dumps it at
  the loop's first `bra` instead. The same held for `if (c[i][j].on) { ... }`, which also let
  SHC keep `&c` in a register from one statement to the next.
- **Groups of conditions matter**: `if (v > 13) { if (a && b && c) { ... } }` matched where
  one `&&` of four, or four nested `if`s, put other registers on the pointer loads.
- **`} else if (...)` after an `if` that returns** is not the same as a second plain `if`:
  `pair_set_first` matched only with `else if`, which changes the registers of the test after it.
- **A global inside a struct is not kept in a register**: with `extern EDGES g_screen_limits_x;` and
  `.left`/`.right`, SHC reloads the address after each label, as the ROM does; two plain
  `short` globals let it reuse the address and came out shorter (`push_apply`).
- **The order of the literal pool follows the C, not the code**: `m = h->b139 & h->b138`
  gives the pool `138, 139` the ROM has, where `h->b138 & h->b139` gives the same
  instructions with the two words swapped. `fmatch.py` does not see this; `cmatch.py` does.
- **A local array with an initializer** (`unsigned char tab[16] = {...}` in `motion_state_flags`) is
  copied from the file's C section with `slow_mvn`: those 16 bytes at 8C111630 are the C
  section of the file that holds the function.
- **The file boundary at 0x8C0B6388**: two `0000` bytes after `body_contact_swap`'s last `rts`.
  `motion_state_flags` and the four functions after it are another file (`cancel.c`), and the C
  section above is theirs, not hitbox.c's.
- **A function shorter than the ROM moves every literal pool after it**: SHC decides where
  to leave a pool from its estimate of the position in the file, so until `boxes_overlap` had
  the ROM's length (it reloads two globals where ours reused a register), the pools of later
  functions in the file came out a block early or late. Fix the length of the first function
  that differs before chasing pools further down.
From afterimg.c (being written):

- **An `else if` chain with the test inside each branch is an `&&` chain.** In `automatic_actions_frame`,
  `if (mode == 1) { if (tc[k] != a->w236) ... } else if (mode == 2) ...` reused the stack
  pointer copy and came out 20 bytes short. The ROM jumps from a failed compare straight to
  the next `else if` test: `if (mode == 1 && tc[k] != a->w236) ... else if (mode == 2 && ...)`
  matched at once.
- **The other way round, nested `if`s.** In `throw_priority` the four tests of one fighter had to
  be four nested `if`s; one `&&` chain loaded a constant into r0 and changed the addressing.
- **`x &= k` and `x |= k` on a far field** compute in r0 and store through `add`
  (`throw_escape_begin`); here the compound forms matched and the long forms did not.
- **Float literals are rounded down by our SHC.** `0.3f` gives 0x3E999999 where the ROM has
  0x3E99999A; write `0.30000002f`. The same for `-0.0010000001f` (0xBA83126F).
- **Two files end where a function's last pool is flushed before the next function.**
  `throw_escape_begin`'s epilogue constant sits right after it at 0x8C0B91D2; in one file SHC defers
  it into the next function's pool. afterimg.c ends at 0x8C0B91D4, and `debug_init`,
  `debug_frame` and `debug_motion_task` begin the next file (with the stage select's strings).
- **`g_debug_bits` is an array of flags words**: `g_debug_bits2 & 64` and `g_character_switches & 256` are
  `g_debug_bits[1]` and `g_debug_bits[2]`; written as plain globals they load the mask first and
  the registers shift (`shadow_task`, dbgtool.c's tools).
- **`x == 0` against `!x` on a char field**: in `debug_command_list`, `if (c.b33 == 0)` matched where
  `if (!c.b33)` put the next test's values one register off.
- **A final `return;` after an `if`/`else`** leaves a second epilogue at the end
  (`debug_sequence_menu`, 8 bytes): look for two epilogues in a row in the ROM.

From chrdata.c:

- **A function that returns a value ends with a second epilogue, after its literal pool**: a
  getter is `mov.l; mov.l @r3,r0; rts; nop`, then its pool, then `rts; nop` again. Those last
  two instructions are not an empty function.
- **Signed or unsigned changes the order of `ptr + n`**: in `motion_byte`, `r = q + v` loads `v`
  first when `v` is `unsigned long` and `q` first when it is `long`. Writing `v + q` or casts
  to integers changes nothing; only the type does.
- **A long constant changes the order too**: `n + 255L` loads `n` first, `n + 255` loads 255
  first (`file_list_load`).
- **An empty `else { }` is a place for the pool**: `character_pixels_make` ends its `if` with a `bra` over
  a literal pool and then one epilogue; only `if (...) { ... } else { }` gave it.
- **Case bodies follow the source, not the case numbers**: in `character_sections_find` the code for case 22
  sits between cases 12 and 13, and a case that only breaks (same target as the default) is
  not written at all. Decode the `braf` table (base = the `braf` address + 4) to see which
  body goes with which value.
- **Entries of 6 bytes read through a `short *`**: `p += k * 3` on a `short *` gives
  `mov r0,r3; shll r0; add r3,r0; shll r0` and the ROM's `add`; a 6-byte struct pointer and
  `p += k` gives `shll2` (`throw_row_word1`, `throw_row_words`).
- **`if (c) { ok = 1; break; } break;`** shows as two `bra` to the end of the switch.
- **The return type moves registers**: `character_script_table` matched returning `void *`, not
  `unsigned short *`, and `motion_attribute` returning `long` with `(unsigned char)` casts and an
  `else`, which keeps the value in its register for both returns.
- **Reading a `short` field to pass it to a `char` parameter loads one byte**: with
  `file_slots_status(unsigned char, unsigned char)`, `f(0, rec.w108 + 2)` is a `mov.b` of the field.

From actcmd.c:

- **`switch` with one `case` and a `default`** gives `cmp/eq #1; bt case; bra default`, where an
  `if (c == 1) ... else ...` gives `bf else`. Look for that `bt`+`bra` pair (`fighters_unfreeze`,
  `effect_cmd_dark_off`).
- **Floats compare the other way round**: for `1.0f > *f` the ROM loads 1.0 first; SHC loads the
  right operand first, so the source is `*f < 1.0f`. Likewise `*f > g` is `g < *f`
  (`effect_cmd_count_or`).
- **A local nobody touches can vanish from the frame**: one unused `long` did not move the other
  locals, two did. Count the frame size before adding padding locals (`effect_cmd_pause`).
- **`if (A) return; else if (B) return; ...`**: a chain of returning tests matched only once the
  second and third were `else if` (`effect_cmd_owner_changed`).
- **The first argument can be a local you did not expect**: `effect_start(t, 0, ...)` loads
  `@(20,r15)` after two pushes, which is the local at 12, not the parameter at 20.

- **A `void` function with two epilogues ends with `return;`**: `character_slots_clear` and `character_slot_clear`
  (dbgtool.c) put their pool before a second `rts`; the plain end put it before the only one.
- **`case 0: return 1; break;`**: the dead `break;` moved the registers of every case after it
  (`throw_in_range`).
- **Unreferenced bytes between constants**: a `static const short pad = 0;` inside the function
  gave the 2 bytes the ROM has between "AFTER" and a local table (`automatic_actions_frame`).
- **Script arguments kept to 4-byte words**: `p = ((long)(p + 2) & 3) ? p + 4 : p + 2;` then a read
  through `((long)(p - 2) & 3) ? p - 4 : p - 2` (macros `SKIP`/`BACK`/`GET16`/`GET8` in actcmd.c).
- **A variadic call keeps only the first argument in r4**: `effect_code_start(long code, void *a, ...)`.
  The function itself is `TASK *effect_code_start(unsigned short code, TASK *t, ...)`: `code` comes
  in r4 and is kept as a short, `t` is the first word on the stack and `va_start(ap, t)` gives
  the word after it. With the definition in the file, every prototype there must be the same
  one (SHC stops at a prototype mismatch); the callers' code did not change.
- **The frame shows unused locals.** A `long u;` nobody reads keeps its 4 bytes when the ROM's
  frame has them (`fighter_codes_reset`, `effect_code_start`, `polygon_order`, `dark_screen_task`); where it goes in the
  declarations decides which offsets move. The first declared local gets the highest offset.
- **An initializer in the declaration runs before a local array's initializer**: `long n0 = 0;`
  above `unsigned char o[4] = {0, 0, 0, 0};` stores n0 before the `slow_mvn` copy.
- **A float parameter moves the evaluation order.** A call that loads r4 before fr4 is to a
  function declared `(float f, char dir)`, not `(char dir, float f)`: arguments go right to left.
- **`(a + b) / 2` of two globals loads `b` first**: the ROM's `g_view_right` then `g_view_left` is
  `(g_view_right + g_view_left) / 2`; `cmatch --map` shows such swaps as relocations that point wrong.
- **A struct return goes through a pointer on the stack**: `V4 vec4(float, float, float,
  long)` copies its result with `quick_evn_mvn` to the word the caller pushed.
- **Nested switches: a `break;` after the inner switch.** Inner breaks that jump to a `bra` just
  before the outer end mean the outer case ends with `break;` after the inner switch, with no
  `default: break;` inside (`action_code_0`).

- **Solved: a 2-byte gap in the constants.** After "AFTER\0" the ROM leaves two zero
  bytes before the first local table (`automatic_actions_frame`'s, at 0x8C111654); SHC puts the table
  right after the string. Structs, unions with a `long` and global consts did not move it.

- **Solved: a register one step off.** SHC remembers which register holds which value (a
  variable just loaded or stored, a constant, a global's address) and avoids or reuses those
  registers. When the ROM takes a register "one step off" with the same instructions, its
  memory of the registers was different there. Two knobs change that memory without changing
  the code:
  - **A label** (`l1:` before a statement, never jumped to) makes SHC forget everything it
    remembers about its registers. It fixed `pushes_frame`, `attack_boxes_frame` and the `b` side of
    `push_pair` in hitbox.c, `motion_can_link` in cancel.c and `character_misc_row` in chrdata.c (also
    matched by `unsigned short * volatile p`). `do { } while (0);` is not the same: it moves
    literal pools.
  - **Signed or unsigned changes the load order and with it the memory**: in `motion_state_flags`
    `long off` with `q += off;` matched where `unsigned long off` and `q = q + off;` did not.
  - Search: `/tmp`-style scripts tried a label before every statement and every pair of
    statements, compiling each variant (a few seconds each).
- **`x == 0` and `!x` leave SHC's register memory different** with the same instructions:
  `if (s->b4 == 0)` matched in font.c's `font_load` where `if (!s->b4)` did not.
- **An array member is addressed, not indexed with r0**: `w->clip[0] = 0` gives
  `mov r3,r2; add #50,r2; mov #0,r3; mov.w r3,@r2` where a plain `short w50` gives `@(r0,r3)`.
- **Where SHC leaves the literals: solved** (read in `shcgen`; `tools/poolest.py` shows it). SHC
  estimates the size of each instruction and its literals. At each barrier (a `return` or a jump
  with no condition) it adds up what has come since the last pool. If the stretch that ends there
  takes the sum over the limit, the literals go out at the barrier **before** it. The limit is 462
  when there are 16-bit literals or calls, 972 when not. The count goes on from one function to the
  next, so a pool can move because of the function above or below.
  - Each new label counts 4 bytes, even where it makes no code. `if (a) { if (b) { return x; } }`
    has one more than `if (a && b) { return x; }`: the same instructions, other pools. That was
    all cancel.c's `link_state_flag` and `link_state_flag2` needed.
  - A pool between a `bra` over nothing and its target is a barrier the C has there: an empty
    `if (0) { }`, `while (0) { }` or a `goto` to the next line (rndpose.c `side_state_end_pose`).
  - A last `case` that falls out of the `switch` with no `bra` has no `break;`.
- **Registers off by many: look at the types and at what is really stored.**
  - `g = &a->x` against `g = a`, with `x` the first member: the same code, but after `g = a` SHC
    knows that `a` is in the register. hitbox.c keeps where the fighter is (`SXY *`), not the
    fighter: `push_pair` needed that and no label.
  - `v = o * s; p = (short)v + p;` against `p = (short)(v = o * s) + p;`: the same instructions,
    other registers for the rest of the function (`boxes_overlap`, 42 words off until then).
  - Writing a member of a global struct (`g_font.tbl = x`) makes SHC read the others again;
    separate globals do not (font.c `messages_task`).
  - When a function resists, compile every mix of the ways to write its statements: a whole file
    takes a fraction of a second, and hundreds of mixes a few seconds.

- **Data of its own at the end of the file.** The text a table names goes in C where the table is
  defined. In the ROM font.c's file names come after the strings of its code, so its data is
  defined last; `tools/datagen.py` writes it there.
- **An empty zeroed area in D has an initialiser**: `DTEX t[128] = { 0 };`. Without one it would be
  in B.

## The variables in RAM

- SHC puts a file's variables in section B in the order it first sees their names, an `extern`
  included. So each file defines its own in one block, in address order, before any use.
- Files come in link order in B too, so the order of the addresses says who owns each variable,
  also those the owner never uses. All 417 fit one single order of the files.
- An `extern` and a definition give the same code. The exception is an array declared without
  its size (`extern short g[]`): with the size, SHC folds `g[a * 256 + 3072]` in another order.
  `chrpal.c` declares its arrays unsized at the top and defines them at the end.
- `stage.c` and `stagedir.c` were one file: the second used the first's `""` and variables that
  sit among the first's. Merged, all of it matches, the constants included.
- A variable read as `*(T *)((char *)&g + 4)` or as a member does not give the code of a
  variable of its own. Where one file sees a struct and another a separate variable inside it,
  the second keeps its `extern` and the name goes in `config/aliases.tsv`.
- Linking by name found wrong twins no comparison shows, because their code is the same: the
  angle in `record.c` is `atan(y / x)`, not `acos`.

## C++

SHC compiles a `.cpp` with the same options. The four debug windows (`src/game/dbg*.cpp`) gave these:

- **Layout.** The pointer to the virtual table comes after the members of the class that first
  declares a virtual (offset 20 in Nindows). The table goes in its own section, `C_$VTBL`, with 8
  bytes per entry (the function, then 0).
- **What a header leaves in each file.** Inline virtuals come out in every file that emits the
  table. A static `operator new`/`delete` comes out only where it is used.
- **Declare the constructor and the destructor of every class**: with implicit ones the file's
  initialiser saves `pr`.
- **Initialisers.** Data that is not constant is filled in by `__init_FILE_cc_f`, at the end of the
  file's code, with its pointer in section `D_INIT_`. In the ROM that is the word at 0x8C132800.
  Plain string literals in dbgflags.cpp's table would be constant; `(0, "text")` gives the ROM's
  initialiser. What SNK wrote there is not known.
- **Passing a class pointer as its base takes a stack word for each level**, although it makes no
  code. The frame of `dbgwin_start_stop` tells that `nwGetDesktop()` returns the class just below
  `NWCONTROL`, which its caller takes.
- `return;` in a function that returns a value is an error here, unlike in C. The second epilogue
  after the pool comes out without it.
- Two neighbouring words the ROM reaches through a kept address (`mov r3,r8`) are an array:
  `g_debug_windows_shown[2]`.
- `24.0f * sy + sy * 240`: the first term written is the one that goes into the `fmac`.

## Functions kept in assembly

None now: all of SNK's functions are C. The way to do it stays for the next one that needs it.

When a function's C gives the same instructions but SHC's hidden state (pools, registers)
does not come out as in the ROM, the function can be taken from the ROM for now:

- `python3 tools/rom2asm.py build/kofxi.bin src/game/FILE.c FUNC START END` notes the function
  in `src/game/asm/FILE/rom.tsv`. Only the name and the addresses are kept in the repository:
  `cmatch.py` writes the code at each compile, from the ROM it is given, as `.DATA.W` words with
  the literals as `.DATA.L`, named (`_g_8C35A9C0`, `_f_...`) when the C file names that
  address, so they are relocated. No byte of the ROM goes into git.
- A hand-written `src/game/asm/FILE/FUNC.s` (for example SHC's own output of the C with a
  register changed) is taken as it is.
- `tools/cmatch.py` (and so `make gameobjs`) sees the folder, compiles the file with
  `-code=asmcode`, puts each `.s` in place of its function and assembles with `asmsh`. The C of
  the function stays in the file: SHC still sizes calls and literal pools around it as before.
  Labels of a literal pool the function shares with the one before it are put back at the same
  byte offset.
- Why not `#pragma asm` in the C: SHC takes it only with `-code=asmcode`, cannot size the block,
  and then turns near `bsr` calls across it into `jsr` with a literal, moving everything after.
- A function in assembly is pending: when its C matches, delete its `.s`.

- A `break;` after a `return x;` that ends a `case` makes no code, but the registers of the
  next `case` rotate differently: if a case starts one register off, look at the end of the
  case above it (cpu.c `cpu_next_step_find`, `cpu_debug_lines`).
- `if (a) { ...; return x; } else { ...; return y; }` leaves a `bra` + `nop` nobody reaches when
  something follows; without the `else` it does not.
- `if (t == 0) { continue; }` gives `bf` over a `bra`; `if (t) { ... }` gives one `bt`.
- `g & 32` with the address and the value both in r0: `g` is a signed `long` array
  (`extern long g[]; g[0] & 32`).
- `f(o + 616)` with `o` loaded before the constant: a member's address (`&o->b616`).
- A function that returns a value in some paths and leaves r0 alone in others is an old-style
  one with a plain `return;` or no `return` at the end.

- `t[i + 1].x = t[i].x` adds 1 at run time; the ROM's literal `t + 1` comes from
  `(t + 1)[i].x` (nameentry.c `name_entry_insert`).
- A getter with a second epilogue and no pool of its own in between is `return x; return;`.
- A function that calls another and leaves r0 alone has no `return` at all, and writing it
  moves the pool of the function before it (behind.c `behind_read_sectors`).

- `while (*p)` and `while (*p != 0)` give the same loop but leave the register rotation of the
  next function one step apart; the same for the condition of a `for` (awfont.c).
- `w * 20 * h` is multiplied as `w * h * 20`; `w * 20u * h` keeps the order (and uses `mulu.w`).
- `p = &s.names[0]` and `p = s.names` rotate differently.
- `(r << 10) | (g << 5) | b` is evaluated from the left: the order of the terms is the ROM's.
- `*(buf + strlen(buf) + 1) = 0` adds the length to the array first; `buf[strlen(buf) + 1]` adds
  the 1 first.
- A `float` parameter always takes a higher stack slot than the whole ones only if it comes
  first in the C: the slots give the order of the parameters, the registers do not.
- `&p->data[0]` against `p->data` with `p` a global: another register (unpack.c `unpack_in_time`).

## Working faster

Three tools take over what was being done by hand:

- `tools/fmatch.py SOURCE.c FUNC...` compares single functions with the ROM, aligning the
  instructions. Use it while a file is half written: a callee not written yet (`jsr` for
  `bsr`), an earlier function of another length or literals not resolved do not count.
  `cmatch.py` on the whole file has the last word.
- `tools/twins.py PROG CENSUS FROM TO` lists, for a stretch not written yet, the functions
  that are near copies of one already in C (the script commands at 0x8C097E38 mirror
  stevent.c's) and the near copies among themselves (seven of them at 0x8C098AAE-0x8C098DB2).
  Write one, derive the others from its text, and start a stretch by its twins.
- `tools/permute.py SOURCE.c FUNC` tries the small rewrites of the rules above by itself
  (operands swapped, `!x` for `x == 0`, nested `if`s for `&&`, an `if`/`else` turned over,
  two declarations in the other order, signed for unsigned, `x++` four ways, a final
  `return;`) and scores each by the words of the whole file that do not match, in rounds.
  `--alone` compiles the function first in the file: if it matches there, it is right and the
  function above it leaves SHC's register rotation elsewhere; `--prev` then permutes that one.
  That is how `partner_frame`'s open register was traced to `memory_compare` above it. The
  declarations the moved function jumps over are written once, above it (typedefs between
  functions used to be written twice and stop the compile).

`tools/decomp/` writes the first C of a function by itself: `dec.py START END` lists the code
with its registers resolved into expressions and stack slots; `st.py` turns that into
structured C (`if`/`else`, `&&`, loops, `switch`) from one line per function that names its
slots and their types; `gen.py` puts both together and adds the `return;` a dead epilogue asks
for. `wholevar.py STEM VARIANTS.py` scores variants of a text by the whole file. With them the
demos of nameentry.c matched with a single change by hand.

Before creating a file, check the name is free (`ls src/game`): `player.c` was overwritten
once by a new file of the same name and had to be restored from git.
