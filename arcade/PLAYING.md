# Playing on a PC

Windows 10 or 11.

1. Make a folder of your own for the game (not inside *Program Files*).
2. Put `kofxi.exe` in it and open it.
3. If your `kofxi.zip` is not in the same folder, it asks you where it is. It is the ROM set that MAME and Flycast use;
   it has to be a zip, not a 7z.

The first time it checks the zip and makes the `data` folder (250 MB), which takes a few seconds. After that the zip is
not needed.

Windows may say that the program is unknown, because it is not signed.

## Controls

| | Keyboard | Xbox | PlayStation |
|---|---|---|---|
| Move | arrows | D-pad or left stick | the same |
| Light punch | A | X | square |
| Light kick | Z | A | cross |
| Strong punch | S | Y | triangle |
| Strong kick | X | B | circle |
| Special attack | D | RB | R1 |
| Start | 1 | START | OPTIONS |
| Coin | 5 | BACK | SHARE (CREATE) |

Player 2 uses the second gamepad (keyboard: 2 to start, 6 for a coin). `CONTROLS` changes any of them:
`DEVICE` is the gamepad of each player, `QUICK REMAP` asks for the buttons in order, START and COIN too, on a drawing of the panel (`BUTTON LAYOUT`, for each player: `TYPE A`, A C E over B D, the official one; `TYPE B`, A B E over C D. `CUSTOM` when they are in any other order: see `CHANGE BUTTONS`. The buttons are the same in the PS2 version, where `KEY SETTING` changes them too; after the five shots come the other three buttons: left or right says what they do, a taunt or several shots at once),
and `CHANGE BUTTONS` has each key and button. In `QUICK REMAP`, holding START (or Esc) stops, and
holding BACK (or F2) leaves that one as it was; a touch sets them like any other button. `TEST CONTROLLER` shows what each player sends to the game.

Xbox, PlayStation and Switch gamepads work by cable or Bluetooth, and so do most sticks, also plugged in while the game is
open; the menu uses the names written on each one. They take their number, 1 to 4, in the order they are found. One that
is unplugged and comes back is again of the same player, also with two alike; if another one takes its place, it is of that
player too. The screen says whose it is. A stick that nobody knows gets the usual order of buttons: `CONTROLS`, `QUICK REMAP`
puts it right. If one moves both players, a program (DS4Windows, Steam) is showing it twice: close it, or put `gamepads = XINPUT ONLY` in `kofxi.ini`. A
`gamecontrollerdb.txt` next to the program adds gamepads to the list of known ones.

A keyboard, or a controller with only buttons, can hold two opposite directions at once. `CONTROLS`, `OPPOSITE DIRECTIONS` says
what the game gets: `NEUTRAL` (as it comes), neither; `UP WINS`, up when it is with down, and neither of left and right;
`LAST ONE WINS`, the one pressed last. `STICK DEAD ZONE` is how far an analog stick has to go to count, 50% as it comes: less,
if it is slow to answer; more, if it moves by itself.

- **F1**: the options. The game waits. The gamepad's **GUIDE** (the Xbox button) opens them too; in
  `CONTROLS`, `MENU BUTTON` the gamepad's can be changed to **START + BACK** or to none.
- **F11** or **Alt + Enter**: full screen.
- **F2** and **F3**: the operator's two switches inside the cabinet, TEST and SERVICE. In play SERVICE gives a credit.

## The board's test menu

**F2**, or `ARCADE BOARD`, `TEST MENU` in the menu, opens the operator's menu of the arcade. It is the original one: coin
settings, the game's settings, language, bookkeeping, clearing the scores, and tests of the picture, controls and sound.

| | Keyboard | Stick |
|---|---|---|
| Next line | F2 | down, or START |
| Enter, change | F3 | any button, or START held for a second |

To leave a test, F3. `EXIT` starts the game again, as on the board. Two things only look: the clock is the PC's, and
the memory test tries the PC's memory.

