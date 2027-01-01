# Rollback netplay in a native port, step by step

How the netplay of KOF XI United is made, written so that the same way can be taken to another game. Each part says first what is true of any
port, and then *Here*, what was done in this one and where it is. What is not done yet is at the end, and is kept up to date.

## 0. Is the game ready for it?

Rollback asks for four things. Without one of them the network's code is wasted work, so they come first and in this order.

| | What is asked | How it is proved |
|---|---|---|
| 1 | **The same buttons give the same fight** | two runs with the same seed and the same buttons: a sum of each frame, the two files compared |
| 2 | **A frame can be kept and gone back to** | go back N frames after *every* frame, play them with wrong buttons, go back again, play them with the right ones, and compare all the memory |
| 3 | **It is fast**: to keep one, to go back 7 and to play 7 without a picture fit in 16.7 ms with room for the next one | measured in the slowest PC there will be |
| 4 | **Going back is neither seen nor heard**: no picture, no sound cut or repeated | the sound of a run with rollback is the sound of one without |

Test 2 is worth more than any match between two PCs: it finds in a minute what two players would see as "it desyncs sometimes".

*Here:* 1 `--same FILE`; 2 and 3 `--rollback N`, `--ends`, `--again N` (`arcade/port/src/same.c`), and `kofxi-dev.exe --rollback-test` for a player's
PC (`trial.c`); 4 `sound_frame(0, 0)`.

## 1. The same fight

What makes two PCs differ, from what is most usual to what is least:

- **The random numbers** seeded with the PC's clock. One seed, sent by the host, and set again in the frame the match starts in.
- **A clock** the game reads (of the PC, of the board). It has to count frames.
- **The player's options and saves**: difficulty, damage, unlocked characters, records. See 4.
- **Variables without a value**: what the stack or the padding of a struct had. `-ftrivial-auto-var-init=zero`; structs that are copied whole, cleared before.
- **Floating point**: the same compiler flags for all (`-msse2 -mfpmath=sse`, no `-ffast-math`), and the rounding mode set by the program after opening the
  graphics card, whose driver may change it.
- **Loading**: how many frames a file takes. In a match it takes always the same, or everybody waits for it.
- **What the game does by itself with what is drawn**: frames skipped, a texture that is not there yet.
- **The sound**, when the game asks "has that voice ended?". The answer comes from the count of frames, not from the PC's card.

## 2. Keeping a frame and going back

Two ways:

- *Save the variables of the fight, one by one.* Small, and each one forgotten is a desync.
- *Save all the memory*, and make it cheap. Nothing is forgotten. **This is the one to take** when the game's memory can be put in a few known blocks.

To make it cheap, one copy of everything as it was in the last frame, and for each frame only what the pages it changed had before. To go back, those
are put again from the last to the first.

What has to go back, and is easy to forget: the memory the game asks for (its heap) and who has each piece; the battery memory or coins of the board; the
port's own variables that the fight changes (the score of a set!); the seed and the clock; the textures that the game rewrites; the voices that are sounding.
What must **not** go back: the window, the controls, the files, the network, the statistics.

*Here:* `arcade/port/src/back.c`.

- 12 MB in all; a frame changes some 40 pages of 4 KB. 0.2 ms to keep one, 0.5 to go back 7, with the list of written pages that Windows gives for memory asked with
  `MEM_WRITE_WATCH` (`GetWriteWatch`); without the list, comparing all, 0.9 and 1.1.
- Textures: what they had is taken in the two places of the program that write them (`ninja.c`). Sounds: shared and counted, never copied (`sound.c`).
- `back_quiet` is "this frame is played again": no picture, no sound, no wait, nothing written to disk.
- **When it cannot be kept**: while files are read or the fight is being built, there is work half done that no copy can take. Then nothing is kept
  and nothing is guessed (see 5).
- The last frame of a fight may be a wrong guess, and the frames after it cannot be kept. The ones before stay good for 12 frames more.

## 3. The network's library

