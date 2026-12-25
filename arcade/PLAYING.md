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
`DEVICE` is the gamepad of each player, `QUICK REMAP` asks for the buttons in order, START and COIN too, on a drawing of the panel (`BUTTON LAYOUT`, for each player: `TYPE A`, A C E over B D, the official one; `TYPE B`, A B E over C D. It is only how it is drawn),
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

- **F1**: the options. The game waits. **Esc** and the gamepad's **GUIDE** (the Xbox button) open them too; in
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

F1 opens it; Esc too, and GUIDE on a gamepad (`CONTROLS`, `MENU BUTTON` changes the last). The game waits behind it. On the left what can be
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
| F6, F9 | with the dummy on: record what it does (F6 again ends), and play it (F9 again stops) |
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
| Training point | it is always there: F5 keeps that moment of the fight and F8 goes back to it, as many times as you want, also from the next fights. With a gamepad, one button (L3, `CONTROLS`, `CHANGE BUTTONS` changes it), if any option of `TRAINING` or `DUMMY` is on: held half a second keeps it, a touch goes back. The same buttons give the same result, chance and all. What was sounding is not heard again; the music goes on. It is lost when the game closes or restarts, and does not work in the event mode |
| INPUT HISTORY | what each one presses, and for how many frames: `AT THE SIDES`, with the 16:9 shape, or `ALWAYS` |
| GAME SPEED | 75%, 50% or 25%, without sound. It is not kept for the next time |
| DAMAGE AND STUN | under HIT COMBO, the life and the stun that the combo takes. It comes and goes with it, and is always there; only when the game writes `COUNTER!` it goes under that. It comes on (`COMBOS`). `EVERY HIT` shows single ones too. A life bar and the stun gauge are 112 each. It is what the game really takes: the same combo changes a little by chance, and it takes less on a fighter with little life |

### Dummy

| | |
|---|---|
| DUMMY | the computer does not fight: it stands, crouches or jumps, also forward or back. With two players it is 2P (1P with SWAP CONTROLS), while nobody touches its controls. With it `OFF`, what says `-----` does nothing |
| GUARD | `OFF`; `GUARD`, only as it stands: crouching attacks hit it if it stands, jumping ones if it crouches; `ALL GUARD`, high or low, everything that can be guarded; `RANDOM`, as `GUARD`, half of the attacks; `AFTER FIRST HIT`, everything once it has been hit: if it guards, the combo was not one, and it says how many frames there were to guard; `ALL RANDOM`, as `ALL GUARD`, half of the attacks. It cannot guard throws, nor in the air |
| THROW ESCAPE | `ALWAYS`, or `RANDOM`, half of them: it escapes the throws that the game lets escape, in the first frame it can |
| UKEMI | the roll of A + B as it falls: `BACK`, `FORWARD`, or `RANDOM` (either, or none). Only when the game allows it: after some moves nobody can |
| COUNTER HIT | the first hit of each combo enters as a counter, with the game's own `COUNTER!`, its damage and its reaction |
| SLOT | which of the four recordings F6 records and F9 plays. While it records your controls move the dummy, from the first thing you press and up to 20 seconds. With a gamepad, one button (R3, `CONTROLS`, `CHANGE BUTTONS` changes it): held half a second it records, a touch ends or plays. They stay in `saves/recordings.bin` |
| PLAYBACK | `ONCE`; `REPEATS` until F9; `RANDOM`, one after another, any of the four each time. Going back to the training point, what was playing begins again |
| REVERSAL | the dummy plays the recording once in the first frame it can act: `WAKING UP`, `AFTER GUARD`, `AFTER A HIT`, or `ALWAYS`. Which one, as SLOT and PLAYBACK say. Record only the move: its button has to come in the first second; if not, or if it jumps first, the recording plays from its beginning. It says in which frame the move came out, from the first one it could |
| SWAP CONTROLS | the controls of 1P move 2P, and the other way round. It is not kept for the next time. Not against the computer: there is nobody to move |
| THE OTHER PLAYER JOINS | puts a credit and presses START for the side that nobody plays |

### Practice, in `TRAINING` too