The settings most used are also in `ARCADE BOARD`, without leaving the fight: free play, difficulty, the clock's speed,
continue, the win limit, VS mode, blood, flashes and the sound of the demo; how to play is in `GAME`. It is the same setting in both places. Those
of its own, as the coins for a credit, the area and the language (English, Spanish or Japanese), are kept in
`saves/board.bin`. As on the board, credits are common to both players unless its coin settings say otherwise, and
they stay when the game is closed.

## The menu

F1 opens it, and GUIDE on a gamepad (`CONTROLS`, `MENU BUTTON` changes the last). The game waits behind it. On the left what can be
done and the groups of options; on the right the options, and below what the one that is marked does. Arrows, Enter and
Esc; the stick, A and B; or the mouse. All of it is kept in `kofxi.ini`. It opens where it was left. `RESET THIS PAGE` asks twice, and
`HELP`, `HOTKEYS` has this table:

| Key | |
|---|---|
| F1 | the menu |
| F2, F3 | the board's TEST and SERVICE |
| Enter | START of 1P, if no key of the controls is Enter |
| F4 | the frame meter |
| F5, F8 | keep the training point, and go back to it |
| F6, F9 | in PRACTICE, of the PlayStation 2 version: record what it does (F6 again ends), and play it (F9 again stops) |
| Backspace | both fighters back to where a fight begins; with left or right held, to that corner (left: 1P has its back to it; right: 2P). `CONTROLS`, `CHANGE BUTTONS`, `START POSITIONS` gives it to a gamepad's button. It changes nothing else: neither life nor who fights |
| F7 | the hitboxes |
| F10 | pause, without the menu |
| F11, Alt + Enter | full screen |
| F12 | one frame, and pause. Held, one after another |

### Training

| | |
|---|---|
| FRAME METER | `BELOW`, over the power bars, or `ABOVE`, under the life bars. A cell a frame for each fighter: green, startup; red, it hits; blue, recovery; yellow, it was hit; orange, a hit it guarded holds it; grey, it jumps, runs or rolls; dark, nothing. A red line under a cell: what it threw can hit. A darker cell: the hit stops only that one. The frames in which both are stopped, and a super's flash, are not counted. In numbers, its last move: `STARTUP`, up to the first frame that hits, that one too; `ACTIVE`, `3(13)3` is twice 3 with 13 between them; `RECOVERY`; and `HIT`, `GUARDED` or `DOWN` with how many frames before the other one it can act (+) or after (-) |
| HITBOXES | of the two that fight and of what they throw, only the boxes in use. Red: it hits. Blue: it can be hit. Pink: a throw. Dark yellow: it makes the other one guard. Green: the body, that pushes. The white cross is where each one stands. No blue: nothing can hit it. They are drawn over the finished picture, no FILTER touches them, and F7 also works in the pause (F10): F12 goes frame by frame |
| Training point | it is always there: F5 keeps that moment of the fight and F8 goes back to it, as many times as you want, also from the next fights. With a gamepad, one button (L3, `CONTROLS`, `CHANGE BUTTONS` changes it), if any option of `TRAINING` is on: held half a second keeps it, a touch goes back. The same buttons give the same result, chance and all. What was sounding is not heard again; the music goes on. It is lost when the game closes or restarts, and does not work in the event mode |
| INPUT HISTORY | what each one presses, and for how many frames: `AT THE SIDES`, with the 16:9 shape, or `ALWAYS` |
| GAME SPEED | 75%, 50% or 25%, without sound. It is not kept for the next time |
| DAMAGE AND STUN | under HIT COMBO, the life and the stun that the combo takes. It comes and goes with it, and is always there; only when the game writes `COUNTER!` it goes under that. It comes on (`COMBOS`). `EVERY HIT` shows single ones too. A life bar and the stun gauge are 112 each. It is what the game really takes: the same combo changes a little by chance, and it takes less on a fighter with little life |