[GekkoNet](https://github.com/HeatXD/GekkoNet) (BSD-2). It does not touch the game nor the network: it says what to do in each frame, and asks for a way to
send and to receive. `port/gekkonet/` is its copy, with its `zpp_bits` (MIT), compiled without asio.

Three events come out of `gekko_update_session`, and the order is the program:

    Load f       go back to the state after frame f
    Advance f    play frame f with these buttons (rolling_back: without picture nor sound)
    Save f       this is the state after frame f: give a checksum

What its documents do not say, or say in passing, and cost time:

1. **`SetDelay` loses inputs when the delay goes up in the middle of a match**: it repeats the last one as many times as the *new* delay, not as many as the
   difference. Fixed in our copy (`src/input.cpp`); upstream still had it on 24 December 2026.
2. **Each poll forgets the events of the one before.** `gekko_session_events` has to be read after *every* `gekko_update_session` and *every*
   `gekko_network_poll`. If not, "the other one has gone" is lost and the game waits for ever.
3. The first `Save` is of frame -1, before any is played.
4. `state_size` can be 4 bytes: the game keeps its own frames, and GekkoNet only has the number and the checksum.
5. `gekko_set_input_prediction_window(session, 0)` in the middle of a match is lockstep: nothing is guessed. The one given at the start must be more than 0.
6. `gekko_frames_ahead` counts the delay: both sides must have the same one.
7. In Windows, link it as a library (`.a`) at the end. Joined with other objects by `ld -r`, the parts of C++ that are repeated in each file are lost.
   And the same `g++` as the linker's (`-win32` or `-posix`), not one of each.

## 4. Both start the same

No save is downloaded, neither from the host nor from a server. A file would have to be hosted, checked, and guarded from who changes it. Instead:

1. **The greeting.** Who joins says hello; who waits answers with the terms, that come back: so the ping is measured (the median of 8 or more). They compare the
   version of the program, and stop there with a clear text if it is another.
2. **The terms**, all from the host: seed, delay, stage, time to choose, language, and whether *both* have the optional content.
3. **Standard options.** Those that change the fight go to their factory values in both, and the player's come back at the end. The battery memory, empty.
4. **The player's files are neither read nor written** while there is a match. Not even records.
5. The game goes straight to the character select, the seed is set there, and that is frame 0.

*Here:* `net_meet` and `net_begins` (`net.c`), `event_opens` (`event.c`), `board_alone` (`board.c`), and `net_on()` in `options_save` and in `block`, the only
two places that write the player's files.

| Kind of packet | From | What |
|---|---|---|
| `H` | who joins | hello, my version (each 33 ms, until agreed: eight answers measure the ping, so this is what the greeting takes) |
| `W` / `R` | host / who joins | the terms with the hour, and the same back: the ping |
| `S` / `A` | host / who joins | these are the last ones / agreed |
| `G` | both | GekkoNet's |
| `B` | who ends | goodbye, and why. Five times, for some may be lost |

Each packet begins with two letters of the program, so that anything else that arrives to the port is thrown away. After the greeting only the address of who
answered is heard.

### Before it: the room and the menu

Two players have to find each other, and that is another problem, with its own code. It knows nothing of the game nor of the rollback, so it goes to another port as it is.

- **A room is a code** of six letters, without those that are taken for one another (0 and O, 1 and I). In one network who joins asks every PC of it, and the rooms answer: the
  code is enough, nobody writes an address, and the rooms there are can be listed. By internet the same code is asked to a server (below).
- One ask to 255.255.255.255 is not enough: Windows sends it by one card only, and it may be a virtual one. One for each network the PC is in.
- When they find each other they are in the room: who the other is, the set, the ping, and what they say to each other. **It starts when both have said READY**, after a count of three that any of the two can stop; who
  waits says when. A new set has a number of its own, and a READY said to the one before is worth nothing: so there is no box to accept or refuse.
- **After the match they come back to the room by the same line** (`room_back`): the match gives back the port and the address, and nobody has to call again. Two things go with it: each match has a key of its own (made
  from the room's and the number of the match: the same one twice would repeat the numbers of its packets), and a note of before that match, still on its way, is thrown away. Without that, a late "it starts" began the next one alone.
- The room does not close its port: the match goes on with the same one. By internet a router lets in only what comes to a port that has already asked, and another port is to start again.
- The menu looks like the game's own: the game goes on drawing what is behind, and the buttons and the texts are drawn over it at the size of the window.

*Here:* `port/src/room.c` (the room), `ps2/port/src/netplay.c` (the pages: NETPLAY, YOUR ROOM, ENTER CODE, the room of the two, WATCHING, YOUR NAME), `port/src/check.c` (BUTTON CHECK), `port/src/chat.c` (what is said, and how it is drawn), and `greet` in `arcade/port/src/main.c`.

### By internet

Two PCs at home cannot call each other: each router lets in only answers. What is done, with one code for both cases:

1. **How am I seen from outside?** From the *same* UDP port that will be played with, a STUN question to two servers (Cloudflare's and Google's, free, no account). The answer is the address and the port
   the router has given. If the two answers have different ports, the router is of the strict ones.
2. **The code server** ([server/kofxi-match](../server/kofxi-match/README.md): how it is put on Cloudflare, what is said to it, what it holds). The host gives its addresses (in its network, from outside, and the new
   ones of IPv6) and gets a code; who joins gives his with the code, and each one gets the other's. HTTPS, in a thread: the menu never waits for it.
3. **Both call at once**, to every address of the other, each 150 ms. The first ones die in the other's router; but each one opens its own router for the answer, and one of the next goes in. The first that is
   answered is the one taken: at home, the one of the network.
4. **It is closed to others.** Each one makes a key for that match (X25519) and sends its open half signed with the code. From there on each packet is closed (XChaCha20 and Poly1305, 24 bytes more), with a
   number that cannot come twice. A packet that opens is of the other player: if it comes from another address, his router has changed it, and it is followed.
5. The same port, with its key, goes to the match.

What is easy to do wrong:

- To close the port between the room and the match, or to ask STUN from another one.
- To believe who answers. The code is only said in the same network: a room that answered with its code to anybody would give it away.
- **To send a struct as it is between two programs.** The two versions here are compiled with other options, and a `double` moved: 116 bytes in one, 120 in the other, and they did not hear each other. `packed`, and the
  size checked.
- To wait for the network in the frame of the menu. Names, HTTPS and STUN: asked, and looked at in the next frames.
- **Who comes and leaves before the match does not close the room**: the host goes on with his code and his port, and another key. The code server is told (`gone`), for it had the place taken. One that does not know
  `gone` still lets the same player come back.
- **To stop the room with the game.** In the menu or the pause the game's frames stop: there the room is called too (`netplay_wakes`), or the other player gets no answer and the code server closes it after a minute.
- Without internet the room still works at home: a code of its own, and the page says ONLY THIS NETWORK, and why: there is no internet, or the code server has an error.
- `localhost` tests say nothing of this. See 8, "Two homes".

**A strict router** (many mobile networks, some companies and homes) uses for the other player another port than the one STUN has seen: nobody knows where to call. If one of the two is ordinary it is not enough: it
only lets in who it has called. What is done is to **ask the router to open the port**, as players did by hand, by NAT-PMP and by UPnP at once (`router.c`):

- One of the two that opens it is enough, whichever it is, even if both are strict. The open port goes to the code server as one more of `pub`, before those of STUN.
- If it is the one who joins: the host's notes come in by a port that he did not know. They are signed with the code, and he calls back there.
- It is asked for when the room opens, or the page to write a code, and shut when it is left, after the match and when the program ends. It is asked for two hours, so that a PC that goes off leaves nothing.
- Where the router does not answer the code takes one second more. Where it does, less than a tenth.
- What the router says is not believed: only one of this network, by number, with limits. If its own address outside is not of internet there is another router after it (the company's), and the port is of no use.
- `netplay_open_port = OFF`, in kofxi.ini, does not ask.

**One strict, one ordinary, and no port open** (28 Dec 2026): it is done with many ports, by itself (`hard` in `room.c`). Each one tells the code server how his router is, so with one of each it begins a second after the two know of each other (31 Dec 2026; it was five): an open port is heard before that. If one of the routers is not known, five seconds.

- The strict side opens 200 ports more, and from each one calls the other side: its router gives 200 ports outside, that nobody knows, and each one lets that side in.
- The ordinary side calls the strict one's address at ports at random, 16 a frame, up to 3000 (and as many again at 14 s). With 200 of 64,512 open, one of 3000 is right 999 times of 1000.
- The port that hears a note signed with the code is the room's from then on, and goes to the match as any other. The rest are closed.
- Who does which is known: STUN has said if this router is strict. Only the address that the code server gave is called, and only until they meet.
- The two meet some 1.6 s after the code is found (8 times, either of them the strict one; it was 5 to 8 s). Two ordinary routers, or an open port, never get to it.

If both are strict it cannot be done: there would be 4000 million pairs. After 12 s it says THE TWO NETWORKS DO NOT LET YOU CONNECT (25 if it is not known how both are). Left are IPv6 (written, not tried yet) and a relay.

**The open rooms** (31 December 2026; `meet_rooms` in `meet.c`, `hall_opens` in `hall.c`, the page OPENS of `netplay.c`): OPEN ROOMS, in NETPLAY, is the list of those that anyone may go into.

- A room is only for who has its code until its host puts WHO CAN JOIN in ANYONE. It is asked for each room, and is not kept: who joins may see the IP of the host's PC.
- Who waits goes first, then those of the same country, then the last ones that came. In one where there are two already, WATCH. Rooms of another version of the game are only counted.
- Nothing is asked until the page is opened or REFRESH is pressed. In NETPLAY's first page there is no number of rooms, for that reason.
- If somebody comes and the two cannot connect, the host tells the server (26 s, or 13 if both routers are strict) and the room is free for another one. **It was not so until now**: the question that says it was cut at 120 letters, so
  after a guest by internet had left, the room said that it was full to anybody else until it was closed.
- `KOFXI_OPEN_ROOM=1` with `--net-room host`: in the list, for tests.

**A room with turns** (31 December 2026; `turns.c`, the page TURN of `netplay.c`, and `comes` to `lineSays` in the server): up to ten, and who creates it is one more: he may play, wait or only watch.

- The server keeps the line, for it knows at once who comes and goes, and says it to all each time that it changes (`HALL_LINE`). All of them are in by the hall's WebSocket.
- The two whose turn it is get a number, a code of their own and each other's addresses by that same line (`meet_hand`: the code server is not asked for anything), and `room_pair` joins them as any two: strict routers, key, ping, READY.
- When the set ends, who loses goes to the end of the line, and the winner keeps his side. TURNS can also be HOST STAYS. If the set was left in the middle, who was behind goes; with the same, the last one that came.
  CASUAL, with somebody waiting, is one fight. Nobody waiting: the same two go on, by the same line.
- The match ends by itself four seconds after the set, or after a CASUAL fight, if somebody waits: 1P's program presses a button that no gamepad has (`EVENT_TURN`), so it is an input as any other, in the same frame for the two.
- PASS gives the turn to the next one, or leaves it if nobody waits. WATCH is out of the line. Who does not say READY in 30 s, with his rival ready and others waiting, gives his turn. Nothing of it can be done in the middle of a match.
- The fight goes from 1P's program to the others through the server, as it went from the host's. SEE IT asks for it again from its beginning.
- If the two cannot connect, the last one that came goes to watch, and it is said in the chat. If they had connected and lost each other, they are tried again.
- Who loses his line keeps his place for 20 s. If the host leaves, the room is of who has been in it for longer, with the same code and still in the list if it was; it is over when nobody is left.
- Without internet, or with a server of before, the room is for two and who watches, as it was.
- `KOFXI_NET_RANDOM=5` presses buttons at random in the matches of the menu too, for tests.

**What the log says** (`kofxi.log`; the one of the time before is `kofxi-before.log`). A line for each thing that happens to the room, with how it goes and no address:

    room, host: who called has not come in: THE TWO NETWORKS DO NOT LET YOU CONNECT, or he has left. code server: found (200); router: STRICT; IPv6: no;
    its port: it does not know how; the other one: router STRICT, 1 near, 2 by IPv4, 0 by IPv6

- Either log is enough for both routers: each one tells the code server how his is, and the server tells the other.
- The guest gives up after 25 s, or 12 if both routers are strict. The host goes on waiting with his code, and writes that line after 26, or 13.
- Who watches: `watching: no such room (404)`. The host's own line for them: `spectators, the host's line: open`.

*Here:* `port/src/line.c` (the port, the addresses and the keys, over `port/monocypher`), `meet.c` (STUN and the code server), `router.c`, `room.c` (the room, that joins it all), `link_take` in `arcade/port/src/link.c`. For another
game: those four files and Monocypher as they are, and in `room.c` its `VERSION`, that begins with the game's name.

## 5. Two ways of playing in one match

| | In a fight | Out of it: select, loading, winner, rematch |
|---|---|---|
| The other's buttons | guessed; go back if it was not so | waited for |
| Delay | short, from the ping | long enough for the buttons to be there in time |
| A frame can be kept | yes | no |

This is what lets a game with loading screens and work in pieces have rollback without rewriting it. In each new frame:

    can  = this frame could be kept
    steady = can ? steady + 1 : 0
    delay  = steady > 10 ? the fight's : the calm one
    window = can ? min(7, frames there are to go back to) : 0

- The fight's delay: ping up to 45 ms, 0; up to 100, 1; up to 160, 2; more, 3.
- The calm one: `(ping / 2 + how much the ping varies / 2 + 8) / 16.7 + 2`, 12 at most. **With the short one, a ping of 90 ms made the select go at 50 frames
  per second; with this, 60**, and nobody feels 5 frames in a menu.
- As nothing is guessed out of the fights, what is chosen there (rematch, exit) is sure at once, in both and in the same frame.
- BUTTONS, in that page, is BUTTON CHECK for who chooses it. `side[].checks` is of the board, the same in both: the other player sees CHECKING, and the clock waits (60 s in all, `WAITS_FOR`). His page is
  only of his PC (`arcade/port/src/buttons.c`): while it is open the board gets nothing from him, and a START when he has finished. So no sound of the board's may be played from it.

## 6. The frame

The order matters for the delay that is felt:

    1  play the frame, show it, wait for its time
    2  keep it (Save)
    3  read the controls               <- as late as it can be
    4  gekko_add_local_input, gekko_update_session
    5  what it says: Load, then Advance + Save for each one played again, then Advance: the new one
    6  if it says nothing, the other one is late: poll, rest 1 ms, and back to 3, with the window alive

In a port the game often has its own loop and cannot be called "a frame at a time". It is not needed: `net_frame()` is called where the game waits for the next
frame. It returns when there is a frame to play, with the buttons ready and `back_quiet` saying how. Going back changes the memory under the game, that goes on
from the same place of its loop.

**The pace.** Two PCs never go exactly at the same speed. The one that is ahead goes up to 3 % slower, from 0.15 frames on (`net_pace`, times the length of a frame).
Never skip a frame nor stop one: it is seen. Measured: both stay within 0.6 frames.

## 7. When something goes wrong

- **Desync.** GekkoNet compares the checksums of frames that cannot change any more. The sum has the fight, the seed and the clock, and **no addresses**: they are others in each
  PC. When they differ the match ends and both are told, with the frame. To go on would be two different fights.
- **The other one leaves**: `B`, at once. **It falls**: after 12 seconds without a packet.
- **The window is closed**: the program says goodbye on its way out (`atexit`), or the other one waits those 12 seconds.
- While a match is on, what works in the background (making pictures, looking for updates) stops, and the keys that save, load or open a menu do nothing.
- Before the match the game's window has to stay alive: here the intro goes on while the other player comes, and then both boards start again.
- A length or a number that comes from the network is checked before it is used.

### Replays

A match online is a function of the same few things as one offline: how the fight begins, and the buttons of each frame. So each PC writes its own, a few KB,
and it can be seen without network and by the other version of the program.

- **What is guessed is written too**, by frame, and written again when it is played again. So are the frame's sum and who has been beaten.
- The file is made in the first frame with nothing guessed before it: out of the fight, where nothing is.
- The end of a fight may be a guess. If the frame is played again and the fight goes on, there is no end.
- At the end of the file, who played, the set, the number of the match and the score, with its own mark: older versions do not look at it.

*Here:* `replay_online` (`replay.c`). Checked: the six replays of an FT3 of two PCs have the same buttons in both, and each is the same fight in the other PC, with other options.

### Who watches

A replay that grows. Who watches does not play with the others: he has the fight's beginning and the buttons that cannot change any more, and his PC plays them, as it plays a replay.

- **It cannot touch the match.** The host sends what he has already written for his own replay, each second, from a thread. If the line is slow or falls, the match does not know.
- Only buttons 24 frames old are sent: more than can be gone back. Two or three seconds late in all.
- Who comes in the middle gets the beginning and all the buttons, and his PC plays them without a picture until it is near: a fight of 100 seconds is 24 KB to send and about a second to play.
- At the end come the sums of each second and the result: his PC says whether it saw the same fight.
- It goes **through the code server** (a WebSocket: `/v1/hall`), with the same code. It needs no port nor router, and the host sends it once for all. It is little: some 240 bytes a second. The server passes it on and keeps nothing.
- **By that same line the server tells the host that somebody has come to play** (`0 G`; `meet_told` in `port/src/meet.c`). He asks the server then, and otherwise only each 5 minutes: it was once each 1 to 3 seconds, and each question is one of the free plan's 100,000 of the day. What is told is only "ask now"; who has come is read from `/v1/poll`, as always. Without that line, or with an older server, the game asks as before. Nothing of the match goes by it.
- The host is in the middle of the chat: what one says goes to him, and he passes it on. He can take one out, and that one cannot come back to that room; the server takes one line each second and a half from each one.
- **In a fight the players' lines go only from one to the other**, by the match's own port (packets `T` and `U`), beside the game's buttons and never in them: the game does not know, and nothing of it goes back with a frame.
  What a spectator writes then waits for the end of the fight.
- What the server says of who is there cannot wait in the same queue as what nobody reads in a fight: with that, who came in the middle saw nothing until the next one.

*Here:* `port/src/hall.c` (the line), `replay_live` and `live_out` (`replay.c`), `talk.c` (the chat of the match), and `server/kofxi-match`.

### Sets

The set's score is of the game's state, and goes back with it: a win that was a guess is not counted twice. In `event_state`, with the rest of the event mode.

*Here:* `options.set` (CASUAL, FT3, FT5, FT10), of the event mode, with network or without; online, the one of who waits.
Between its matches the players choose REMATCH, ORDER, LEADER or CHARACTER SELECT, or EXIT. When it ends, only NEW SET, that goes to the character select with the score from 0, or EXIT.

## 8. How it is tested, with one PC

Two copies of the game, without a window, each with random buttons of its own, a bad network made by the program, and the sums of every frame compared at the end.
Everything that can be found this way is found before asking a person to play.

    kofxi --data data --no-window --net-host --net-port 7845 --net-random 7 --net-frames 24000 --net-bad 30 15 5 --net-sums a.txt
    kofxi --data data --no-window --net-join 127.0.0.1:7845 --net-port 8845 (the same) --net-sums b.txt

| Option | What for |
|---|---|
| `--net-bad LATE UNEVEN LOST` | each packet LATE ms later, up to UNEVEN more, and LOST of each hundred lost. In both copies: the ping is twice that |
| `--net-random N` | random buttons, others on each side; and the clock of the fights fast, so that they end |
| `--net-fast N` | N times faster (the network is then N times worse) |
| `--net-delay N`, `--net-window N` | fixed |
| `--net-set N`, `--net-name NAME` | the set (0 to 3) and the player's name |
| `--net-room host`, `--net-room CODE` | the room instead of an address: by the network or by internet, as in the menu |
| `--net-watch CODE` | to see the first fight of that room, and say whether it was the same |
| `--net-say TEXT` | says it each 600 frames |
| `--net-fault FRAME` | changes the seed on one side: **the desync has to be found**. A test that never fails proves nothing |

**Two homes**, in one Linux PC: `tools/nettest/up.sh cone cone` makes two routers and two PCs behind them, with the same addresses at home, as is usual; the real code server runs beside them with `wrangler dev`, and a
STUN server of thirty lines. It says how at its beginning.

What has to pass, and what came out on 27 December 2026:

| Test | Result |
|---|---|
| Perfect network, 1,500 frames | 0 different |
| 45 ms, 3 % lost, 24,000 frames | 0 different; 3,009 times back, 4.4 frames each |
| 90 ms, 5 % lost, 7,000 frames | 0 different; the fight always at 60, without waits |
| 150 ms, 10 % lost, 9,000 frames | 0 different; 7 frames back at most |
| 72,000 frames, 9 fights with their rematches | 0 different |
| Another ini, another language and broken saves on one side; PS2 characters | 0 different in 30,000 frames; the saves of both as they were |
| Desync on purpose in frame 2,500 | found, both told: frame 2,500 |
| Two homes, by code, 3,000 frames | in; 0 different |
| The same home by code, with internet and without it | in; 0 different |
| One router strict, the host's or the guest's, and none opens ports | in, with many ports, in 1.6 s; 1,480 frames, 0 different |
| Both strict, and none opens ports | not in, and it says so |
| The same, and the router of any of the two opens them (miniupnpd, by NAT-PMP and by UPnP) | in; 0 different; the port is shut at the end |
| A router that answers rubbish | the code comes all the same; ASan finds nothing |
| A code that is not there; no internet | it says so, in 3 and in 6 seconds |
| Two who watch, one from the beginning and one from the middle (29 December) | the same fight in both, 6,103 frames; the sums of the players, the same as each other |
| Three matches in the same room; the rival leaves and another one comes with the same code | each match with its own key, the same in both |
| One copy killed | the other says so after 12 s |
| Nobody touches anything until EXIT | both end in the same frame |
| Without network, against the version before | the same, byte for byte, 20,000 frames |

All of it on Linux and in one PC. Then, by the owner, two copies of Windows in one network: well. And by internet, by code, two real homes on 27 December 2026: met by IPv4, ordinary router, ping 120 to 134 ms with 1 ms of unevenness, delay 2; two fights at 59.9 frames per second, 1 frame late in 13,349, 2 frames back each time and 3 at most, no desync. Both logs seen: the two replays have the same frames and changes of buttons in the two PCs. Before it, with the other one as host and in PRACTICE while he waited, three fights of an FT3: 21,000 frames, 4 late, 4 frames back at most.

## 9. The order for another game

1. The same buttons, the same fight (1). Do not go on until it is so.
2. Keep and go back (2), with its test after every frame and with faults made on purpose that it must find.
3. Measure on the slowest PC, on Windows.
4. Quiet frames: neither picture nor sound.
5. GekkoNet between two copies in one PC, with a perfect network; then a bad one.
6. The greeting, the standard options, the player's files untouched.
7. The two delays, the pace, the goodbyes.
8. Two PCs at home. Then by internet, with a code: "By internet", in 4, and the server's own README.
9. The menu, the sets, the replays, the spectators.

What can be taken as it is: `port/gekkonet/`, `link.c`, and most of `net.c`. What each game has to write: `back.c`'s list of what goes back, when a frame can be kept, the options that
change the fight, how to go straight to the character select, and the checksum.

## 10. Not done yet

- By hand, in one network, there is also `kofxi-dev.exe --net-host` and `kofxi-dev.exe --net-join ADDRESS:7845` (test builds only).
- IPv6 tried; a relay, for two that cannot; the players' addresses hidden (a relay).
- Reconnection. The players' names in the fight, for the players.

## The button check

A player who finds in the fight that his buttons are not the ones he thought has lost a fight, and nobody can stop an online match to look at a menu. So the room has a page to try them, `ps2/port/src/check.c`,
and says under its buttons what controller he has and its type. It shows what the fight gets, by the same tables that the match reads (`port/src/shots.c`), and not a list of settings. What was learnt:

- **All of it is to be tried, the lever too, so nothing there can choose or accept.** Only START, held, leaves the trying (a touch lights it, as the rest), for the options below, that are a menu like the others: `TEST` is to try again, and going back is out of the page, as in any other. START accepts nothing there, nor in any menu of the port: in the game's own it does nothing. With the lever
  choosing below while it was tried, as it was at first, the menu moved with each try.
- It is a page over the room, not another place: the room goes on behind it, and the other one sees CHECKING BUTTONS (a bit of `is`, in PING and PONG). As who is there is not READY, a match cannot begin under it.
- Coming back, the cursor is at READY.
- Nothing of it goes in the match: each PC sends what is pressed, already turned into the board's buttons. Another gamepad than 1P's says so; and if 1P's is not plugged in, the one there is plays (`shot_device`), here and in the match.

## Waiting for a rival

YOUR ROOM has COPY CODE, BUTTONS (above), PRACTICE and EXIT. PRACTICE leaves the room open: the main menu starts the training without HOW TO PLAY, `netplay_behind` goes on in each frame of the game, with a
notice (the code; who has come, and when he is READY; what he says) that gets small after some seconds, and START held for a second goes to the room. The guest may train too: the other one sees IN TRAINING. Going to ATOMISWAVE by hand closes the room (`netplay_forget`). The pages are drawn only when they change: the
drawing of a whole page in each frame is what made them slow.

## The names

Up to 24 letters (ROOM_NAME), of those of a keyboard, as they are typed: "TAG | Player 1". The room's notes, the terms of the match (`TERMS.name`), the page between fights and the replays have
room for all of it; what is too wide for its place is written smaller. A change of that size changes PROTO, for the two PCs have to have the same. The window gives letters (WM_CHAR), not keys,
only while the name is being written.
