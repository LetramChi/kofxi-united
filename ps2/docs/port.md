# The native port: what the game asks of the libraries

23 Dec 2026. The 473 files of `src/` compile with gcc for 32-bit x86 (`tools/portprep.py` changes on the way the few
things only Metrowerks or the R5900 take). Linked, they miss about 225 functions, none of SNK's: Sony's, CRI's and KDDI's.
None can be taken as it is: MIPS code for the console's chips, and not ours to give. Each is written anew, or left out.

| Group | Address | Functions | In the port |
|---|---|---|---|
| Graphics: GS, DMA, VSync (libgraph, libdma) | `0x100230`-`0x103068` | 22 | new: a renderer that takes the drawing packets SNK's code builds (35 files send them) |
| 3D mathematics (libvu0) | `0x103398`-`0x104320` | 15 | C, with the 7 functions SNK wrote in assembler |
| Trigonometry, square root | `0x11AB20`, `0x11AD70` | 4 | C library; to be compared in the last bit |
| C library, 64-bit division, `rand` | `0x1215E8`-`0x12A0F8` | 18 | C library; `rand` as in the console |
| Clock (libtimer) | `0x1A5908`-`0x1A79B0` | 4 | by frames |
| Disc (libcdvd) | `0x11B310`-`0x11CA10` | 10 | the disc image, or its files |
| Pads (libpad) | `0x11CAD0`-`0x11DAD0` | 11 | gamepads and keyboard |
| Memory card (libmc) | `0x11E200` on | 11 | files in a folder |
| Music and voices (CRI ADX, with its file layer) | `0x1AEF20`-`0x1E0B60` | 34 | `sound.c`: ADX decoder and mixer of our own |
| Effects (libsdr, the sound chip) | `0x119130`, `0x119288` | 2 | the same mixer |
| Threads, semaphores, cache (libkernl) | `0x10CA60`-`0x10DDA0` | 8 | nothing, or a few lines |
| IOP: its modules, RPC, files, debug text | `0x10F948`-`0x117510` | 14 | out: there is no second processor |
| Network settings (libnetcnfif) | `0x1A7F60`-`0x1A8B30` | 8 | out |
| KDDI's lobby and match, Sony's network, SSL | `0x20ED00`-`0x2F1618` | 58 | out; GekkoNet for the match |
| CHARACTER SETTING's colours | `0x203940`-`0x203BA0` | 6 | `colours.c` |

Sofdec, CRI's films, is in the executable, but SNK's code asks for no film: not needed.

The groups are told by address, strings, system call numbers and how SNK's code calls them.

## How it is put together

    make                      # the console's program first: its names and addresses are used
    make -C port              # Linux, 32 bits (gcc-multilib)
    build/port/linux/kofxi-ps2 --disc KOFXI.iso

The game keeps the console's memory at the console's addresses (`0x100000` to `0x2000000`, and the scratchpad): constants,
tables with pointers in them and variables come from the player's own `SLPS_256.60`, read from the disc image when the
program starts. Where the console has a function, there is a jump to its C (`tools/portsyms.py`, `port/src/image.c`), so a
pointer to a function is the same number in the data, in the C and in a saved state. Nothing of the game is in the program's
file or here.

| File | What |
|---|---|
| `main.c`, `disc.c`, `image.c` | the program, the disc image, the console's memory |
| `gsenv.c`, `gs.c` | libgraph and libdma; the drawing, in main memory for now |
| `vu0.c` | libvu0, and SNK's functions for the vector unit |
| `cri.c` | CRI's files and players, silent for now |
| `sony.c`, `mc.c` | pads, disc, clock, C library, what is left out; the memory card as a folder |

23 Dec 2026: the opening, the title, the select and whole demo fights, drawn right, with no sound yet. Slow: one pixel at a time.

Two files of the game may declare one function in two ways, which the console does not mind: `tools/portcalls.py` compares
them all and writes `port/src/calls.c`, 115 functions in between. What a function leaves in a register for another is in
`FIXES`, in `tools/portprep.py`.

480p: triangle and cross held at the start make the console's version ask for progressive scan (`progressive_asked`). The
console draws 640x448 in both modes; what changes is only the signal of the video cable. Here the picture is always whole:
nothing to choose, and the question is not needed.

