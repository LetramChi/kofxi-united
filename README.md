# KOF XI United

**The King of Fighters XI, arcade (Atomiswave) and PlayStation 2: both versions rebuilt from C, and one native program for Windows
and Linux that plays the two.** It is not an emulator.

- **One program, two versions, in one window.** `ATOMISWAVE`, in the PlayStation 2 version's main menu, goes to the arcade version. They share the
  options, the controls and the training tools, and look and sound the same.
- **Netplay with rollback,** by internet or at home, with a six letter code. No account, no VPN, no ports to open by hand.
- **HD:** texts, menus and faces redrawn sharp, up to 3840 x 2880.
- **PRACTICE for serious training:** a dummy that guards, reacts and plays eight recordings; and frame meter, hitboxes, damage and stun in any fight.
- **The seven fighters of the PlayStation 2 version, in the arcade one.**
- **Event mode** with sets to 3, 5 or 10 and REMATCH, and **replays** you can take over.
- **Two matching decompilations:** the C gives back SNK's own programs, byte for byte.

![The same frames, original and in HD](docs/images/hd-text.jpg)

| PlayStation 2 | Arcade, with Mr. Big and Mai |
|---|---|
| ![A fight of the PlayStation 2 version](docs/images/ps2-fight.jpg) | ![The arcade's character select, with fighters of the PlayStation 2 version](docs/images/arcade-select.jpg) |

[Play](#play) · [Play online](#play-online) · [Features](#features) · [Build](#build) · [Credits](#credits)

> **No ROMs, disc, graphics, music or voices are included. You need your own copy of the game.**
>
> Made with the help of AI: Anthropic's Claude, directed and tested by a person.

## Play

You need Windows 10 or 11, or Linux ([a Steam Deck too](#linux-and-steam-deck)), some 1.5 GB of disc space, and:

- **Your disc image of the PlayStation 2 version** (`.iso`): The King of Fighters XI, Japan, SLPS-25660, not modified.
- **Your arcade ROM set**, `kofxi.zip`, the one MAME and Flycast use. It is optional: it adds the arcade version, and its effects and
  echo to the sound of the PlayStation 2 version.

Then:

1. Get the zip from the [releases](https://github.com/LetramChi/kofxi-united/releases) and extract it to a folder of its own, not in
   *Program Files*.
2. Put your `.iso`, and your `kofxi.zip` if you have it, next to `kofxi.exe` or in a folder called `roms` there.
3. Open `kofxi.exe`. The first time it takes the games' files out to `data`; after that the `.iso` and the zip are not needed.

The program is not signed, so Windows may show a warning.

Some antivirus programs may block it by mistake, as they do with new programs that few people have. **Do not turn your antivirus off for it.** Look first at whether your
zip is the one published here: in the release's page, GitHub shows its `sha256`, and in PowerShell this says what yours is:

    Get-FileHash kofxi-united-X.Y.Z.zip

If they are not the same, delete it. If they are, and it is still blocked, [tell us](https://github.com/LetramChi/kofxi-united/issues) the name of the detection, or [build it](#build) yourself.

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
| Accept, in the menus | Enter or Z | A | cross |
| Back, in the menus | Esc or X | B | circle |

In the menus of the PlayStation 2 version, A (cross) accepts and B (circle) goes back; `CONFIRM BUTTON` in F1, `CONTROLS`, makes it the other way, as in the console.
The buttons that the game draws are those of your gamepad, PlayStation's or Xbox's; `BUTTON ICONS`, in the same page, chooses them by hand.
Esc asks to leave the game in the PlayStation 2 version's main menu, and Esc or B (circle) in its title and its demonstration; and in the arcade version, while nobody plays, Esc or B (circle) asks to go back to that menu. With `--arcade` there is no such menu, and it asks to exit the game.
All of them can be changed in F1, `CONTROLS`, but Esc. F1, `HELP`, `HOTKEYS` has the rest. [arcade/PLAYING.md](arcade/PLAYING.md) is the whole
guide; it is written for the arcade version, and most of it is the same in the other.

### Play online

In the main menu, `NETPLAY`. It is the arcade version, in event mode: both players need the files of the two versions ([Play](#play)) and the same release of this program.

| One creates the room | The other one enters the code |
|---|---|
| `CREATE ROOM`, with left and right for the set. The code is copied by itself: send it | `ENTER CODE`: type it or paste it, and `JOIN` |

- **Private or open**: a room is private at first, and only who has its code can join. Put `WHO CAN JOIN` in `ANYONE` and it is also in `OPEN ROOMS`, with your name, country, set and score: anyone may join or watch from there, without a code. Who joins may see the IP of your PC, as in any direct connection. The two kinds have the same: up to ten, turns and chat.
- In the room you see each other, the set and the ping. The match starts when both say `READY`. If the host changes the set, both have to say it again.
- `BUTTONS`, in the room and while you wait for your rival: press each one to see what the fight gets. Hold START, and you can choose the controller, `TYPE A` or `TYPE B`, or `REMAP` them. It is the same as in F1, for the two versions, and it is there between matches too.
- While you wait you can go to `PRACTICE`: the room stays open, the game tells you when your rival is there, and holding START takes you back to the room.
- After the match, `EXIT` goes back to the same room, for another set.
- **Several in a room**, up to ten: who waits is in `NEXT`, the winner stays and who loses goes to the end of the line. `PASS` gives your turn away, and `WATCH` is only to look; the host may do it too. If he leaves, the room goes on.
- **To watch**: the same code, and `WATCH`. Up to eight see each fight two or three seconds later, and it stays in their `REPLAYS` if they keep the ones of NETPLAY. The host can take anybody out.
- **Chat**: in the room and between fights, for all. In a fight only the two players write, and nobody else sees it: `T` on the keyboard, or hold BACK on the gamepad for the phrases. Nothing of it is kept.
- If `WHO CAN JOIN` says `ONLY THIS NETWORK`, and not `ONLY WITH THE CODE`, that PC has not reached the code server, and the line below says if it is your internet or the server.
- If Windows asks about the firewall, allow it in both.
- The two PCs talk directly to each other, ciphered. The code server only introduces them. If somebody watches, the fight's buttons, the names and what is said out of the fights go to him through that server, that does not keep them. As in any direct connection, each one could find out the other's IP address; the game never shows it.
- The game asks your router to open the port, by UPnP or NAT-PMP, and to shut it when you leave (`netplay_open_port = OFF` in `kofxi.ini` does not). If one of the two routers does it, nearly any two networks connect.
- If neither does, some networks do not let two PCs connect directly, mobile data above all. The game says so. Try with another connection.

### Linux and Steam Deck

The release has `kofxi-united-X.Y.Z-linux.AppImage`: put it in a folder with your files, let it run, and open it. In a Steam Deck, add it to Steam as a non-Steam game;
the menu of the options is START + BACK there. It needs the 32-bit libraries that come with Steam. Windows and Linux play online with each other, if both have the same release.
[docs/linux.md](docs/linux.md) has the rest.

### For frontends

`kofxi.exe` takes these, for that time only. It ends when the game does.

| Option | |
|---|---|
| `--arcade` | the arcade version alone: without the main menu, nor a way to it |
| `--fullscreen`, `--windowed` | whatever `kofxi.ini` says |
| `--renderer NAME` | `auto`, `vulkan`, `d3d12`, `opengl` or `software` |
| `--gpu NAME` | `auto`, `dedicated` or `integrated`, for laptops with two graphics cards |
| `--resolution N` | `auto`, or 1 to 6 times the original size |

`kofxi.exe --help` has them all.

### If your PC is slow

In F1, `VIDEO & SOUND`, `GRAPHICS` is the first option, for the two versions:

| | |
|---|---|
| `AUTO` | As it comes. The picture is as large as the window asks and the PC can, up to 1920 x 1440. With less than four processors it begins at 640 x 480; and if the graphics card does not arrive, it goes down by itself and remembers it. Choose `AUTO` again, and it finds out from the start |
| `LOW` | For slow PCs: 640 x 480, the window in 4:3, no `SCANLINES` nor `CRT`, and no HD faces nor texts |
| `HIGH` | 1920 x 1440 always, whatever the window: sharper in a small one |
| `CUSTOM` | You have changed one of those options yourself |

None of them changes how the game plays, nor NETPLAY. What helps besides:

- `RENDERER` in `AUTO`. `SOFTWARE` is the slowest: the processor draws everything. It is only for when there is no graphics card that can.
- `FRAME METER`, `HITBOXES` and `INPUT HISTORY`, in `TRAINING`, off.
- A laptop plugged in and not saving energy, and no other programs working behind, those that record or share the screen above all.
- `V-SYNC` does not make it faster.

`SHOW FPS` tells how it goes: it should stay at 60. If with `LOW` it does not, open an issue with your `kofxi.log`: it says where the time goes.

### If something goes wrong

Open an [issue](https://github.com/LetramChi/kofxi-united/issues), say what you were doing, and attach `kofxi.log`, which is next to the
program. If you have opened the game again since then, the one of that time is `kofxi-before.log`. If two PCs do not connect, the log of either says why, and how both routers are; it has no address.

## Features

### Training

In any fight of the two versions, in F1, `TRAINING`: frame meter, hitboxes, the damage and stun of each combo, what each player presses,
slow motion, frame by frame, and a point to go back to. The meter says each move's startup, active, recovery and total, who has the
advantage after it, and with a white line, when no blow can touch the fighter. This is the arcade version in 16:9:

![Training tools in the arcade version](docs/images/arcade-training.jpg)

### PRACTICE

The PlayStation 2 version's PRACTICE has four pages. L1 and R1 (LB and RB) go from one to another:

![The four pages of PRACTICE](docs/images/practice.jpg)

| Page | |
|---|---|
| `PRACTICE` | The game's own, with a better `GUARD` (all, random, after 1, 2 or 3 hits, or crushed), and `POWER` and `SKILL`: full, empty, at the stocks you want, or back after each combo |
| `DUMMY` | Throw escapes, ukemi and stun recovery; and what it does `WAKING UP`, `AFTER GUARD` and `AFTER A HIT`: one of your recordings, any of them, a guard cancel or a saving shift, at once or some frames later |
| `RECORDING` | Eight slots that are kept, each with its chance of being played |
| `FIGHT` | The rules of either version, life, guard gauge, stun and leader; the last combo and the best one; and the gaps in the guard |

### Netplay, event mode and replays

They are in the arcade version.

| The open rooms | A room, and who waits for his turn |
|---|---|
| ![The rooms that anyone may join, with their country, set and score](docs/images/open-rooms.jpg) | ![A room: the two who play, the line, who watches and the chat](docs/images/netplay.jpg) |

| Your buttons, before the fight | After a match |
|---|---|
| ![BUTTON CHECK: the lever and the five buttons, with what each one does](docs/images/button-check.jpg) | ![REMATCH, order, leader, characters or exit](docs/images/arcade-event.jpg) |

- **Netplay** with rollback (GekkoNet): rooms by code or open to anyone, with turns for up to ten, a button check before the fight and between matches, both say READY, the delay chosen from the ping, rematches without leaving, PRACTICE while
  you wait, spectators with the same code, chat, and the ping beside the frames per second. The meter and the hitboxes are off in the match, and are there in its replay.
- **Event mode**, for tournaments and for two friends: no coins, sets to 3, 5 or 10, and after each match both choose between REMATCH,
  the order, the leader, other characters or EXIT.
- **Replays**, in the main menu: every fight of NETPLAY, by sets, and the ones offline if you want. Back and forward, and you can take
  the controls in the middle of one.

### Picture and sound

- By the graphics card (Direct3D 12, Vulkan or OpenGL), at up to 3840 x 2880 or as the window asks. 4:3, or 16:9 with panels at the
  sides for the teams and what each player presses.
- HD texts, with straight lines and curves: the fight's signs, names, menus, winners' phrases, HOW TO PLAY, the challenges, the
  gallery, the rankings and the skill list.
- HD faces and logo, made from your own files, on your PC, the first time (a minute or two, in the background; some 130 MB in `data/hd`). With RESOLUTION at 640 X 480 they are not made, and with less than four processors, not during a fight.
- `CHARACTERS`, in `VIDEO & SOUND`, for the two versions: `SMOOTH`, as the arcade and the console draw them, or `PIXEL`, sharp. The rest of the picture does not change.
- The PlayStation 2 version has the arcade's 480 lines whole. The console drew 448, without the 16 at the top and the 16 at the bottom.
- The best sound of each version in the two: the disc's 48,000 Hz music, the cartridge's effects of the fighters and the board's echo.

### Everything else

| The main menu | The F1 menu |
|---|---|
| ![The main menu, with ATOMISWAVE](docs/images/ps2-menu.jpg) | ![The options](docs/images/f1-menu.jpg) |

- English and Spanish, by Vans, besides Japanese. The skill list and the challenges too, with the names players use for the moves.
- Hidden and boss characters from the start, a team with repeated characters, the stage you choose, and the gallery open.
- The seven fighters in the arcade version, when the disc is there: Mai, Robert, Mr. Big, Geese, Tung, Hotaru and EX Kyo.
- Xbox, PlayStation and Switch gamepads and sticks, with a quick remap and a tester. `TYPE A` or `TYPE B` for the buttons, or your own: the two versions share them.
  Gamepads and headphones can be plugged and unplugged while you play.
- The buttons on the screen are those of your gamepad:

![KEY SETTING, with a PlayStation gamepad and with an Xbox one](docs/images/button-icons.jpg)

- Free play, and the arcade board's most used settings in the menu.
- The arcade's Yuri and HOW TO PLAY in the PlayStation 2 version too. It saves your progress and options by itself, and loads them without asking.

### Updates

The program can update itself. In F1, `UPDATES`, in both versions:

| | |
|---|---|
| `ASK ME` | As it comes. When there is a new release, it tells you as soon as the game opens |
| `AUTOMATIC` | It gets it by itself, for the next time you play |
| `OFF` | It only looks when you go to NETPLAY |

NETPLAY is only for the last release: if there is a newer one, it asks you to update before you go in, also if you had skipped it.

The version you had stays in `backup/kofxi.exe.old` (`backup/kofxi-united.old` in Linux). To go back, delete `kofxi.exe`, move that one to its place and take the `.old` off its name.

### Not there yet

- Netplay for networks that do not allow any direct connection, and the two players' addresses hidden from each other.
- The event mode and the replays in the PlayStation 2 version.
- macOS.

## Build

For Windows, on Linux or WSL, with MinGW-w64 (32 bits), Python 3, CMake, Ninja and git:

```
make sdl      # once: SDL 3
make          # ps2/build/port/win/kofxi.exe, with the two games
```

For Linux it is `make sdl-linux` and `make linux`: [docs/linux.md](docs/linux.md).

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
[docs/preservation.md](docs/preservation.md) tells how to build each original game again, and each one by itself, and what to keep for it.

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