| | |
|---|---|
| LIFE | `RECOVERS`, for both teams or only for one: hits take it as in any fight, but nobody is beaten, and shortly after the combo it is full again. A combo that takes more than there is leaves the bar empty and goes on; the numbers say how much it took |
| LIFE OF 1P, LIFE OF 2P | how much life each one of the team has: it changes at once, and is so when each fight begins. With LIFE `NORMAL` they are beaten with it, to end a fight sooner; with `RECOVERS`, it is what comes back, to see if a combo would finish. `ONE HIT`: the first one beats it. Not in the event mode |
| GAUGES | the supers', the round stocks of the shifts, and the one that crushes the guard. `RECOVERS`: spent as in any fight, and full again shortly after the combo, so what can be done here can be done in a fight. `ALWAYS FULL`: never spent. For both teams or only for one |
| STUN | OFF: nobody is ever stunned, to practise long combos; or only one of the teams. ON, as in the arcade |
| TIME STOP | the fight's clock stands still |
| CHARACTER SELECT | leaves the fight, to choose the characters again. With the dummy on you choose your team, and then with the same controls the dummy's, that is now 2P. If not, those who play choose, and the computer takes another team |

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
| RESOLUTION | of the picture the graphics card draws: `AUTO` (as it comes) follows the window's size, up to three times the board's, and goes lower by itself if the PC cannot keep the speed; or a fixed one, from the board's `640 X 480` up to `3840 X 2880`. The characters and the stages are the same drawings: what gets finer is what the game turns, enlarges or shrinks |
| FILTER | `OFF`: no smoothing at all. `PIXEL`: only what the arcade itself smooths, the characters and a part of the panels. `SHARP` (as it comes), `SMOOTH`, `SCANLINES` and `CRT`. The last two look best at three times the size or more |

If a graphics driver brings the game down when it starts, the next time it starts in `SOFTWARE`.

### Replays

With `REPLAYS`, `SAVE REPLAYS` on (it comes off), each fight is kept when it ends, in the folder `replays`: some 20 KB each,
and the last 100. The list says when it was, who won and how long it took; under it, the teams, in the order they fought.
Enter twice sees it: the game there is now is left. Delete twice deletes it.

While it goes, with the control of any of the two:

| | |
|---|---|
| Left | five seconds back; held, further |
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

A fight is not kept if it is not a real one: with the `DUMMY`, with an option for life, gauges, stun or time, or after going
back to a training point or to the start positions; nor if it is left before its end.

### Only in the file

What is seldom changed is not in the menu, only in `kofxi.ini`. Change it with the game closed:

| | |
|---|---|
| `graphics_card` | in laptops with two: `INTEGRATED` or `DEDICATED`. With OpenGL, Windows' own settings decide |
| `window_height` | 480, 720, 960, 1080 or 1440. For it to count, `window_width` and `window_lines` at 0 |
| `player_labels`, `team_names` | `OFF` takes them from the side panels |
| `power`, `skill`, `guard_gauge` | each gauge on its own. The menu then says `EACH ITS OWN` |
| `recording_begins` | what the dummy learns begins with the `FIRST MOVE`, or `IN 1 SECOND` (2, 3) after F6: then what is not pressed is recorded too |
| `time_to_choose` | in the event mode: `10 SECONDS`, 20 or 30 |
| `reverb` | `OFF`: without the board's, in some shouts and big hits |
| `gamepads` | `XINPUT ONLY`, if DS4Windows or Steam show the same gamepad twice; `ALL` as it comes |
| `esc_key` | `OFF`: Esc does not open the menu |
| `console` | `ON`: a window with the port's messages. Without it they go to `kofxi.log` |

### Of the match

In `GAME`: **SELECT TIME** at `NO LIMIT` gives all the time to choose the characters, the leader and the order; **SAME CHARACTERS** lets a team repeat one, and **STAGE** puts every fight in the same one (`BOSS 1` and `BOSS 2`
are the last two).

### Event mode

For tournaments and for two friends. It is in `GAME`, `EVENT MODE`, OFF as it comes. With it one START puts both players in, no
coins are needed, and nobody goes on against the computer. After each match a screen shows the wins of each side, its
average and its streak, and both choose:

| | |
|---|---|
| REMATCH | another match with the same characters, leader and order |
| ORDER SELECT | the same characters and leader |
| LEADER SELECT | the same characters |
| CHARACTER SELECT | all of it again |
| EXIT | the game over, whatever the other player chose |

If they choose different things, the one lower in the list is done. If only one chooses before the time ends
(20 seconds), it is done; if nobody does, the game is over. The wins are counted until then.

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
