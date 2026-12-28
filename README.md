# KOF XI United

**The King of Fighters XI, arcade (Atomiswave) and PlayStation 2: both versions rebuilt from C, and one native program for Windows
that plays the two.** It is not an emulator.

- **One program, two versions.** The PlayStation 2 version's main menu has an `ATOMISWAVE` entry that goes to the arcade version, and
  both share the options, the training tools and the controls.
- **The same picture and sound in both,** with the best of each: the arcade's 480 lines, and the disc's 48,000 Hz music.
- **HD text,** redrawn sharp, up to 3840 x 2880.
- **Training in any fight:** frame meter, hitboxes, damage and stun; and in PRACTICE, a dummy that records.
- **Netplay with rollback,** by internet or at home, with a six letter code: no account, no VPN, no ports to open by hand.
- **Event mode** in the arcade version, with sets to 3, 5 or 10 and REMATCH after each match, and **replays** you can take over.
- **Two matching decompilations:** the C gives back SNK's own programs, byte for byte.

| PlayStation 2 | Its main menu, with `ATOMISWAVE` |
|---|---|
| ![A fight of the PlayStation 2 version](docs/images/ps2-fight.jpg) | ![The main menu](docs/images/ps2-menu.jpg) |

The arcade version in 16:9, with the hitboxes, the frame meter and what each player presses:

![Training tools in the arcade version](docs/images/arcade-training.jpg)