| SWAP CONTROLS | the controls of 1P move 2P, and the other way round. It is not kept for the next time. Not against the computer: there is nobody to move |
| THE OTHER PLAYER JOINS | puts a credit and presses START for the side that nobody plays |
| CHARACTER SELECT | leaves the fight, to choose the characters again |

### PRACTICE

It is in the main menu, in the PlayStation 2 version, and serves for both: `GAME VERSION`, in its last page, has the rules of either. START opens its menu; L1 and R1 go from a page to another.
What is chosen is kept in `kofxi.ini`.

**PRACTICE:** the game's own page, with three rows that are new:

| | |
|---|---|
| GUARD | `GUARD`, only as it stands; `ALL GUARD`, high or low, everything that can be guarded; `RANDOM`, half of the attacks; `1HIT`, `2HIT` and `3HIT-GUARD`, everything once it has been hit that many times: if it guards, the combo was not one, and it says how many frames there were to guard; `CRASH`, the first hit it guards crushes it. It cannot guard throws, nor in the air |
| POWER, SKILL | the bars of the supers and of the shifts. `RECOVERY`: spent as in any fight, and full again shortly after the combo; `FULL`; `EMPTY`; or always the same stocks |

**DUMMY**

| | |
|---|---|
| THROW ESCAPE | `ALWAYS`, or `RANDOM`, half of them: it escapes the throws that the game lets escape, in the first frame it can |
| UKEMI | the roll of A + B as it falls: `BACK`, `FORWARD`, or `RANDOM` (either, or none). Only when the game allows it: after some moves nobody can |
| STUN RECOVERY | how soon it comes out of a stun: `NORMAL`, 5 seconds; `FAST`, 2.5, as who presses without rest; `INSTANT` |
| WAKING UP, AFTER GUARD, AFTER A HIT | what it does in the first frame it can act: a `SLOT`, once, or `RANDOM`, any of them by its `CHANCE`. Record only the move: its button has to come in the first second. It says in which frame the move came out |
| F-GC, B-GC | of AFTER GUARD: a guard cancel, to the front or to the back. It costs power |
| S-SHIFT | of AFTER A HIT: another one of its team comes. It costs skill |
| DELAY | frames it waits before a slot, up to 30, in the three of them |

AFTER GUARD needs a dummy that guards: that is GUARD, in the first page.

**RECORDING**

| | |
|---|---|
| SLOT | which of the eight recordings, and how long it is. They stay in `saves` |
| RECORDING STARTS | with the `FIRST MOVE`, or after a count: then what is not pressed is recorded too |
| RECORD | your controls move the dummy, up to 20 seconds. START or F6 ends it. In the fight, F6 records too, and so does one button of the gamepad (R3, `CONTROLS`, `CHANGE BUTTONS` changes it): held half a second it records, a touch ends or plays |
| PLAYBACK, PLAY | `ONCE`; `REPEATS`, until F9; `RANDOM`, any of them each time |
| CHANCE | of this slot, when it is `RANDOM` that chooses: one with 100 % comes twice as much as one with 50 %. With less than 100 % in all, WAKING UP and the others do nothing the rest of the times |
| REPEAT PAUSE | between one time and the next |

**FIGHT**

| | |
|---|---|
| GAME VERSION | `ARCADE` or `ARRANGE`. It changes at the character select |
| LIFE OF 1P, LIFE OF 2P | what each one begins with, and comes back to after a combo |
| AUTO CHARACTER | who comes after a K.O. Only with LIFE, in the first page, in `0-LIFE` |
| GUARD GAUGE | the one that crushes the guard |
| STUN | `OFF`: nobody is ever stunned, to practise long combos; or only one of the two |
| LEADER DESPERATION | who may do it. It costs the same power |
| COMBO RECORD | the last combo and the best one: hits, damage and stun |
| GUARD GAPS | how many frames the dummy was free between two hits it guarded |

### Around the picture