23 Dec 2026, later: START, the main menu, the select and an arcade fight with the pad.

Windows: `make -C port WIN=1` gives build/port/win/kofxi.exe. The console's memory is a section of the program itself
(.ps2, at 0x100000), so that Windows cannot put anything else there; the scratchpad and the registers follow it. Two things that
differ from Linux: `-mno-ms-bitfields`, and its nm does not tell functions from variables. After 1,000 frames the memory of the
game is the same in both (`--memory FILE`), and the pictures too. `window_win32.c` has the window (OpenGL 1.1, or GDI), the keys,
XInput and the 59.94 frames a second. The disc: see "The game's files".

`tools/portcheck.py` looks at the program after each build: Windows wants its sections with no gaps, and Wine does not mind.

The drawing is the processor's. gs.c puts what the game draws in a ring of orders; up to six threads go through all of it and
each draws its own bands of 16 rows, so the picture does not depend on how many there are (`--threads N`). Before an order looks
at something the ring has yet to draw, or a texture goes over one in use, all is waited for. The heaviest place is the main menu,
with 83,000 short rows a frame. kofxi.log says every ten seconds, or every second below 59, how long a frame takes.

Sound: everything is ADX (music from the AFS, voices and effects from banks). `cri.c` keeps what the game sees of each player, in
frames; `sound.c` decodes and mixes at 48 kHz and nothing in the game depends on it. It matches FFmpeg's decoding. `--sound FILE`
records a run. The pan curve is ours: the console's is in a module of its other processor. A computer that does not reach 60
frames gets longer pieces of sound, not gaps.