[All the features](#features) are below.

> **No ROMs, disc, graphics, music or voices are included. You need your own copy of the game.**
>
> Made with the help of AI: Anthropic's Claude, directed and tested by a person.

## Play

You need Windows 10 or 11, some 1.5 GB of disc space, and:

- **Your disc image of the PlayStation 2 version** (`.iso`): The King of Fighters XI, Japan, SLPS-25660, not modified.
- **Your arcade ROM set**, `kofxi.zip`, the one MAME and Flycast use. It is optional: it adds the arcade version, and its effects and
  echo to the sound of the PlayStation 2 version.

Then:

1. Get the zip from the [releases](https://github.com/LetramChi/kofxi-united/releases) and extract it to a folder of its own, not in
   *Program Files*.
2. Put your `.iso`, and your `kofxi.zip` if you have it, next to `kofxi.exe` or in a folder called `roms` there.
3. Open `kofxi.exe`. The first time it takes the games' files out to `data`; after that the `.iso` and the zip are not needed.

The program is not signed, so Windows may show a warning.

### Keys

| | Keyboard | Xbox | PlayStation |
|---|---|---|---|
| Move | arrows | D-pad or left stick | the same |
| Light punch, strong punch | A, S | X, Y | square, triangle |
| Light kick, strong kick | Z, X | A, B | cross, circle |
| Special attack | D | RB | R1 |
| START | 1 | START | OPTIONS |
| Coin (arcade), SELECT (PlayStation 2) | 5 | BACK | SHARE |
| Options | F1 | GUIDE | PS |

In the menus of the PlayStation 2 version, A (cross) accepts and B (circle) goes back; `CONFIRM BUTTON` in F1, `GAME`, makes it the other way, as in the console.
All of them can be changed in F1, `CONTROLS`. F1, `HELP`, `HOTKEYS` has the rest. [arcade/PLAYING.md](arcade/PLAYING.md) is the whole
guide; it is written for the arcade version, and most of it is the same in the other.

### Play online

In the main menu, `NETPLAY`. It is the arcade version, in event mode, so both players need the disc image and `kofxi.zip`, and the same release of this program.

| One creates the room | The other one enters the code |
|---|---|
| `CREATE ROOM`, with left and right for the set. The code is copied by itself: send it | `ENTER CODE`: type it or paste it |

![A room, with its code](docs/images/netplay.jpg)

- The fight starts by itself. While you wait you can go to `PRACTICE`: the room stays open.
- `WHO CAN JOIN` has to say `ANYONE WITH THE CODE`. If it says `ONLY THIS NETWORK`, that PC has not reached the code server.
- If Windows asks about the firewall, allow it in both.
- The two PCs talk directly to each other, ciphered. The code server only introduces them. As in any direct connection, each one could find out the other's IP address; the game never shows it.
- Some networks do not let two PCs connect directly, mobile data above all. The game says so. Try with the other one creating the room, or with another connection.

### For frontends

`kofxi.exe` takes these, for that time only. It ends when the game does.

| Option | |
|---|---|
| `--arcade` | starts in the arcade version |
| `--fullscreen`, `--windowed` | whatever `kofxi.ini` says |
| `--renderer NAME` | `auto`, `vulkan`, `d3d12`, `opengl` or `software` |
| `--gpu NAME` | `auto`, `dedicated` or `integrated`, for laptops with two graphics cards |
| `--resolution N` | `auto`, or 1 to 6 times the original size |

`kofxi.exe --help` has them all.

### If something goes wrong

Open an [issue](https://github.com/LetramChi/kofxi-united/issues), say what you were doing, and attach `kofxi.log`, which is next to the
program.

## Features

| The F1 menu | The event mode, after a match |
|---|---|
| ![The options](docs/images/f1-menu.jpg) | ![REMATCH, order, leader, characters or exit](docs/images/arcade-event.jpg) |

PRACTICE, with its new pages:

![The page DUMMY of PRACTICE](docs/images/practice.jpg)

The original texts (FILTER OFF) and the HD ones:

![The same frame with the original texts and with the HD ones](docs/images/hd-text.jpg)

**In both versions**

- The same F1 menu, with the options shared: language, characters, resolution and training.
- Picture by the graphics card (Direct3D 12, Vulkan or OpenGL) at up to 3840 x 2880, or as the window asks. 4:3, or 16:9 with
  panels at the sides for the teams and what each player presses.
- HD text: the fight's signs, names, menus, small letters, winners' phrases, HOW TO PLAY, the challenges, the gallery and the skill list redrawn sharp, with straight lines and curves.
- HD faces in the select screen, and the logo: made from your own files, on your PC, the first time (a minute or two, in the background; 71 MB in `data/hd`).
- The best sound of each version in the two: the disc's 48,000 Hz music, the cartridge's effects of the fighters and the board's echo.
- English and Spanish, by Vans, besides Japanese.
- Training in any fight: a frame meter, hitboxes, the damage and stun of each combo, input history, slow motion and frame by frame,
  and a point to go back to.
- Hidden and boss characters from the start, a team with repeated characters, and the stage you choose.
- Xbox, PlayStation and Switch gamepads and sticks, with a quick remap and a tester. TYPE A or TYPE B for the buttons, or your own. Gamepads and headphones can be plugged and unplugged while you play.
- One window for the two versions: going from one to the other does not close it.

**Arcade (Atomiswave)**

- **Netplay** with rollback (GekkoNet), in event mode: rooms by code, in one network or by internet, the delay chosen from the ping, sets to 3, 5 or 10 and rematches without leaving, and PRACTICE while you wait. Every fight is kept as a replay.
- **Event mode**, for tournaments and for two friends: no coins, sets to 3, 5 or 10, and after each match both choose between REMATCH,
  the order, the leader, other characters or EXIT.
- The seven fighters of the PlayStation 2 version, when its disc is there: Mai, Robert, Mr. Big, Geese, Tung, Hotaru and EX Kyo.
- REPLAYS, in the main menu: the fights of NETPLAY, by sets, and the ones offline if you want. Back and forward, and you can take the controls in the middle of one.
- Free play, and the board's most used settings in the menu.

**PlayStation 2**

- **The picture of the arcade:** its 480 lines whole. The console drew 448 and lost the 16 at the top and the 16 at the bottom.
- PRACTICE with two more pages: a dummy that guards, escapes throws, rolls, comes out of a stun as fast as you want and hits back, with four
  recordings; and life, power, skill and stun as you want them, with the rules of either version.
- The skill list in the language you choose, with the names players use; and what each challenge asks for, in English and Spanish.
- EXIT GAME in the main menu, and CONFIRM BUTTON: cross, as it comes, or circle.
- The arcade's Yuri when GAME VERSION is ARCADE, and the arcade's HOW TO PLAY.
- It starts after SNK's logo and loads your save without asking. The gallery is open from the start.
- The hits at 24,000 Hz, which are on the disc and the console did not use.

### Not there yet

- Netplay for networks that do not allow a direct connection, and spectators.
- The event mode and the replays in the PlayStation 2 version.
- Systems other than Windows.

## Build

On Linux, or WSL on Windows, with MinGW-w64 (32 bits), Python 3, CMake, Ninja and git:

```
make sdl      # once: SDL 3
make          # ps2/build/port/win/kofxi.exe, with the two games
```

Nothing of the games is needed for that. To check that the C still gives SNK's own programs, `make check-arcade` needs your ROM
set and Sega's SDK ([arcade/BUILDING.md](arcade/BUILDING.md)), and `make check-ps2` needs your disc and Metrowerks' compiler
([ps2/README.md](ps2/README.md)).

## What is where

| | |
|---|---|
| `arcade/` | the Atomiswave version: its C, the board's library, its tools and its PC port |
| `ps2/` | the PlayStation 2 version: its C, its tools, its PC port and the program that joins the two |
| `port/` | what the two PC ports have in common |
| `server/` | the code server of the netplay, and how to put it on Cloudflare |

Each folder has its own README and documents. [ps2/docs/port.md](ps2/docs/port.md) describes the program with both games.
[docs/netplay.md](docs/netplay.md) explains how the rollback netplay is made, step by step, for other games too.

## Contributing

A change to the game's C must keep the byte match of both originals: what is only for the PC goes under `KOFXI_PORT`. Texts on
the screen, in `kofxi.ini`, in the documents and in the code are in English. See [arcade/CONTRIBUTING.md](arcade/CONTRIBUTING.md).

## Credits

- gibletto's [mvc2-naomi-dc](https://github.com/gibletto/mvc2-naomi-dc): one module of the board's library, `syChain.c`, is written
  after its version. It is only in the arcade's decompilation, not in the PC program.
- ez2torta, for what he found out about the arcade's kit and compiler and his part of the board's library.
- Vans, for [The King of Fighters XI International](https://github.com/vans1belmont/kofxi-international): its languages,
  HOW TO PLAY and mended stages, used with his permission.
- ATG, for his notes in [KOFXI Mad Gear Edition](https://github.com/ATG213/KOFXI-Mad-Gear-Edition): the format of the save, where
  things are in the PlayStation 2's memory, and Yuri's differences from the arcade. None of its code is here.
- odabugs' [kof-combo-hitboxes](https://github.com/odabugs/kof-combo-hitboxes), for where the fighters and their boxes are.
- MAME and Flycast, for the facts about the board; [wibo](https://github.com/decompals/wibo), which runs the old compilers on Linux.

The full lists are in [arcade/README.md](arcade/README.md#credit), [ps2/README.md](ps2/README.md#credits) and
[ps2/docs/sources.md](ps2/docs/sources.md).

## License

Copyright (C) 2026 LetramChi and contributors. [AGPL-3.0](LICENSE) for what they wrote, with one more condition: **if you share
this work, or something based on it, you must credit it:**

> Based on KOF XI United by LetramChi and contributors, https://github.com/LetramChi/kofxi-united

[NOTICE.md](NOTICE.md#credit-additional-terms) has the exact terms, and says what the license does not cover.