As it comes there is only the game, in its 4:3, in a window and in full screen. With `WINDOW SHAPE` in `16:9` it goes in the
middle, and at the sides who each player is, the team in the order it fights (green: the leader; `>`: who is fighting;
dark red: beaten) and what each one has pressed, with the frames it lasted. `INPUT HISTORY`, in `TRAINING`, turns the last part off.
`SIDE PANELS` is what is behind: the port's, nothing, or your own picture: `overlays/kofxi.png`, or the first `.png` in the
`overlays` folder next to the program (1920 x 1080 is a good size; only its sides are seen).

The window can be dragged by its sides or maximized, and opens as it was left. Choosing a `WINDOW SHAPE`
gives it its size again.

### Picture

In `VIDEO & SOUND`:

| | |
|---|---|
| RENDERER | what draws the game. `AUTO` uses the graphics card with Vulkan, or with Direct3D 12 if there is no Vulkan, or with `OPENGL` on the older ones; without any, `SOFTWARE`: the processor. The menu says which one is working |
| V-SYNC | `ON` as it comes. `ON, LESS LAG` and `OFF` show each picture sooner; with `OFF` it may be seen torn. OpenGL has no `ON, LESS LAG`: it is `ON` |
| GRAPHICS | several of these at once: `AUTO`, `LOW` for slow PCs (640 X 480, 4:3 and a light filter) or `HIGH` (1920 X 1440 always). `CUSTOM`: one of them was changed by hand. See "If your PC is slow" in the README |
| RESOLUTION | of the picture the graphics card draws: `AUTO` (as it comes) follows the window's size, up to three times the board's, and goes lower by itself, and remembers it, if the card cannot keep the speed; with less than four processors it begins at the lowest; or a fixed one, from the board's `640 X 480` up to `3840 X 2880`. The characters and the stages are the same drawings: what gets finer is what the game turns, enlarges or shrinks |
| FILTER | `OFF`: no smoothing at all. `PIXEL`: only what the arcade itself smooths, the characters and a part of the panels. `SHARP` (as it comes), `SMOOTH`, `SCANLINES` and `CRT`. The last two look best at three times the size or more |

If a graphics driver brings the game down when it starts, the next time it starts in `SOFTWARE`.

### Replays

`REPLAYS`, in the main menu, has the fights of the arcade version. `SAVE`, there, says which ones are kept, in the folder `replays`: `ONLINE ONLY`, as it comes; `OFFLINE ONLY`; `ALL FIGHTS`; or `OFF`. The last 400, a few KB each.
A set of NETPLAY is one row: accept shows its fights. Accept sees one; SELECT, or Delete, twice, deletes it, or all the set.

While it goes, with the control of any of the two:

| | |
|---|---|
| Left | five seconds back; held, further. A bar shows where it is and each KO |
| Right, held | faster |
| Up | to the next KO, three seconds before it. If it is far it takes some seconds; START stays where it is |
| Down | from the beginning |
| A or B | `TAKE OVER`: from that moment you play, with A as 1P and with B as 2P |
| START | leaves it |

With `TAKE OVER` the other side goes on with the buttons it had, or the computer plays it, if it did. START is the same moment
again, and so is the end of the fight; START held goes back to the replay. The side of the computer cannot be taken.

The pause (F10), one frame (F12), the slow speeds, the hitboxes and the frame meter work as in a fight. When it ends, the list is
there again.

The files can be given to somebody else: put them in the same folder. If one has a character of the PS2 version, who sees it
needs them too. If in some PC it were not the same fight, the game says so: please send that file and `kofxi.log`.

A fight is not kept if it is not a real one: after going back to a training point or to the start positions; nor if it is left before its end.

### Only in the file

What is seldom changed is not in the menu, only in `kofxi.ini`. Change it with the game closed:

| | |
|---|---|
| `graphics_card` | in laptops with two: `INTEGRATED` or `DEDICATED`. With OpenGL, Windows' own settings decide |
| `window_height` | 480, 720, 960, 1080 or 1440. For it to count, `window_width` and `window_lines` at 0 |
| `player_labels`, `team_names` | `OFF` takes them from the side panels |
| `time_to_choose` | in the event mode: `10 SECONDS`, 20 or 30 |
| `reverb` | `OFF`: without the board's, in some shouts and big hits |
| `gamepads` | `XINPUT ONLY`, if DS4Windows or Steam show the same gamepad twice; `ALL` as it comes |
| `console` | `ON`: a window with the port's messages. Without it they go to `kofxi.log` |

