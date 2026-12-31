# The PC port

`port/` builds SNK's source (`src/game`, the same files that match the ROM) as a 32-bit PC program
and puts new code in the place of Sega's and the board's libraries. `KOFXI_PORT` is defined.

    make -C port                  # Linux, no window: gcc-multilib
    make -C port windows          # build/port-windows/kofxi.exe: gcc-mingw-w64-i686
    make -C port check            # prototypes and the variables' places

The program looks for the cartridge's files in `data`, next to it (`--data DIR` for another folder). If the
folder is not there, it makes it from `kofxi.zip` (`cart.c`); `tools/cartfs.py` does the same from Python.
Options for tests are listed in `port/src/main.c`.

| File | In place of |
|---|---|
| `sys.c` | Shinobi: memory, copies, timer; Hitachi's `rand` |
| `cart.c` | the first start: the cartridge's files out of `kofxi.zip` |
| `files.c` | the cartridge's file system (gdFs) and CRI's files |
| `board.c` | the board under its own library: switches, coins, backup memory, clock; and the game's records |
| `guest.c` | nothing: the PS2 version's seven characters, 41 to 47, with the files of the folder `guest`, which `files.c` looks in before the cartridge's. Their places in the character select, what the tables of 40 say of them, the winner's picture and phrase, and the numbers of their sounds. In `src/game` the longer tables are the port's only: the ROM's stay as they were |
| `disc.c` | nothing: makes the folder `guest` from the image of the PS2 disc: blocks, colours, voices and pictures in the arcade's formats. It was tried against `make_guest.py` of kofxi-ps2: the same bytes, but for some effects of Geese and EX Kyo that the PS2 draws its own way |
| `teams.c` | nothing: who plays chooses the dummy's team too |
| `event.c` | nothing: the event mode, new. It takes the place of the game over after a match between two players (`rndend.c` calls it). EXIT is the game over of both, also if only one is on it when the time ends: nobody goes on against the computer, nor writes his name. Also the way back from a fight to the character select |
| `hd.c` | nothing: the HD texts (always, but with FILTER OFF), the signs of the fight and the small letters made larger and without steps from the game's own sheets, once, in a thread. `gfx_hd` (raster.c) puts them in the frame the card is going to draw. The same file as in kofxi-ps2 |
| `../../port/src/words.h` | the letters of the event mode's screen and of the netplay, made by `tools/fontgen.py` |
| `text.c` | Ninja's text on the screen (`njPrint*`), for the board's menu and the game's debug pages |
| `ninja.c` | Ninja: matrices, textures, palettes, the drawing calls |
| `raster.c` | the video chip: puts the frame in order and, without a graphics card, draws it in main memory, in four threads. What it draws is the reference for the graphics card |
| `../../port/src/settings.c` | the options and `kofxi.ini`, for the two versions; `options.c`, what is only of this one |
| `../../port/src/menu.c` | for the two versions (`menu_own.c`, what is only of this one): the menu (F1; Esc and a gamepad's button, by its own options), the keys that change something at once, the pause |
| `over.c` | what goes around the picture and over it, in layers that who shows it puts together: the sides, the frames per second, the menu |
| `training.c` | the options for practice, on SNK's own debug switches (`src/game/dbgflags.cpp`), and the boxes: `debug_draw_boxes`, that nothing in the game calls |
| `sound.c` | the sound driver's one-shots (`.OSB`, the chip's 4-bit samples), the ADX music and voices, and the mixer |
| `effects.c` | the sound chip's effects processor: it runs the cartridge's own program (`FX_Program.fpb`), a reverberation for the one-shots whose bank asks for it |
| `gpu.c` | chooses who draws with the graphics card |
| `gpu_gl.c` | what `gpu_sdl.c` does, with OpenGL 2 and framebuffer objects, for the cards without Vulkan or Direct3D 12 (Windows) |
| `gpu_sdl.c` | the video chip too: draws the frame with the graphics card (Vulkan or Direct3D 12), through SDL's GPU library, and takes it to the screen with the filters. The frames with something written over them by the game's side (the event screen, the board's test) come drawn by `raster.c`. The shaders are in `port/shaders` (`tools/shaders.py` compiles them into `shaders.h`, with glslc). `gpu_none.c` takes its place in a build without SDL |
| `dbgwin.c` | SNK's debug windows: left out |
| `dummy.c` | the one who is there to be hit, in training: it holds the stick for the computer (asked from `player.c`) or for the second player. When an attack can reach it is SNK's own test, the one that lets a person guard; how high, the script of the attacker's move says it. And its recordings: what is pressed each frame, as back and front, put where the game keeps what the board says of a port, so it reads them as a person's. For a reversal, the lever's part goes in at once when the dummy is free, and the button in that frame |
| `meter.c` | the frame meter, from the game's own flags (attacks, is hit, a guarded hit holds it, is stopped) and the boxes in use. The advantage was tried against the game: from one training point, a button in each possible frame, and the first one that attacks |
| `angles.c` | sine, cosine and arc tangent, the same to the last bit in every PC: the C library leaves them to the processor, and Intel's and AMD's do not round alike |
| `bar.c` | nothing: over a replay, where it is and what each button does; TAKE OVER |
| `replay.c` | nothing: keeps the fights and shows them again. A file has the teams, some variables, the settings, where the random numbers are and the buttons; the fight begins in SNK's `round_start`, that makes all the rest. To go back there is a point of `point.c` every few seconds; from it the game goes on without drawing to the frame that is wanted |
| `same.c` | nothing: tests whether the same buttons make the same fight |
| `place.c` | both fighters back to the start or to a corner: it writes what `rndpose.c` does. If they are doing something, the game goes on without being shown until both stand |
| `point.c` | the training point: copies the game's variables and memory, and what each file of the port tells it of its own; `ninja.c` and `sound.c` keep the textures and the sounds. Playing the same again from it gives the same memory, byte for byte. There can be many: each one keeps only the pages that are not as in the first |
| `pads_sdl.c` | gamepads and sticks of any kind, through SDL, in a thread of their own: Windows can take a second to say what was plugged in or out, and the game does not wait for it (`pads_none.c`: a build without it; then the window reads those of XInput) |
| `window_win32.c` | the window, keyboard and gamepads |

The game draws a fighter in pieces 8 dots wide, a texture each, and smooths each by itself: drawn larger than 640 x 480 there were cuts between them. `join`
(raster.c) puts the pieces of a fighter side by side in one texture before the card draws them, so it smooths across them. It takes 0.06 ms a frame, and it is one texture
for the card instead of some 40. Not with FILTER OFF, SOFTWARE or 640 X 480. The PS2 version has no such cuts.

## The board's library

The library (`sx_*`: coins and credits, bookkeeping, the operator's test menu) is not replaced: the port builds the
original's source, `atomiswave/src/lib/sx`. The Makefile changes the addresses of the board's chips to the variables of
`board.c` and leaves out three files: `sx_Gun` (no guns), `sx_LongBook` (it writes the boot flash) and `sx_SramUtl`
(the game's own records, which are files here). The battery-backed memory is `saves/board.bin`. When the menu ends the
board restarts: `restart.c` puts the variables of the game and of the library back as they were at the start and calls the
game again, in the same process and window. `--hold` takes 0x20000 for the TEST switch and 0x40000 for SERVICE.

## What the source needed

Everything below keeps the ROM's code: SHC does not see what is inside `KOFXI_PORT` or `PORT_ONLY`.

- **Why 32 bits**: structures keep pointers in `long` members, and files see one address with
  different types. The variables keep the distances they had in the board's RAM
  (`tools/portlayout.py`), because some files read as one structure what others have as variables
  in a row.
- **Functions that must return something and do not**: the caller gets what was left in r0. Eleven
  of them, each read from the ROM's code (`PORT_ONLY(return ...)`).
- **Narrow results read as wide** (`char f()` declared `long f()` elsewhere): SHC extends them, x86
  does not. `tools/portproto.py` compares the prototypes of all files, and also the order of float
  and integer arguments, which on the SH-4 go in separate registers.
- **Order inside an expression**: `(w2 = f)->w0 = w2->w0 + x` needs the left side first.
- **double is float** (`-fpu=single`), and `short`, `char` and `float` come out of variable lists.
- **A byte before address 0**: the computer player reads `script[-1]` without a script.

## Mistakes of the game that a PC does not forgive

- `leader.c` queues the winners' portraits and frees them at once; they are read at the end of the frame. The board
  leaves freed memory as it was, Windows gives a big block back and the program crashed after a win. The port has a
  heap of its own (`sys.c`) that leaves it too.
- `demoplay.c` (`demo_texture_tiles`) keeps the addresses of variables of a function that has returned, and uses them in
  later frames if this one ran out of time. In the port they stay.
- The game measures the time left in the frame. In the port that clock goes by frames, so a slow frame (a change
  to full screen) does not leave things half loaded.

To compare the two ways of drawing: `make -C port sdl-linux` once, `make -C port`, and
`SDL_VIDEODRIVER=offscreen build/port/kofxi --no-window --random 1 --frames 40000 --compare 97` (Vulkan by software is
enough: Mesa's lavapipe, 32 bits). `--times 3 --shot N FILE` saves what the card draws at a higher resolution. The Windows program takes `--compare` too, with the renderer of `kofxi.ini`: so OpenGL is compared. A few dots on the edges of the triangles are normal; the frame that differs most is
left in `worst.ppm` and `worst_card.ppm`.

The same buttons have to make the same fight, frame by frame, or there are no replays and no game over the net.
`python3 tests/same.py` plays fights at random twice, with other rubbish in the stack and with the sound at another pace, and
goes back and plays them again; `--wine` compares the Windows program too. What is the PC's own (its clock, its processor's sines, how
fast its sound card goes) must not reach the game.

`--record` keeps the fights of a run, and `--play FILE` sees one and says whether it was the same; with `--jumps`, going back and forward at random.

To look for more: `--random`, with `--slow-clock 1200 --dirt 1`; and valgrind on a build with
`make -C port B=../build/port-vg OPT="-O1 -g -DHEAP_CHECK"`. On Windows a crash leaves `kofxi-crash.txt`; messages go to `kofxi.log` (`report.c`: also each frame that takes more than 25 ms, with where its time went), or to a console with `console = ON` in `kofxi.ini`.

## What is known to be missing

- How loud each one-shot is comes from the driver's own code and tables (`manatee.drv`); against the music it has not
  been measured on a board.
- The instrument of the board's sound test: the cartridge has only its score, so the port plays the notes with its own.
- About 60 places where gcc sees that a variable may be read before it is written. On the board the
  value is what the stack held; none has shown in play yet.
