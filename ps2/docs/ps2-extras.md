# The PS2's added characters and stages

An inventory of what the PS2 version adds to the arcade's game, kept with one use in mind: bringing it to the Atomiswave
version ([kofxi-atomiswave](../../arcade)) some day. It was read in the
executable, in files of the disc (Ash's and Mai's, one flat stage, one 3D stage), and in the cartridge's own files for Ash and
that flat stage, compared byte by byte.

## Characters

Both versions number the characters the same way (names at `0x3D8A70`, 20 bytes each, in the number's order):

| Number | Who | In the arcade |
| --- | --- | --- |
| 0 to 32 | Ash ... Shingo | yes |
| 33 to 39 | Gai, Hayate, Adelheid, Silber, Jazu, Shion, Magaki | yes |
| 40 | "CHICK" | the arcade's table of teams has 40 entries (0 to 39): to be checked |
| 41 | Mai | **added** |
| 42 | Robert | **added** |
| 43 | Mr. Big | **added** |
| 44 | Geese | **added** |
| 45 | Hotaru | **added** |
| 46 | Tung | **added** |
| 47 | EX Kyo | **added** |

**Their own code is four functions**, all in `src/game/newchars.c`, decompiled and matching: two for Geese, two for EX Kyo.
They only call functions the arcade also has. `D_00360C50` gives each character its 32 script commands; for the other five
added characters every one is the empty function. So what they do is in their data, run by the engine both versions share.

Rules of the game that name one of them:

- EX Kyo (47) and Kyo (30) cannot be in one team (`select.c`; the PC port lets them), and in the pairs' table he counts as Kyo.
- Hotaru (45) against a team with Gato (13) has a line of her own (`victory_quote_pick`).
- An exercise of practice is about Geese (44) (`damage_base`).

Files of each one, `XX` its number in hexadecimal (`29` to `2F`):

| File | What the code uses it for |
| --- | --- |
| `PL2\00XX.UNI` | the character's block, the arcade's `%04x.UNI` |
| `PLA2\00XX.UNI` | the same block for the arcade's rules: `character_file_name` takes `PLA` when `g_game_settings` is not 0, `PL` when it is |
| `PAL2\00XX.PAL` | colours, the arcade's `%04x.PAL` |
| `WIN\LBUSTXX.LZ`, `MBUSTXX.LZ`, `SBUSTXX.LZ` | portraits, the arcade's `win_c_l_%02X.lz`, `win_c_m_` and `win_c_s_` |
| `ZDX\KOFXIBGM.AFS` | the voices, pieces 137 to 157 ([sounds](#sounds)) |

Tables by character that end at 39 in the arcade and would have to grow: the kind of team (`g_8C12B4F8`, 40 entries), and
every other one of the sort. `g_8C12EC94`, the script commands, already has 64.

### The block

The PS2's is the arcade's `.UNI`: a count, that many words (section's kind in the top byte, offset in the rest), and the
sections `character_sections_find` knows. The cartridge's Ash has 22, the PS2's Ash and Mai 18: 13 to 16 are the sounds, left out. `tools/unifile.py` reads and converts it.

- **Frames (11)** are what the PS2 changed. The header is the arcade's (0, kind, columns, rows), but after it, whatever the
  kind says, come vertical runs: first tile, count, column, row, 16 bits each, until a count of 0. Checked in the 1,472 frames of
  Ash and Mai: nothing out of place, every tile used but number 0. Ash's 893 are the cartridge's, tile number by tile number.
- **Tiles (22)**: 8x8, 4 bits, 32 bytes, low half first. The PS2 keeps the rows in order, the cartridge the video chip's
  twiddled order. Reordered, Ash's 40,421 tiles are the same bytes.
- **Scripts (10)**: `PLA`'s Ash is the cartridge's, except that about 120 of the 1,024 places, empty there, have new scripts
  added after the old ones. `PL` is another set (Arrange).
- **Sounds (13 to 16)**, cartridge only: two banks, `SOSB`, 32 and 10 sounds in Ash's (`SOSP` programs), and two tables of 6
  bytes for each sound. The PS2's are in [another file](#sounds).
- **The rest**: 0, 4, 6, 8, 9, 12, 19 and 20 are the same but for padding, 1 and 7 too. 2, 3, 5, 17 and 18 have small changes,
  not studied.
- **Colours**: `.PAL`, 16 colours each, 1555 with red on top; Ash's file is the cartridge's, byte by byte.
- **Portraits**: `.LZ` is the arcade's compression (`unpack_lz` opens them to the exact size). Inside, a 64-byte header
  ("maz") and pieces of 128x128 in 16 bits, blue on top: to be repacked as the arcade's textures.

### Sounds

`ZDX\KOFXIBGM.AFS` has 259 pieces with names: the music, and three banks (`.acx`) for each character, `NAME`, `NAME_S` and
`NAME_V`; the added ones are `NBC_mai`, `NBC_rober`, `NBC_big`, `NBC_geese`, `NBC_tan` (Tung), `NBC_hotar` and `NBC_kyo`. A bank is
a count and pairs of offset and size, big-endian from byte 4 on, of ADX sounds; voices at 24,000 Hz, effects at 12,000. `NAME` has
the sounds of the other two.

Compared by waveform and length, Ash's:

| Cartridge | PS2 (`00_ash`, 53 sounds) |
| --- | --- |
| section 13, 32 sounds, about 22,050 Hz | 0 to 31, the same order |
| section 15, 10 sounds of which 8 are different, about 18,000 Hz | 45 to 52, by length |
| `ADX005B.ADX` to `ADX0067.ADX`, files of their own, by the table | 32 to 44 |

A sound of the cartridge is a 64-byte `SOSP`: from byte 4, the registers of the board's sound chip (format, where it starts in
the bank, loop, length in samples; note 60 is 44,100 Hz), and 4-bit ADPCM.

What says which sound is played is, on the cartridge, sections 14 (voices, 64 rows) and 16 (effects, 16): sound, kind (0 an ADX
file, 3 of section 13, 4 of section 15), priority, and two bytes more. On the PS2 it is in the program: `D_00392240`, two pointers
for each character, rows of 8 bytes that begin with the same six. Its kinds are 3 and 4, both into one bank, and 6, into `NAME_S`.
The bank is `NAME_V` for the characters with rows of kind 6 (Mai, Geese, EX Kyo) and `NAME` for the others: so every effect
falls on a sound of 12,000 Hz and every voice on one of 24,000.

`tools/arcadechar.py` makes from all this the arcade's block of an added character, 22 sections, and the ADX files it names.
Made for Ash from the disc, 51 of his 64 rows of voices are the cartridge's. The other 13 are the shouts: 12 differ in one bit, and
the disc has the last one in the bank. Mai's was tried with the game's own code
in a copy of `kofxi-atomiswave`'s PC port, without the rest of the cartridge: her 948 motions play to the end, ask for no frame
and no command that is not there, are drawn right, and her 45 sounds load. In fights in the port the seven play: actions 200 to 250 of each one done one by one, and 28 long fights against others
and themselves, without a crash or a motion that is not there. **Not on the board**; Mai's longest voice takes 31.5 KB of the chip's
memory and Ash's 23 KB: whether it fits is to be seen.

### What the PS2 added to everybody else

The PS2 has 691 states for a fighter where the cartridge has 643, and every character of the disc got the motions for them: in Ash's
block, 901 to 947, being hit, falling and thrown. They are what the added characters do to the others. Against a character of
the cartridge they are read from beyond the end of its tables: in the first fight with Mai in the port her leader super
left the other one in flames. Section 5 (the motion of each state) and 10 grow at the end; 17 and 18 have tables by state inside.
So the four sections go together, taken from `PLA`.

The motions are half of it. What a fighter does in each state from 304 on is a script in `dmg_cmn.dmb`, common to all: 339 of them
in the cartridge, up to state 642, and 387 on the PS2, in the eighth entry of `PACK\\FIGHTA.BCC`. The first 339 are the same.
Without the rest the game reads past the end: the other one stays as he was, or the program crashes. `BCC` is another compression
(`unpack_part`): a byte with its two top bits on is a copy, its low six bits long, from as far back as the next byte says.

Three more things about the added characters:

- **Colours**: those of the fight are in `FIGHTA.BCC`, entries 16 to 55 for the 40 and 56 to 62 for the added ones, without the top
  bit. Theirs in `DATA/PAL2` are older, with the rows in another order, and the game does not read them.
- **Rows**: the first byte of a frame is its row of colours: 0 the body, 8 on the fire and other effects. The arcade then looks in
  section 3 (table 6, 16 bytes) for one of six places in the video chip; the PS2 does not use the place, and the added characters
  have only half of that table. `make_guest.py` writes it.
- **Sounds**: they ask for the common sounds with the numbers of the game they come from, NeoGeo Battle Coliseum. The PS2 changes
  them before playing (`0x14E3F0`, tables `0x3997E0` and, for EX Kyo, `0x3997D0`): a backdash is 0x137 to them and 0x11D here.

`tools/make_guest.py` does all this to the 40, and makes the seven added ones. The common effects (`0030`, `0031`), sounds and
colours are the same in both versions.

### In the engine

The engine keeps the character chosen (`b4` of a team's member: portraits, palette file) apart from the one that fights (`b1`: the
block). Most tables by character already have 64 places. Those that end at 40: the kind of team (`g_8C12B4F8`), the select's grid
and portraits, the winners' portraits, and the computer's tables against each opponent (`cpu.c`, 72 bytes each, and one of 40 by 40).

## Stages

| Number | Stage | In the arcade |
| --- | --- | --- |
| 0 to 8 | Ruins, Temple, Alley, Ice Festival, Beach, White Town, Aqueduct, The Final Hall, The Different Space | yes |
| 9 to 16 | "3D STAGE 1" to "3D STAGE 8" | **added** |

The added stages are another matter: they are models, drawn by code the arcade does not have.

- Data: `BG_BIN\KOF_01.BIN` to `KOF_08.BIN`, loaded by `stage_load_with_3d`.
- `stage_3d_draw_ask` asks for the 3D drawing (`D_01D11DF0`); `D_009BDA20` tells the two kinds apart (`stage_start`).
- The drawing is `scene3d_frame`, once a frame, and the code before it, from `0x309700`: 58 functions, 15.8 KB, a sixth of it
  in C so far. Three of them use the PS2's vector unit (`scene3d_matrix_scale`, `scene3d_points_to_screen`, `scene3d_points_to_screen_float`).
- `g_game_settings` equal to 1 leaves the added stages out ([ps2-differences.md](ps2-differences.md)).

## What it would take on the arcade

- **Characters.** The code is the small part, and the data converts without loss ([the block](#the-block)). The block
  is made by `tools/arcadechar.py`. Left: the tables by character; the select screen.
- **Stages.** Either write a drawing of the models for the board's video chip, or make flat versions in the format of the
  arcade's stages (`ST_XX_DT.pk`, `ST_XX_GP.lz`). The second does without new code but is not the same stage.
- **Room.** On the board, memory and cartridge are limited and have to be measured. `kofxi-atomiswave`'s PC program has neither
  limit: the place to try first.

### The character select

`0x35C550` has the grid: 48 places of 10 bytes (which side column, page, x, y, and where up, down, left and right lead), the first
40 the cartridge's. Beyond each end of the board there are two rows out of sight, x 700: above, the arcade's hidden ones (35, 33,
34, 36, 37, 38, 39), and below, the added ones (45, 41, 42, 46, 47, 43, 44). Up or down goes from one to the one under it.
The pictures are in `DATA/PACK/PS.GRC`.

### Faces, names and phrases

`.GRC` is the `.BCC` compression without the size. `PS.GRC` has 56 entries: the movie's clips, the select's picture, six small ones,
the 40 faces of 256x256 in 256 colours, the seven (48 to 54) and their palettes (55), where the second and third eight colours of
each 32 are the other way round. `ORDER.GRC` has 50: the faces of 128x128, the seven in 42 to 48. The life bar's are in the second
entry of `FIGHTA.BCC` and the winner's names in `WIN/WIN_000.LZ`. Pictures are rows of blocks of 256x256, blue on top. Everything
else on them is where the cartridge has it, so `make_guest.py` copies only what is new into the cartridge's.
`MESWINJ.MES` has 611 phrases of the winner, the first 507 the cartridge's; the other 104 are only in Japanese. `VSTABLE.BIN` says which one for
each winner and loser, as the cartridge's. In English and Spanish `make_guest.py` takes them, and the letters they need, out of
Vans's patch ([The King of Fighters XI International](https://github.com/vans1belmont/kofxi-international)), with his
permission: `tools/vcdiff.py` reads just those files from the `.xdelta`. The patch is not in this repository.