### Of the match

In `GAME`: **SELECT TIME** at `NO LIMIT` gives all the time to choose the characters, the leader and the order; **SAME CHARACTERS** lets a team repeat one, and **STAGE** puts every fight in the same one (`BOSS 1` and `BOSS 2`
are the last two).

### Event mode

For tournaments and for two friends. It is in `GAME`, `EVENT MODE`, OFF as it comes; NETPLAY is always in it. With it one START puts both players in, no
coins are needed, and nobody goes on against the computer. `SET` is who wins 3, 5 or 10 fights first (`FT3`, `FT5`, `FT10`), with its score under the clock; `CASUAL` has no end. After each match a screen shows the wins of each side, its
average and its streak, and both choose:

| | |
|---|---|
| REMATCH | another match with the same characters, leader and order |
| ORDER SELECT | the same characters and leader |
| LEADER SELECT | the same characters |
| CHARACTER SELECT | all of it again |
| BUTTONS | only online: to try your buttons and change them. The other player sees it, and the clock waits up to a minute |
| EXIT | the game over, whatever the other player chose |

If they choose different things, the one lower in the list is done. If only one chooses before the time ends
(20 seconds), it is done; if nobody does, the game is over. The wins are counted until then. When a set ends there is only `NEW SET`, that goes to the character select, or `EXIT`.

To play it with somebody else by internet: [Play online](../README.md#play-online).

### Hidden characters

- **HIDDEN CHARACTERS**: Adelheid, Gai, Silber, Jazu and Hayate. `UNLOCKED` (as it comes) has them from the start.
  `BY PLAYING` is what the arcade does: the board opens them once it has been on for 30, 40, 50, 50 and 60 days, and the
  time is added up in `saves/board.bin`.
- **BOSS CHARACTERS**: Shion and Magaki, which the arcade never opens. `UNLOCKED` as it comes. It is for the player only:
  the computer's teams do not take them.

They are past the two ends of the character select, where the arrows are.

### The PS2 version's characters

- **PS2 CHARACTERS**: Mai, Robert, Mr. Big, Geese, Hotaru, Tung and EX Kyo, past the ends too. The arcade does not have
  them and the port does not bring them: they are taken from the image (`.iso`) of your own disc of the PS2 game, the
  Japanese one, SLPS-25660. It is optional. The game asks the first time, and later it is this option: while they are not
  there it says `ADD THEM...`, you choose the image and the game starts again with them. They stay in the folder `guest`
  (90 MB), and the image is not needed any more. `ON` and `OFF` are for the next start (`RESTART GAME`).

As on the PS2, Kyo and EX Kyo are not in one team, unless `SAME CHARACTERS` is ON.

The computer chooses them too. What they say when they win, in
English and Spanish, is Vans's, from [The King of Fighters XI International](https://github.com/vans1belmont/kofxi-international).

## Your files

| File | |
|---|---|
| `kofxi.ini` | the options |
| `saves` | what the board kept in its memory: `ranking_score.bin` and `ranking_wins.bin`, the two rankings; `buttons.bin`, its button setup; and `board.bin`, the memory of the board itself: credits, bookkeeping, how long it has been on, coin settings, area and language. Without them the game starts with SNK's |
| `kofxi-graphics.tmp` | only while the graphics card starts |
| `kofxi.log` | what happened, with the time of day: the version, your PC, the options you have changed, each fight with how fast it went, and each slow moment (`SLOW`): who fought, at what time of the clock, and what took so long. If something goes slow, send it |
| `kofxi-before.log` | the same, of the time before |
| `kofxi-crash.txt` | if the game crashes: send it with your report, and say what was going on |
