# The program, piece by piece

What the ROM's program is made of, how SNK linked it, and what each file of `src/game` is.
`docs/matching.md` is about writing C that comes out the same.

## Where the program stands

Everything here comes from the ROM itself and the tables in `atomiswave/games/kofxi`.

- `tools/census.py` finds the functions: recursive descent through the SH-4 code from the entry
  point, the SDK and `atomiswave/` routines, every `bsr`, every `jsr`/`jmp` whose target is loaded from
  a literal pool, `braf` switch tables, code pointers stored in data, and a sweep for functions
  nothing calls. 5,637 functions; 70 % of the program's bytes are instructions it reaches. Words
  that look like a `bsr` inside a literal pool are data, not calls (`0x8C08E400`'s pool, for one).
- `tools/units.py` groups the game's functions into candidate source files. SHC emits `bsr`
  only to a function defined in the same file, and a literal pool belongs to its file, so both
  join functions, and a file is contiguous. 2,546 game functions (617,528 bytes) form 969 units:
  203 with several functions (1,780 functions, 467,528 bytes) and 766 single ones. It is a lower
  bound: neighbouring units can still be one file.
- `tools/regionmap.py` sorts every byte of the program by where it comes from:

| Kind | Bytes | Share | Comes from |
|---|---:|---:|---|
| `sdk` | 388,176 | 32.6 % | Katana R2.00J modules, identical: linked as they are |
| `aw` | 63,838 | 5.4 % | Atomiswave libraries already matching in `atomiswave/` (public functions only) |
| `game` | 664,004 | 55.8 % | SNK's functions, from the census |
| `other` | 73,902 | 6.2 % | not classified yet: mostly data, tables and strings |

The `game` row also counts library functions the census could not name. By link order SNK's code
is one stretch, 0x8C05AA44-0x8C0F2E88 (623,684 bytes), and all of it now links from `src/game`:
77 files, and every function of it is C or C++ that matches: none is taken from the ROM or from
assembly any more. So are its constants and initialised data (66,034 bytes): every table, script and
string of SNK's is defined in C. Sega's part
links from its libraries and the start-up from `src/boot`, so no byte of the linked program is
copied from the ROM any more:

| Input of the link | Bytes | Share |
|---|---:|---:|
| SNK's C and C++ (`src/game`, 77 files) | 689,725 | 58.0 % |
| Sega's modules, from their libraries (624) | 397,270 | 33.4 % |
| Atomiswave libraries, from `atomiswave/`'s sources (45 objects) | 101,262 | 8.5 % |
| The start-up (`src/boot/strt1.src`) | 956 | 0.1 % |
| Zeros the linker puts in to align | 707 | 0.1 % |

The link does not know the ROM's addresses either: no symbol is given to `lnk` by address. The
work areas in RAM (2.2 MB) are variables of the files that own them, in the order SNK's link left
them. Linked 0x1000 bytes higher, every pointer in the program (26,226) moves by exactly 0x1000
and nothing else changes, so code and data can grow or shrink. `config/aliases.tsv` lists the
names that point inside another file's variable; `tools/gameobjs.py` exports them from its object.

## How SNK linked it

`config/layout.tsv` has the sections of the program in link order, and `tools/layout.py` checks
it. Most of it comes from the program itself: the start-up code (syStartKn's `_INIT` and
`_INITSCT`) reads a table of section labels the linker filled in strt1's constants
(0x8C108B68), and from it come the D, DSG, BSG and B areas and the end of the image. The rest
comes from where Sega's modules of each section name sit: 652 of the 655 exact R2.00J modules fall
in the region of their own section; the other three are 16- to 68-byte chance matches.

    STRT1(8C010000), DSGLH, DSGLE, PSG, P, CSG, CSG32, CSG_$VTBL, C, C32, C_$VTBL, DSG, DSG32,
    D, D32, D_INIT_, D_END_, RSG, RSG32, R, R32
    then, outside the image: BSG (0x8C132900), BSG32, B (0x8C15EA80-0x8C38DC60, 2.2 MB), B32, BGAP

The order is the one Sega's strt1, the first module of the link, declares. CSG32, C32, D32 and
RSG32 are empty, but aligned to 32 bytes: the zeros before them in the ROM are theirs.

SNK's order differs from Capcom's in MVC2 (`P,P$32,PSG,C,CSG,D,DSG`): Sega's code (PSG) comes
first and the game's after it, with the board's `sx_` library and the compiler run-time at the
end of P. `main()` is at 0x8C05AA44. Only STRT1, the
board's 512 bytes of boot code, has a name of ours.

## Stages

1. **Done: the cut.** `make` splits the program into 1,075 assembler blocks, each in its section,
   and puts them back together the way `lnk` does (sections in `start` order, blocks in `input`
   order): the SHA-1 matches.
2. **Done: the first real link.** `make link` assembles the blocks with Hitachi's `asmsh` and
   links them with `lnk` (SHC 5.1 Release 13's tools, run under wibo on Linux): the program comes
   out identical to the ROM.
3. **Done: Sega's libraries.** `make link-sdk` links 624 modules (397,270 bytes of the ROM)
   straight from their libraries (`input LIB(MODULE)`), with every section of each: code,
   constants, data, and the work areas in RAM (BSG, B), which are placed by reading the ROM
   through each module's relocations. No warning from `lnk`, and no block left.
   - `config/modules.tsv` places the modules the scan cannot tell apart (twins with the same code
     and other relocations, or too small), by the names they export.
   - `config/rebuilt.tsv`: two modules, `syIntCtrl_` and `sy_g2_version_`, are the library's but
     for the version string: SNK had a later build. `tools/bootobjs.py` puts the string in a copy.
   - `src/boot/strt1.src` is the start-up: the board's boot code, the Dreamcast's `START_SYS` and
     the table of section labels. It was assembly in the original too, and it is the only
     assembly here. R2.00J's strt1 is the same but for the boot code and two of the labels.
4. **Done: the Atomiswave libraries.** `make awobjs` compiles the sources of `atomiswave/src/lib` (each under
   its own unit name, with its folder's or its own options) and links the 45 whose code sits in
   KOF XI byte for byte (101,262 bytes: the `sx_` board library and the board's Shinobi modules).
   The PSG/P edge moved with them: `sbRomBoard` ends PSG at 0x8C05A8FC. `sbInitAw` opens P,
   just before `main()`: it is the game's own `sbinit.c`, and its work areas are the first of B.
5. **Done: SNK's code as C** (`src/game`), one unit of `units.tsv` at a time. A file
   goes into the link (`make gameobjs`) only when all of it matches: every instruction, every
   relocation pointing where the ROM does, and its constants. `tools/cmatch.py FILE.c build/kofxi.bin`
   compares one file (`--side` lists ours and the ROM's code next to each other).
   - `main.c` (0x8C05AA44-0x8C05AFF4, 5 functions): `main()`, the start-up that brings up Ninja,
     the vertex buffer and the work areas, and the shut-down. `lnk` links it from C and the
     program is still identical to the ROM. Its constant (0x8C10EF68) moved the CSG/C edge to
     0x8C10DDB4: SNK's constants start right after `adx_qtbl`.
   - `gameinit.c` (0x8C05B098-0x8C05B404): the board's factory defaults, the operator menus'
     hooks, the backup memory and the start of the game's systems.
   - `frame.c` (0x8C05B404-0x8C05B4D8): what `main()` calls every frame and on the way out.
   - `backup.c` (0x8C05B4D8-0x8C05B820): the game's four blocks in the backup memory, loaded,
     saved and reset to their defaults.
   - `iotest.c` (0x8C05B820-0x8C05BB70): the I/O TEST page KOF XI adds to the board's test
     menu, with its own constants (0x8C10EF78-0x8C10F474: the lines of text, the button bits,
     the strings), all of it from C.
   - `settings.c` (0x8C05BB70-0x8C05C7F4): the GAME SETTINGS pages of the operator menu
     (play time, difficulty, continue, blood, flash, versus mode, volumes, the buttons, the
     time release), with their 2775 bytes of tables and strings. They call
     `sx_SystemSetting`'s own draw routine (0x8C0F8E74), which is not static, as this shows.
   - `dbgflags.cpp`, `dbgbank.cpp`, `dbgmem.cpp`, `dbgwin.cpp` (0x8C05C7F4-0x8C0602DC, with 1273
     bytes of constants, 816 of virtual tables and 1144 of data): the debug windows, the game's
     only C++, on Sega's Nindows: "Debug Menu" (a box for each of 63 switches), "BANK SIZE" and
     "MEMORY MAP" (the sound memory), and what opens and closes them. Nindows' classes are
     rebuilt in `src/include/nwclass.h` from what the program uses of them.
   - `kbd.c` (0x8C0602DC-0x8C060ABC): a keyboard on the Maple ports for SNK's debug tools
     (keys as bits, the keys that drive the game, the debug flag, F1-F12), with its constants.
   - `director.c` (0x8C060ABC-0x8C0617DC): the "directors", tables of scripted pieces: three
     script slots, 256 entries, the control and sprite task tables and their tasks (31
     functions).
   - `sprite.c` (0x8C0617DC-0x8C064788): a 2D sprite's four vertices (texture coordinates,
     flips, the camera or an object's offset, turning around its centre, alpha); the sprite
     tasks that queue their animation frame's quad (plain and stretched); and the frame a
     value sprite shows for each of 283 live values (counters, records, teams).
   - `dirtask.c` (0x8C064788-0x8C0661BC): drawing a sprite scaled or turned, and the
     "Director Ctrl" and "Director Sprite" tasks that run their scripts' commands.
     It also holds the script commands both tasks run (place, move, wait, size, colour, sound,
     follow a control line...) and a debug list of the live sprites.
   - `demo.c` (0x8C0661BC-0x8C066624): "herDemoDirector", which loads and plays the
     challenger ("Rannyu") movie, with its data (file list, texture list).
   - `select.c` (0x8C066624-0x8C06E348, with its constants and 5 KB of data): the selects before
     a fight. "CharaDirector", the character select: the hidden characters the play time has
     unlocked, the computer's random teams, loading the 47 textures and the faces' palette, the
     select's time, each player's cursor (pick, random, whole team), face, name plate and
     members. "LeaderDirector", the leader select: each side's cursor, banner, arrow, member
     portraits and lines. "OrderDirector", the order select: each side's order panel and button
     cursor. Then the routines that add a quad to a draw batch, and the colour a character gets.
     Its data: the texture file lists, the grid, the frames, the unlock times.
   - `player.c` (0x8C06E348-0x8C079850, with 40 bytes of constants and 676 of data): a fighter as
     the player drives it. The action asked for and the ~100 handlers that start each one (hit,
     grab, throw, knock-down, tag...), the task that reads a player's pad and swaps members on a
     tag, the gauges (health and its recoverable part, guard, stun, power, the tag-in gauge), the
     moves picked off the pad (normals by strength, command normals, throws, rolls, the
     direction table), the voice script, and the setup of a new fighter. Its data: the handler
     tables, the strength tables and the three direction tables.
   - `task.c` (0x8C079850-0x8C07A1D0, no data of its own): the scheduler. A pool of 256 tasks,
     each with a priority list, its function, a name and a work area; creating, deleting and
     running them each frame by priority; the root task. Then the heap their work areas come
     from: allocate, free, join free blocks, and pack it (moving work areas down and fixing the
     task that owns each).
   - `pad.c` (0x8C07A1D0-0x8C07C854, with 384 bytes of constants): the pads. Each of the eight
     ports keeps its buttons (held, pressed, released, held counts) and two 64-entry records of
     what was held and for how long; readers for a port's state now or some frames back. Each
     frame: which player owns each port and which way the fighter faces, the board read
     (`sxInputGetPlayer`), and the mapping of board buttons to the game's: directions flipped by
     facing and the stick layout, buttons through the button setup kept in the backup (or at
     random), then both records. Then: setting a port's flags, feeding a port by hand, testing
     buttons held for so many frames, a third set of ports read from the board, and a debug
     screen of a port's records and state.
   - `command.c` (0x8C07C854-0x8C081530, with 208 bytes of constants): the fighters' commands.
     Reading a move's command from the character data, the twelve checks a command must pass
     (buttons, motion, direction, what the fighter and the opponent are doing, gauges, distance
     and height), following up to two commands as they are entered, the motion matcher over a
     pad's record, and the gauge cost of a move. Then the special-move tables picked by what the
     fighter holds and whether it stands, crouches or jumps; holds and throws in progress; a
     throw caught by the opponent's command; and the computer's side: playing a command (its
     button, or a random one of them), a motion longer than the record copied in from the
     motion data, and the partner repeating the opponent's command. Its data (0x8C129798-
     0x8C12A740: the special-move tables, the checks, the motion data) is in C too.
   - `howto.c` (0x8C081530-0x8C082310, with 447 bytes of constants and 128 of data): the
     message window and the how-to-play demo. The "DEMO_D_TASK" chain that loads a message
     file and its font, the "MESS TASK" window that draws the text and tells the task waiting
     on it when it is done; whether a player holds a button. Then "HowToDirector": the nine
     how-to screens of the chosen language, their four palettes, the movie (Japanese, English
     or Spanish), played on white until it ends or a button is pressed. Its data: the three
     screen lists, the texture list and the palette header.
   - `motion.c` (0x8C082310-0x8C085704, its 248 bytes of data, the script commands, in C): a
     fighter's motion player. The texts and sprites a step queues, starting a motion from the
     character's table, the guard and hold flags from the buttons, the frame counter, the
     script reader (step length and flags, the three parts, the body boxes, the part and
     movement commands, texts, sprites), the movement commands (stop, move by, speed,
     acceleration, toward a point, bounce), the fixed-point multiply, the movement itself,
     keeping the fighters in the stage, the shakes, and the turn and colour commands of the
     parts. It matches in full (6649 instructions) and is linked as a whole object.
   - `stage.c` (0x8C085704-0x8C089D68, with 365 bytes of constants and 264 of data): the
     stages. The order (one stage of each set, none twice), the stage of each round, a light's
     ramp, and starting the stage task with its snow or lens flare. Then the stage's pieces
     (colour quads and textured panels, each a task) and objects (a task each, up to six parts
     with their own texture cuts, flips and colour fades, put in a list and drawn in order),
     a quad placed on its layer as the camera moves, holding the stage, its shakes, and the
     readers of the stage data: size and edges, the colour behind it, fog, layers, pieces,
     objects, colour quads, texture cuts and sizes, floors, and the objects' motions. Its data:
     the stage sets and the texture list.
     Its second half (0x8C087BE8-0x8C089D68; they share a string and their variables): the
     "Stage Director". The debug screen ("STAGE DEBUG": a quad over the screen, the camera's
     frame, a menu to move the camera, switch each layer's panels and objects, move the 3D
     camera), keeping the fighters in place while it moves the stage, and the loader: the
     stage's data file (`ST_xx_DT.pk`), its textures and palette (`ST_xx_GP.lz`), the effects'
     textures (`ST_EFF_GP.lz`) and its sounds, a step a frame or all at once, and freeing them.
     Then the effects: the lens flare (seven pieces on the line from the sun to the screen's
     centre, brighter or dimmer as the camera moves) and two kinds of snow (50 flakes falling
     straight, or a storm of 100 with a wind that changes). It matches in full (4288
     instructions) and is linked as a whole object.
   - `stobj.c` (0x8C089D68-0x8C08A56C): the stage objects' scripts (block 13 of the stage
     data): picking a script, counting its frames and loops, and the frame reader, which sets
     each part's texture cut, flips, blend, place and colour and runs the scale, turn and
     movement commands and the sounds or effects a frame starts.
   - `stmove.c` (0x8C08A56C-0x8C08AF10, with 48 bytes of data): the objects' movement commands
     (stop, move by, speed, acceleration, slowing by a factor, bounce) and their table, running
     one by hand, and moving an object by its speeds each frame.
   - `stevent.c` (0x8C08AF10-0x8C08CEB0, with 1 byte of constants and 240 of data): the
     objects' event scripts. Starting and running one each frame, child objects placed from
     their parent, and the 60 event commands: go to another script on a frame count, a speed,
     the end of a loop, landing, leaving the stage or the screen, a parent's state, a variable
     (four per object, set, added to, taken from, at random too), a weighted random choice,
     fighters inside a box or level with a point, or the stage shaking; place and turn the
     object, start effects and children at random places. The three files match in full and
     are linked as whole objects.
   - `depth.c` (0x8C08CF0C-0x8C08D738, with 264 bytes of data): depth on the screen. Each
     fighter slot draws in one of six rows (raised to the front and put back by the game), and
     each kind of thing in a row gets a depth from a table, a little nearer each time one is
     handed out. It matches in full (1046 instructions) and is linked as a whole object.
   - `fdraw.c` (0x8C08D738-0x8C090758, with 64 bytes of constants): drawing the fighters. The
     list of fighters to draw this frame and drawing them all (with the fade), setting up and
     copying their parts, sending a sprite's rows of pixels (from main memory or texture
     memory) and picking its texture, drawing a strip with its shadow on the floor, and the
     fighter drawer itself (8 KB): each of the three parts is a grid of 8x8 cells read from the
     character's table in one of ten packings (bit masks of 32 or 16 cells, cell numbers as
     longs, words or bytes, with or without a base), sent in strips of up to 16 cells and
     drawn. With its 1032 bytes of data (the colour of each kind of box and the fighters'
     texture list) it matches in full and is linked as a whole object.
   - `fdebug.c` (0x8C090758-0x8C0948FC, with 53 bytes of constants and 188 of data): the debug
     drawing of a fighter (boxes, crosses, arrows, the frames of its parts, the watch text),
     the two queues of textures waiting to be loaded and their runners, the list of things
     put down each frame and its drawer, the helpers that take textured shapes, lines and
     flat shapes from the stage's coordinates to the screen's, setting up a sprite's source
     for each kind of thing, and drawing a picture made of pieces (each with its part of the
     texture, its scale, its flip and its turn). It matches in full (8402 instructions) and
     is linked as a whole object.
   - `record.c` (0x8C0948FC-0x8C09EB60, with its 628-byte command table): each player's record
     (504 bytes: its three fighters, its counts of rounds and time) and setting it as new, the
     players' states for the board's credits, numbered flags 32 to a long, timing a stretch of
     code, fixed-point conversions, the stop for what must not happen (`halt`), the coin
     error screen, a fighter's inputs as new, and the things that run a script (helpers and
     projectiles): their task and their frame, where they are out of the screen or the stage,
     making them, angles, aiming and homing toward a target, the script's 157 commands (actions,
     waits of every kind, placing, moving, numbers of their own, of their owner and of the
     players' records, colour effects) and the function that tells which of the waits is met.
     It matches in full (20786 instructions) and is linked as a whole object.
   - `scrflag.c` (0x8C09EB60-0x8C09EC24): clearing the script flags (98 instructions).
   - `sound.c` (0x8C09EC24-0x8C09F4FC, with 25 bytes of constants): starting the sound driver
     ("manatee.drv"), reading the banks and sequences from the disc and splitting a SOSB bank
     into its parts (1132 instructions).
   - `sndmem.c` (0x8C09F4FC-0x8C0A3614, with 242 bytes of constants and 132 of data): the sound
     memory blocks, the common banks, the ADX players (two stereo, four mono) and the 32
     one-shots, the music, fading, a sound's task (it follows its fighter's pan and volume and
     cuts the sound when it no longer belongs), the variant pickers, and `sound_play`, the
     function that plays any sound of the game (5.5 KB). It matches in full (8332
     instructions).
     All three are linked as whole objects.
   - `team.c` (0x8C0A3614-0x8C0A5EC8, with 30 bytes of constants and 496 of data): the
     players' slots seen from a fighter's id (its side, its tasks, its team and the member on
     the floor), the tests for changing members, the action-test tables and their runners,
     facing, the character kinds, and what a hit does: the damage (with the attacker's
     strength, a random part, the combo and the life left), stun and guard, and the two gauges
     and their limits. It matches in full (5210 instructions) and is linked as a whole object.
   - `parttask.c` (0x8C0A5EC8-0x8C0A5FD4): the tasks that hand over to another part of the game
     (133 instructions).
   - `exdir.c` (0x8C0A5FD4-0x8C0A9910, with 333 bytes of constants and 2472 of data): the fight's
     screen. "gauExDirector" loads the EX movie (the clips the gauges' frames are made of); the
     life bars, the power gauge, the other gauge and the stun gauge; the frames' clips; the timer
     (it counts down, leans toward the side that hits and shakes with the hits); the clips for the
     round's start and end ("Time over", "KO"), the announcements and the combo counter with its
     bonus table; the rounds won in a row and the score. It matches in full (7326 instructions).
     Both are linked as whole objects.
   - `loader.c` (0x8C0A9910-0x8C0AA4A8, with 9 bytes of constants and 7 of data): reading files
     from the disc at once (GD file system or ADX), through a queue of 16 requests, and with
     "LoadFile" tasks that read 32 sectors a frame and ask again when the drive stalls; and the
     32 slots that tell how each file asked for is doing (1484 instructions).
   - `memstate.c` (0x8C0AA4A8-0x8C0AC80C, with 353 bytes of data): each member's state (15
     kinds, a function for the fighter and one for its task), the pause between rounds, a
     fighter's values for a new round and when it leaves, the 32 links between fighters (one
     holds or carries another: they move together, push each other and let go), the screen's
     flash during a slow-down, and the throws' tables (4530 instructions).
     Both are linked as whole objects.
   - `hitreact.c` (0x8C0AC80C-0x8C0AE700, with 8 bytes of constants): how a fighter reacts to a
     hit: the reaction's row (by the attack's level, the kind of hit and the fighter's state),
     the escapable throws, the state 0 for a few frames after a hit, the throw a fighter makes
     and the one it takes, turning round, the frame that runs them all, and the first tests of
     the reaction scripts (3962 instructions).
   - `reactscr.c` (0x8C0AE700-0x8C0AFDA8, with 72 bytes of data): the scripts a fighter follows
     while it reacts: the tests that end a step (on the floor, at a wall, at the screen's edge),
     the table of tests, the reader of the script's words, the task that runs a script and
     what follows its end (2899 instructions).
     Both are linked as whole objects.
   - `bullet.c` (0x8C0B08A0-0x8C0B17B0, with 23 bytes of constants and 32 of data): the
     fighters' bullets and effects, each a copy of the fighter that makes it with tasks of its
     own ("BUL_CTL", "BULLET", "EFFECT"), the eight slots each side keeps for them, handing a
     bullet over to the other side, and what a bullet does when it is thrown or hit (1928
     instructions). It is linked as a whole object.
   - Linked whole: `rndpose.c` (0x8C0AFDA8-0x8C0B08A0), the members' states around a round
     (places at its start, waiting for a button, the poses for the win or the loss).
   - Linked whole: `hitbox.c` (0x8C0B17B0-0x8C0B6386, with 1196 bytes of data), the
     fighters' boxes: which fighters are tested each frame, attack boxes against the others',
     the contacts kept for each side, body boxes pushing each other apart and against the
     stage's edges.
   - Linked whole: `cancel.c` (0x8C0B6388-0x8C0B6CEC, with 16 bytes of constants), which
     motions a fighter may go to from its current one: the motion table's links and the
     states each link asks for.
   - Linked whole: `afterimg.c` (0x8C0B6CEC-0x8C0B91D4, with 452 bytes of constants), the
     afterimages, the shadow, the throw range, the automatic guard and the throw escape. The
     last two functions matched once a nested `if` became `&&` and a `return 1;` got its
     `break;`; the 2-byte gap in the constants is a `static const short` the ROM has before
     the first local table.
   - Linked whole: `dbgtool.c` (0x8C0B91D4-0x8C0BC034, with 548 bytes of constants and 1111
     of data), SNK's debug tools: the stage select, the watched values, the sequence tool, the
     hit logs, the command list with button icons, the input log and the sound tool's slots.
     The last two functions needed a final `return;` (a second epilogue after the pool).
   - Linked whole: `chrdata.c` (0x8C0BC034-0x8C0BF2B8, with 182 bytes of constants and no
     data), which loads the damage, sequence and command tables, the sound banks and each
     fighter's data files into one of 19 slots of 152 bytes (the textures by parts, the
     relocation of a `.UNI` file's tables, `syRealloc` of what is left), and reads those tables
     for the rest of the game (moves, hit boxes, throws, the random pose). The last function
     needed a label (SHC forgets what its registers hold at a label).
   - Linked whole: `game.c` (0x8C0C9FAC-0x8C0CC818, with 167 bytes of constants), a round
     being played: the game and demo start tasks, the round's set-up (clock, players' slots,
     fighters, HUD tasks), the KO and time-over checks, the winner's pose, the count of the
     round, freeing it all, the stage music, the sizes of the `.UNI` files, the round's
     winner and the unpacker of SNK's run/copy files.
   - Linked whole: `rndload.c` (0x8C0CC818-0x8C0CD7B0, with 44 bytes of constants), loading
     a round a step a frame: the next stage's picture, the fighters' and the effects' files,
     and the member change task. Where `game.c` ends shows in a call: `rndload.c` calls
     `character_size` with `jsr` although it is within `bsr` range, so that function is in
     another file; where `rndload.c` ends shows in a literal pool that the ROM puts right
     after `member_change_task` instead of after the next function.
   - Linked whole: `rndend.c` (0x8C0CD7B0-0x8C0CF05C), after a round: the next stage, what
     comes next and the task that goes on to it, the big switch on the game mode that picks the
     next scene (continue, ending, ranking, the boss stages), a player giving up, the ranking
     checks and the ending a side has earned.
   - Linked whole: `chrpal.c` (0x8C0CF05C-0x8C0D158C, with 567 bytes of constants), a
     fighter's state requests and colours: the table of 42 states and their priorities (the
     file's first constant, 504 bytes), the palette files (`%04x.PAL`, `ATTR.PAL`), the colour
     of each part for the frame (flashes, cycles), the queue of palette uploads, SNK's palette
     viewer, the fighters' helpers and turning a point round another by three angles.
     `character_color_byte` was first put at the end of `rndend.c`; `fighter_color_row` calls it with `bsr`,
     so it is the first function of this file. Where it ends shows in the constants: its C
     section ends right before `SYS_FADE_TASK`, the first string of the next file, and nothing
     calls `fade_start`. The whole file is C, with no assembly.
   - Linked whole: `fade.c` (0x8C0D158C-0x8C0D1BF8, with 17 bytes of constants), the screen
     fades: a full screen of one colour fading in or out (`SYS_FADE_TASK`, its settings in the
     table at 0x8C12F440) and the boxes that slide into place (two at a time, from the table at
     0x8C12F470), each telling the others through the flags at 0x8C36897C. It starts where
     `chrpal.c`'s constants end and ends before `LeaderDirector`, the next file's first string.
   - Linked whole: `leader.c` (0x8C0D1BF8-0x8C0D3524, with 893 bytes of constants and 8 of
     data), "LeaderDirector": the victory screen after a match, loading the pictures
     `win_*.lz` into textures and playing `Win_Movie.Mdp`, the winning side's bonuses (life,
     time, special finishes, perfect) and score, the voices, and SNK's "VICTORY DEMO" menu that
     shows the screen with any three fighters, stage and kind of victory. Its file-name list
     (`g_8C130450`) is defined in C. It ends where its constants do: the next one is
     `cntDemoDirector`, and `victory_quote_pick` is only called with `jsr`.
   - Linked whole: `continue.c` (0x8C0D3524-0x8C0D4784, with 187 bytes of constants and 620
     of data), "cntDemoDirector": the continue screen (its pictures `co_*.lz`, the movie, the
     countdown and the buttons), the continue-service movie and its choice, the checks of
     credits that let a side continue, and the choice of a winning pose from `vstable.bin`.
     Its whole data block is defined in C.
   - Linked whole: `credit.c` (0x8C0D4784-0x8C0D64FC, with 10 bytes of constants), the credits
     once a frame: new credits and coin errors, whether a side may join or continue, the
     notices under each side (insert coin, press start, free play), the join and continue
     countdowns, the credits line and "FREE PLAY".
   - Linked whole: `demoscr.c` (0x8C0D64FC-0x8C0D7374, with 16 bytes of constants), the demo's
     script commands (setting objects, boxes and circles up, moving them, sounds, waits, the
     slots they use) and the start of a new object's task (`DEMO_N_TASK`).
   - Linked whole: `gameover.c` (0x8C0D7374-0x8C0D77A4, with 51 bytes of constants and 2060 of
     data), "GamDemoDirector": the game over screen, its picture `go_000.lz` and its movie
     `GameOver_Movie.Mdp`. Its whole data block (0x8C130DEC-0x8C1315F8) is defined in C. It ends
     before `multi_free_and_clear`, which the next file calls with `bsr`.
   - Linked whole: `demoplay.c` (0x8C0D77A4-0x8C0D9520, with 2933 bytes of constants and 1124
     of data), the player of the scripted demos (opening, how to play, middle and boss scenes,
     endings, staff roll, logo): which script (`dmo*.lz`) and pictures (`dmo*.dmx`) each demo
     has, reading and unpacking them ahead (`DEMO_BEHIND_READ`), loading their textures
     (`DEMO_BEHIND_VTRANS`) and freeing it all (`DMO_CLEAR_TASK`), each a little a frame. All
     its data is defined in C. It ends before `RankingDirector`.
   - Linked whole: `ranking.c` (0x8C0D9520-0x8C0D9C58, with 162 bytes of constants and 20 of
     data), the "RankingDirector": the attract mode's ranking pages over their movie, and the
     test version of them ("DEBUG RANKING").
   - Linked whole: `entry.c` (0x8C0D9C58-0x8C0DB304): the resets of who is playing, the game's
     settings read from the operator's and the board's, and `joins_frame`, which once a frame lets
     a side join or continue from whatever screen is showing (1400 instructions).
   - Linked whole: `reset.c` (0x8C0DB304-0x8C0DB424), what the screens call on their way out;
     `sndinit.c` (0x8C0DB424-0x8C0DB51C), the sound library's own start and stop, which nothing
     calls; `checks.c` (0x8C0DB51C-0x8C0DB530, 40 bytes of data) and `sideflag.c`
     (0x8C0DB530-0x8C0DB580), two small ones record.c and the moves use.
   - Linked whole: `camera.c` (0x8C0DB580-0x8C0DC5DC, with 84 bytes of constants and 16 of data),
     the 2D camera: its edges, following the fighters, and what their moves ask of it.
   - Linked whole: `effect.c` (0x8C0DC5DC-0x8C0DDFFC, with 384 bytes of data): the 32 effects a
     move can leave on a fighter (93 functions in all), each a start, a step and an end.
   - Linked whole: `picture.c` (0x8C0DDFFC-0x8C0E00C0, with 16 bytes of constants and 272 of
     data): files read whole from the disc, textures cut from one file, and drawing with them -
     maps of tiles, turned and stretched sprites, the fade of the screen.
   - Linked whole: `tiles.c` (0x8C0E00C0-0x8C0E07A0): a queue of pictures whose textures change,
     and a print in the message font; nothing calls them.
   - Linked whole: `demodraw.c` (0x8C0E07A0-0x8C0E23BC): the demos' pictures, boxes of two
     colours, circles and full screens.
   - Linked whole: `cpu.c` (0x8C0E23BC-0x8C0E8FB8, with 1783 bytes of tables and strings), the
     computer's play: the distance, the pack of actions, the action, and its script; guards,
     jumps and calls by the odds of the level's tables. Its debug display (`cpu_debug_lines`, which
     nothing calls) gives the original names: PackNo, ActionNo, PlayNo, D_Cond, Distance,
     Grade, Level
   - Linked whole: `behind.c` (0x8C0E8FB8-0x8C0E978C), reading a file from the disc behind the
     game: twelve sectors at a time in a task (`BEHINDREAD_TASK`) that stops when its part of the
     frame is over.
   - Linked whole: `nameentry.c` (0x8C0E978C-0x8C0EBED0, with 816 bytes of data), the screens
     that play a demo between games, and writing the name in the tables of the best (with the
     twenty names that are not allowed).
   - Linked whole: `unpack.c` (0x8C0EBED0-0x8C0EF9C4), the game's compression (groups of eight
     pieces, copies from the last sixteen bytes), all at once, in a task (`DECORD_TASK`) or by
     calls. One macro written out eight times, three times over: 15 KB.
   - Linked whole: `awfont.c` (0x8C0EF9C4-0x8C0F2E88, with 412 bytes of data), the Japanese font of
     16 or 24 dots drawn by textures. Sega's library starts right after it.
   - Linked whole: `font.c` (0x8C0C7308-0x8C0C9FAC, with 134 bytes of constants), the
     message font: its palette, its texture (Japanese or not), the cut tables, the message
     windows (their text, scroll and clipping), the printers, the loader tasks for the font and
     the message files, and the texture list made one tile per character. Its 552 bytes
     of data include the texture cuts of every label the credits line and the name entry draw. The
     call that was taken for `njRoundUp` is `njRoundOff`.
   - Linked whole: `actcmd.c` (0x8C0BF2B8-0x8C0C7308, 32,848 bytes of code, with 48 bytes of
     constants and 9,084 of data), the commands of the fighters' action scripts: each one takes
     the script and the fighter and returns 128 to go on, 1 or 2 or 3 to stop. The screen
     flashes for each player, the input flags a command turns on and off, the countdowns at
     614, the helpers a command makes (with their own small scripts in the data), the camera
     pushed by a fighter, the task that runs a helper's script, the queue of commands a fighter
     sends later, the dispatcher `effect_code_start` (a variadic function: common commands, commands
     of 256 and up, and 32 for each of the 64 characters from 224 on) and the "TOOL_BACK" quads
     that slide behind SNK's tool screens. The data are the small scripts and the handler
     tables (`g_character_codes[64][32]` and its row pointers at 0x8C12EC94).
   - `src/include/sprite.h`: the sprite types both files share.
   - `tools/cmatch.py` can still put assembly in place of a function while its C does not match
     (`src/game/asm/<file>/`, `tools/rom2asm.py`). Nothing uses it now.
   - `tools/datagen.py`: writes a file's data in C from the ROM, with the types the file declares.
   - `tools/poolest.py`: the size SHC estimates at each point where it could leave a function's
     literals, which is what decides where it does.
   - `tools/fmatch.py` (one function against the ROM while its file is half written),
     `tools/twins.py` (which functions not written yet are near copies of one that is) and
     `tools/permute.py` (tries the small rewrites by itself and keeps what brings the file
     closer; `--alone` tells a wrong function from one thrown off by the one above it).
   - `docs/matching.md` collects what the ROM tells about the C (arrays or variables, where one
     file ends) for whoever writes the next file.
   - Katana R10.1's libraries (`make sdk-r10`) add 18 Sega modules R2.00J does not have: the
     Shinobi G2 DMA and FIFO routines (624 modules from libraries in all).