The two versions are to sound the same, with the better recording of each sound, and what the game sees of a sound is never changed:
- Music: the disc's is the cartridge's at 48,000 Hz instead of 24,000. The arcade version plays the disc's when the PS2 version's files are
  there (`tunes[]` in the arcade's `sound.c`: which piece of the AFS is each `ADXnnnn.ADX`, and how much louder to play it). The cartridge's
  tune goes on in silence, and when it ends is what the game sees. `MUSIC`, `ARRANGED` in its menu is the disc's other version of each tune.
  Alone, the arcade program looks for `KOFXIBGM.AFS` in its data folder.
- The hits and sounds common to all: the disc has them at 24,000 Hz (`common.acx`) and at 12,000 (`common12.acx`), and the game loads the
  second. `cri.c` plays the first; the frames each lasts are still the second's. Measured against the cartridge's (16,000 to 22,000 Hz),
  they are the same recordings and have nothing more above what the cartridge's reach.
- Both mixers draw a curve through four samples (the arcade's was a straight line between two).
- Each fighter's own effects are at 12,000 Hz on the disc and at about 18,000 in the cartridge. With the arcade version's files there
  (`data/atomiswave`), the PS2 version plays the cartridge's: `effects[]` in `cri.c` says which sound of which `NNNN.UNI` is each one, 599
  of the 847, found by comparing the waves (`arcade_effects`, when a bank is loaded). The rest, and the seven fighters the arcade has
  not, stay as they are. The voices are as good in both (24,000 and 22,000 Hz).
- The board's echo, in some shouts and big hits (`reverb`, on as it comes, the same line of kofxi.ini for both): the console has none, so
  with the arcade version's files there the PS2 version has it too. The effects processor is common (`port/src/effects.c`), with the
  cartridge's program and outputs (`FX_Program.fpb`, `FX_Output.fob`, `manatee.drv`); `echoes[]` in `cri.c` says which sounds of the disc
  go to it and how much, as the cartridge's own sounds say: 178 of the fighters' 182 and 7 of the 13 common ones were found by their
  waves. The stages' and the demo's sounds with echo (about 20) are still to be paired. It is about 1 % of the sound.

## Slow computers

The reference is the least the Atomiswave port has been asked for (kofxi-port, issue 7): a Celeron N4020 with UHD 600, two slow
cores. What its 0.9.28 did and is worth doing here: SSE2 for what is done dot by dot (done), work shared among cores (done), the
processor and memory in the log (done), a build arranged after a real game (PGO, to do), not drawing panels and texts where there
is nothing (when there are any), a report the player can send (with the menu). With two cores and the picture made by the
processor the main menu is over 16 ms, so the graphics card draws (below).

## What the console forgave

Three things the identical executable did not show, found playing on after the first victory:

- A text reached only through another table was not compared (`tools/elfsections.py` does now): 17 file names were the arcade's.
- Functions the console's version left empty, whose "answer" is what the register had: `FIXES` in `tools/portprep.py`.
- Functions with a way out without `return`: `PORT_ONLY` in the source says what the caller got. Two of them are the CPU's
  decisions. clang's `-Wreturn-type` lists them.

Tests that play by themselves: `--bot FRAME` presses at random, `--weak 2` gives the rival hardly any life (1: the player). With
them the arcade goes from the first stage to the last boss, and every mode has been through: none stops. After 16,000 frames of
the same game the memory is the same in Windows and Linux, but for unused leftovers of the stack. In Windows, if no frame comes
in ten seconds the log says where the game is.

Some of its variables never get a value: the console took what the stack had. One of them is the button of the computer's commands
(`func_0016A050`), so the same fight could go another way on another PC, or with another graphics card. The game's C is compiled with
`-ftrivial-auto-var-init=zero`: they are 0, always, which netplay will need. It goes over the ends of its tables too, and with
`-fno-aggressive-loop-optimizations` the compiler does not take that for impossible. `func_0014D2F0` read 64 KB over its table for a
sound of the stage that is not there: on Windows the stack ends before. An effect that its bank does not have ends at once: with an
error the game kept its place, one of 14, for ever.

## The graphics card

`card.c` keeps what gs.c sends, and one of two draws it: `card_sdl.c` (Vulkan or Direct3D 12, through SDL's GPU library) or `card_gl.c` (OpenGL
3.0). `renderer` in kofxi.ini: AUTO tries them in that order, and the processor draws if none can. The shaders are one text for all three,
`port/shaders`; `tools/portshaders.py > port/src/shaders.h` after changing it (glslang-tools, spirv-tools). A long game showed that it could: 26,000 frames, 4 million orders, only two pictures as aims, nothing that looks at
what has been drawn, textures without perspective and never repeated. gs.c gives it the same orders its threads get.

- The console blends with up to twice a colour: the picture has 16-bit floats, and after a blend above 128 the same shape goes again
  to stop at white and black.
- Things are 1 to 5 apart next to the end of 32 bits of depth: depth goes backwards, where floats are finest.
- The game sends some 55 textures in every frame, nearly always the same: they are known by a sum of what they have.
- `resolution`: times the console's size, `auto` as the window asks up to 3, and less if the card does not keep up.

- Vulkan and Direct3D 12 give OpenGL's picture: 51 frames of the start, the menus and a fight, 46 of them equal and the rest with 7 dots at most
  different. Seen only on a card made of software, in Wine (Direct3D with vkd3d-proton and Windows 11's d3dcompiler_47.dll).
- SDL has no thread nor message of the window: `sdl_show` tells it when the size changes. What it takes is given back only with a window: to
  go from it to OpenGL there is another one in its place (WM_APP + 3).
- If the card stops in the middle, OpenGL goes on from the next frame. If a driver brings the program down as it starts, `kofxi-ps2.tmp`
  stays there, and the next time another one draws (`card`, window_win32.c).
- Textures go to the card with the frame that uses them, and never more than 8 MB waiting: in 32 bits the memory ends soon.

Against the processor's picture, at the same size: 95 of 120 frames within 2 of 255, and in the others 146 dots at most far from it,
on edges. The window has a thread of its own: Windows stops whoever holds the title of a window for half a second.

Two cards (laptops): `graphics_card = AUTO|INTEGRATED|DEDICATED` in kofxi.ini, read at the start. With Vulkan and Direct3D 12 the program chooses
the card. What follows is for OpenGL, where it can only ask. `auto` is always the best one, the same
as `dedicated`. `which_card` (window_win32.c) keeps the choice where Windows keeps its own per-program setting
(`HKCU\Software\Microsoft\DirectX\UserGpuPreferences`), before the drawing starts, and the program exports `NvOptimusEnablement` and
`AmdPowerXpressRequestHighPerformance` for the drivers. A profile in NVIDIA's or AMD's panel goes above both. The log says what was
asked ("graphics card"), the cards there are and which has the screen ("there is") and what draws ("drawn by").
On a laptop with a Radeon 680M and an RTX 3070 Ti `integrated` was not obeyed at first: now the program starts itself again, once, when
the choice has changed (Windows may read it as a program starts), and with `integrated` takes its export table away before the
driver comes. Its log then showed why (with OpenGL): the screen hangs from the RTX ("there is NVIDIA..., with a screen"; the Radeon has none), and
still the RTX drew. OpenGL has no way to name a card, it goes with the screen's. So `integrated` is only for laptops whose screen
hangs from the integrated card; for the others, Vulkan or Direct3D 12 (not yet seen on that laptop).

## The menu, the options and the gamepads

They are the arcade port's (`arcade/port`), so that both programs are one game to who plays: `menu.c`, `options.c`,
`over.c`, `pads.c` and their headers come from there and have the same names, colours, order and values. What changes there should be
brought here, and the other way round. A new option is a line of the table in options.c.

- The game waits in `window_frame` while the menu is open (F1, Esc, or the gamepad's Guide). F10 pauses, F12 goes one frame on.
- The picture is the arcade's, dot by dot, but for what moves and the edges of the fighters. Compared with the arcade port in the same fights,
  in stages 0, 1, 3, 4 and 6. For that: 16-bit colours go from 0 to 255 (`wide15`; the console's end at 248); the fighters, their shadows and
  reflections are 16 lines lower than in the console, which cut 16 lines at the bottom; the snow knows of the camera; the last line of the ice.
- `func_0019F230` (a number at random) gave 0 every time until 24 Dec 2026: a float declared as a whole number. `portcalls.py` now tells of these.
- FILTER and V-SYNC are the arcade's (show_gl.c has its shaders/show.src). OFF also takes away the game's own smoothing of textures. The game's
  time is the program's, not the screen's: V-SYNC only avoids tearing, and is off by itself with a screen of less than 59 Hz.
- NETPLAY is only its title.
- Of the console: CONFIRM BUTTON (cross instead of circle in the menus and in the pause; not from the choice of the characters to the end of the fight, scenes 0x300 to 0x303, where they are the buttons B and D: `port_confirm`) and L1, L2
  and R2. A to E are square, cross, triangle, circle and R1, as the game has them.
- kofxi.ini has the arcade's groups and names. The settings of the first builds (`gpu`, `resolution = 1`...) are still understood.
- Music is what the game plays straight from KOFXIBGM.AFS; the rest are effects, voices and the announcer's too.
- `make -C port sdl` builds SDL 3 with its gamepads, DirectInput included, and its GPU library. Tried with SDL's virtual gamepads (a PS4's, an Xbox's, one
  not known), not with real ones.

## Training

`training.c`, `dummy.c`, `meter.c` and `place.c` are in the common `port/src`, and `only.c` has what is of this version alone. `game.h` says where each thing of the
arcade's game is in the console's: a fighter has everything at the same offsets; a side is 0x248 bytes, with longer lists of what it throws
and its team at 0x14C. The table was made by comparing both sources function by function.

- The game asks and tells between `#ifdef KOFXI_PORT` in player.c, hitreact.c, command.c, team.c and game.c. The console's executable is the
  same as before (`make`, MD5).
- `training()` in main.c runs between two frames, with the buttons turned into the arcade board's: so the recordings
  (`saves/recordings.bin`) are the same file for both versions.
- With everything off, 9,000 frames leave the fighters and the teams as they were before all this.
- The training point (`point.c`, F5 and F8): the console's memory whole, 29 MB, with the video memory and what the port knows of the sound, the
  files and the training. About 10 ms. 600 frames after going back, the memory and the picture are those of a game that never left
  (`--point 6000,7000`). What is asked of the PC's memory goes through `port_alloc`, so that it can go back too.
- What the combos take is written with the port's letters; the arcade port uses the game's.
- Tests: `--fast N` goes to frame N without showing it; after the last of `--keys`, the keyboard plays.

## The sides

With `window_shape = 16:9` the game stays 4:3 and `over.c` fills the sides as in the arcade port: art (built in, or a PNG of the folder `overlays`),
names of the teams and what each one presses. When AUTO changes the resolution the card's pictures are lost: the last one stays on the screen
until there are new ones.

## Floats that nobody takes

On the console a function's float comes in a register and may be ignored. On a PC it comes in the x87's stack of eight: if the caller believes the
function gives nothing, it stays there, and with the stack full every float is "not a number". `func_0014D700`, of the fades of the
volume, did it in each frame of a fade. `x87_empty` (main.c) looks at it every frame, says so in the log and puts it right.

## What the game does differently here

All of it between `#ifdef KOFXI_PORT`, `PORT_ONLY` or in `port/src`: `make` still gives the console's executable.

- The start: only SNK's logo of the five, and START or a button of the four takes it away. A save in `saves/ps2/` is loaded without asking; if it
  cannot be, the game's own message comes once, and on it goes.
- `unlock.c`: HIDDEN CHARACTERS and BOSS CHARACTERS (Shion and Magaki), as in the arcade port, GALLERY and CHALLENGES CLEARED, on by default. The
  main menu's green frame and "Complete" come with all four on, or once earned. The game asks `port_unlocked`, `port_gallery` and `port_challenges`
  instead of looking at what the player has earned, which is counted and saved as always and comes back with the options off.
- SAME CHARACTERS: the game looked for a free colour among 4, and did not load the colours of a member equal to the first (`func_0012ED00`,
  `func_0012EC30`: black fighters). Now among 12, and always loaded: six alike have six colours. The seven of the PS2
  version have only six. OFF: nobody twice, but Kyo and EX Kyo are two characters and may be together; the console did not let them. The same in the arcade.
- DAMAGE AND STUN (`signs.c`): with the letters of the game's own signs, as in the arcade port. The disc has the same picture with them as the
  cartridge, letter by letter in the same place, in tiles of 256 x 256. They are cut from it when a fight loads (`src/draft/18F000.c`).
- HD TEXT (`hd.c`, F1, VIDEO; on by default): the signs of the fight (HIT COMBO, K.O., DOWN!!, WINNER, the time...) and
  the small letters (SCORE, PRESS START, CHALLENGER, STAGE, FREE PLAY...) without steps, from 1280 x 960 on.
  They are made when a fight loads, once, in a thread. Until then the game's own are
  drawn. `gs.c` knows the sheet's pieces by a sum of what they have (`signs_tile`), and the small letters' by which dots are white (`hd_letters`), and draws from the new picture with the same triangles. The arcade
  port has the same `hd.c`, of which it uses these two pictures; the others are of the main menu (names, titles, wheel, ring, the drawing behind and
  "Complete"), known by a sum of some of their dots (`menu_of`). What has no smooth edges there is drawn again by its outline: straight runs and corners
  stay, steps become slopes and curves (`trace`). The names of GAME OPTION's
  and GALLERY's lists are in one more (HD_LISTS). In the arcade version `gfx_hd` (raster.c) does it, in 0.006 ms a frame. It is only drawing: nothing of it is in the state that the
  start positions or a rollback keep, and the frames that are not shown do not go through it. Not with SOFTWARE, 640 X 480 or FILTER OFF. The main menu's buttons, the ends of its
  title and its wheel are not traced: they are drawn as straight lines and circles (`drawn`). Its names and those of the lists are written with an
  alphabet of our own, of lines and curves (`letter`), each letter where the game has it (`name`): a sheet with other names needs their places there.
  The select screen and what comes after it (leader, order) are two more sheets, of 1024 x 1024 (HD_SELECT, HD_ORDER), nearly the same in both
  versions: circles, lines and the buttons' shapes are drawn (`drawn`, `lines`, `pad`), and the letters are made larger by how much ink each dot has
  (`inked`). The winner's screen (HD_WIN), what turns around the time (HD_TIME, HD_CLOCK) and SUPERCANCEL and DREAMCANCEL are made so too.
  `signs_list` gets each screen's list of textures when the game says that they are in memory (`func_003036D0`).
  The rings that turn behind have some 48 sides: `gs.c` keeps their triangles and draws each side through more points (`round_draw`), 0.2 to 0.6 ms
  a frame, only in these menus.
  CONTINUE, GAME OVER, the ranking, NEXT STAGE, HOW TO PLAY and GAME OPTION's screens too. The letters of the menus are of an alphabet of our own, of lines and curves; only where each goes is in `hd.c`. The
  signs of the fight, the small letters, TIME COUNT and PLAYER ONE PLEASE SELECT are outlines too, of Anton (`anton.h`) and, those that go one by one
  (FREE PLAY, STAGE, the score), of Archivo Black (`archivo.h`): straight lines and curves, filled by how much of each dot is in; an `A` in a letter is a
  half circle that stays round however the letter is stretched, for the ends of strokes and hollows. `letters_at.h` says where each goes, measured on the game's own, with one base line for
  a whole row (the game's P to Z are half a dot higher than its A to O). Each word is put only where the sheet has it (`vectors`): the two games and
  Vans's letters differ, and what is not known is enlarged as before. The edge around is by the distance to the outline. The

  select screen's, ORDER SELECT's and the winner's are Anton's (`anton.h`), each put over the game's own. A sheet
  is known when the game loads it (`signs_list`, from `func_003036D0`) or by a sum of its dots (`gs.c`, `menus`). They take 160 MB at
  the most: the one not used for longest goes.
- The disc behind the menus is ten layers less than 1 of depth apart, and the console rounds each corner: with rounder triangles a layer
  went through another. `round_flat` (`gs.c`) puts them in the disc's plane, in the order they come.
- CHARACTER SETTING (`func_00204890`) leaves the last number of a piece as the stack had it: 0 on the console, a black column here.
- The main menu (`mainmenu.c`): NETWORK MATCH is NETPLAY, and over it there is ATOMISWAVE. Both sound and do nothing yet. Their names are made of the
  letters of the game's own picture. ATOMISWAVE is to the right of SINGLE PLAY's VS and over NETPLAY.
- Yuri (`arcade_data.c`): 21 bytes of her motions as the arcade has them, with the arcade's rules only. Found first by ATG (Mad Gear); the 21
  are the cartridge's own, compared here. See below.
- STAGE (GAME): every fight in the same one (`training_stage`, called from `stage.c`), but for the demo, the challenges and PRACTICE. Each version has
  its own list.
- LEADER DESPERATION (TRAINING), in both versions: anybody may do the leader's move (`training_leads`). The game's own PRACTICE allows it with one value of its gauge
  option (`D_009CB246` 3).

- PRACTICE's COUNTER ON (`func_0033A9B0`) made every kind of hit below 5 a 4, where a real counter makes 1 -> 3 and 2 -> 4. The game's table of
  reactions (`D_009BB840`) differs between 3 and 4 in 12 of its 80 levels: another reaction, mostly in the air. Seen first by ATG (Mad Gear); the
  fix is ours. `func_0033AAA0`, of the throws, looks at the side of who throws, as it should: left as it is.

## The characters against the arcade's

The 40 of the arcade, `PLA` and `PLA2` (what GAME VERSION: ARCADE uses) against the cartridge's blocks, with every motion read step by step (length,
flags, pictures, boxes, commands, sounds) and the pictures compared by what is on them. The same but for this, and for what everybody got for the
added characters (motions 901 to 947, the tables by state):

| Who | What differs on the console | |
| --- | --- | --- |
| Yuri | 43 the roll 3 frames longer; 141 a landing 3 shorter; 157 to 159 a run 3 slower to start; 175, 176 the fireball 4 slower; 178, 179 after it 8 and 2 shorter; 193 a super's box bigger | put as the arcade's |
| Shion | 99, 303, 305, 306 may be cancelled into one more group of moves; longer scripts, and 12 pictures; another mind for the computer | as the console has it |
| Magaki | 81 to 116, nine motions: the same cancel; 5 values in sections 0 and 1; takes other damage as the computer's; 16 pictures | as the console has it |
| Kyo | 137, 138, 140: a step no longer asks for the next line of voice | nothing to be seen |
| Momoko | 161: one sound less | nothing to be seen |
| Gato | 356 to 359: poses, 15 pictures more | nothing in the fight |
| Silber | 365: one picture | nothing in the fight |
| Terry, Ralf, K', Maxima | tables of the computer's mind | not when a person plays |

Shion and Magaki stay as they are: bosses, not allowed in tournaments (decided 24 Dec 2026).
Yuri's 227 to 242 are effects that the arcade has not, and no script asks for them. Not compared: the code of both versions, and the seven added.

## 480 lines, as the arcade

The game still thinks in 640 x 480, as on the arcade's board, but the console draws 448: with `D_009CB280` 0 (GRAPHIC SETTING, SCREEN TYPE A, as it
comes) 16 lines above and 16 below are left out; with 1 (TYPE B) all are squeezed. Here nothing is left out. gs.c gives the game's two pictures and their
depth a place of their own after the console's 4 MB (`placed`), of 480 lines, and moves all that is drawn 16 down (`ABOVE`); what wipes or
tints the 448 from side to side does it with the 480. The game's code is not touched, and what comes out is its own full picture: the score, the
floor, the feet and the proportions. The hitboxes, that were in the arcade's 480, now fall where they should.

- SNK's logo and the title's pictures are of 592 x 444 (4:3) in a black frame: they are shown without it (`view`, scenes 0 and 0x100).
- The selects draw from line 24 to 459: a black strip above and below, that is in the game's own drawing.
- `resolution` is now in times 640 x 480.
- STAGE 01, the time attack's and NEOGEO's line: the console's version had them 16 dots higher and with wider steps between letters. They are where the arcade
  has them, and as close (`port_text_step`, tools/portprep.py).

SDL is 3.4.22 with one change of ours, `port/sdl.patch` (`make sdl` puts it): with Direct3D 12 its fences went back to 0 each time, and Direct3D wants
them only to go up. Measured in Wine, 24 Dec 2026, V-SYNC off: in a fight SDL has 1 or 2 jobs waiting at most, with Vulkan and with Direct3D 12, and 22 while
it loads. On a real one (RTX 3070 Ti Laptop, Windows, V-SYNC off, Direct3D 12)
the slowest frame of each ten seconds of a fight was between 4.0 and 7.3 ms, and 22.1 while one loaded; without the change it was not measured there.

Another RENDERER with RESTART GAME needs a new window; a picture of the old one stays on the screen until the new one has shown four.

## The arcade and the console together

One program, `kofxi.exe`, has both. ATOMISWAVE in the main menu (or F1, ARCADE VERSION) opens the arcade version in the same place of the
screen, from its opening; PS2 VERSION in its F1 menu comes back to the main menu. Both ask first, and say it if a game is going to end. Each one is the whole port, as it is alone:

- `make -C port WIN=1` with the arcade's folder beside `ps2` (or `ARCADE=folder`; `ARCADE=` without it) also makes that port with its own Makefile
  (`make -C port united`): one object with only two names to be seen, `atomiswave_run` and `window_gone`. 155 names are of both games, so
  no other can be; the variables that `config/aliases.tsv` puts at a place of another have `aw_` in front. (One had not: `g_8C368980`, where each of
  the winner's portraits begins, was the console's, and the portraits came out as pieces of the stage.) Without the copy the program is made with this version only.
- `port/src/united.h`, there, is all they say to each other: where the window is, the disc's files, the options.
- The arcade opens its window where this one is, and this one goes when that one has shown three frames. The same to come back. This game's memory
  stays as it was and its watchman (image.c) sleeps. The arcade has a stack of its own, a
  fiber of Windows, for each to be left in the middle of its loop: all of it is one thread.
- Coming back, whoever was in the menus is where he was. From anywhere else the console starts again (as RESTART GAME) and goes straight to its main
  menu, without being seen: the arcade's last picture stays meanwhile (`port_to_menu`). The arcade starts again each time, without SEGA's, SNK's and
  ADX's logos: with credits or in free play too, where the board would go to the title. The arcade's tests still have them.
- Who has only one of the two plays that one: without the disc's image the program offers the arcade, and without `kofxi.zip` it stays here.

Everything is next to the program (folders.c):

    kofxi.ini, kofxi.log
    data/ps2                  the disc's files
    data/atomiswave           the cartridge's, and in guest/ the PS2 version's characters as the arcade wants them, made from data/ps2
    saves/ps2                 the memory card
    saves/atomiswave          rankings, play time
    saves/recordings.bin      the dummy's recordings, of both versions
    replays, overlays

The folders of before (`data/ps2`, `memcard`, `data`, `guest`, `saves/*.bin`) are moved there at the start. `kofxi.ini` is of both (ini.c): training, controls,
video and sound are common; `[ps2_...]` and `[atomiswave_...]` are of one only, and each version leaves the other's as it was. What is the
same choice in both games (language, how to play, hidden and boss characters, same characters, select time) is in `[both_games]`, and `resolution`
is one for the two. An older file's copies of them, `atomiswave_resolution` too, are left out the next time it is written.

RESTART GAME stays in the same program and window, for whoever started it (a frontend) not to believe that it ended: the console's memory is filled again
and the port's variables go back to what they were before the first instruction (`point_first`, `point_restart`: the list the training point
already had), as restart.c does in the arcade's port. If RENDERER is another one, the window is changed for another in its place.

The disc is looked for next to the program and in `roms` and `rom`, any `.iso` there is, and it is the program's checksum that says which. Windows' dialog
comes only if there is none or none will do. Each version has its own `language`.

GAME OPTION has no GRAPHIC SETTING: it was for a television (the picture's place, its lines, how sharp it went out), and what a save has
of it does not count. Its DEMO CUT is STORY SCENES in F1, GAME.

## The command line

`kofxi --help` says it all: `--disc` (its name alone is enough, from any folder), `--data`, `--fullscreen`, `--windowed`, `--renderer`, `--gpu`,
`--resolution` and `--arcade`, which starts in the arcade version. They count for that time only and kofxi.ini keeps its own.
For frontends, who was started ends only when the game does, also with `--arcade` and when the program starts itself
again for the card. The tests' options
(`--frames`, `--shots`, `--keys`...) are in `options()`, main.c, and out of the help.

## The game's files

The program does not play from the disc image. The first time it takes from it what the game needs to `data/ps2`, next to the program
(`data` in kofxi.ini, `--data`), and from then on the image is not used nor asked for: 826 files, 1.2 GB of the disc's 2.4. What
stays out: `KOF_0000.DAT` and `KOF_0001.DAT`, which are 1.2 GB of zeros, Sony's network programs (`NF`, `NTGUI2`, `NF25_CD.ELF`...) and the
console's modules. The image: `--disc`, `disc` in the settings of older builds, kofxi.iso, or a dialog.

- The game asks for its files by their place on the disc, from a table of its own. `index.txt` has the place, size and name of each, and
  `disc_read` gives what is there from its file. It is written the last: without it, or with a file missing, the program takes the
  files again, but only the ones that are not whole.
- The game's program is checked first (CRC 61139BB3): this port's C is of that one. A modified disc is refused.
- The same 5,000 frames from the folder and from the image leave the same memory. With `--frames`, `--disc` still reads the image (tests).
- The folder is the player's own copy: it is not to be shared, nor goes into this repository.

## English, Spanish and HOW TO PLAY

They are from [The King of Fighters XI International](https://github.com/vans1belmont/kofxi-international), by Vans, with his permission:
the winner's phrases, the subtitles of the scenes, the pictures with text, HOW TO PLAY before the characters are chosen, and what he
mended in the stages. His hit boxes and his own page of options are not used: the port has its own (F1, GAME: LANGUAGE and HOW TO PLAY).

His patch is not in this repository. Put `KOFXI_International_PS2.xdelta` (CRC F1295FA3) in `build` before `make -C port`, and it goes
inside the program; without it, the program looks for it next to itself, and if there is none the game is in Japanese.

The patch is a VCDIFF of the whole disc, so `port/src/language.c` reads it itself, once: it takes the unchanged bytes from the player's
folder and keeps only the sectors that change, in `data/ps2/international.bin` (6 MB, 3 seconds). From then on `disc_read` puts them over the disc.
The log says how many of its parts came out with the patch's own checksum; only with all the files of the disc can they all be right.
The files he adds go in the game's table of files, in the places of Sony's network programs. What he changes in the program's code is in the
game's C, under `KOFXI_PORT`: `font.c` (the letters are kept), `select.c` and `howto.c`, `stage.c`, `dirtask.c` (phrases of three lines).
