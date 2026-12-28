# The save file, from the code

`save_build` (0x2FD4A0, `src/game/mcsave.c`) lays the game's records out in the card buffer (`mc_buffer`, 0x295B8 bytes)
and `save_load` (0x2FD760) takes them back. The offsets agree with ATG's description of `BISLPS-25660SYS` (169,400
bytes); here is where each part lives in memory.

| Offset | Size | From | What (as known) |
|---|---|---|---|
| `0x0000` | 4 | | checksums: byte sum of each quarter of `+0x4..end` (0xA56D bytes each), `save_checksums_write` |
| `0x0004` | 2 | | version, `0x80`; 0 is refused on load |
| `0x0006` | `0xC000` | `0x9BF240` | |
| `0xC006` | `0x2A8` | `0x9BEF90` | |
| `0xC2AE` | `0x2A8` | `0x9BECE0` | |
| `0xC556` | 1 | `0x9CB288` | |
| `0xC557` | `0x1CC24` | `0x9CB290` | |
| `0x2917B` | 7 | `0x9CB280` | game options (first part; ATG: 25 bytes of options) |
| `0x29182` | 11 | `0x9CB270` | game options |
| `0x2918D` | 4 | `0x9CB268` | game options |
| `0x29191` | 18 | `0x9CB250` | KEY SETTING, 1P and 2P (9 bytes each) |
| `0x291A3` | 11 | `0x9CB240` | |
| `0x291AE` | 42 | `0x9BEC50` | challenge flags |
| `0x291D8` | 74 | `0x9BEC90` | gallery |
| `0x29222` | 2 | `0x9BEC80` | unlock mask |
| `0x29224` | `0xA0` | `0x92EDF0` | |
| `0x292C4` | `0xA0` | `0x92ED50` | |
| `0x29364` | `0xA0` | `0x92EE90` | |
| `0x29404` | `0x78` | `0x92EC50` | |
| `0x2947C` | `0x78` | `0x92ECD0` | |
| `0x294F4` | 4 | `0x1DFBEA8` | |
| `0x294F8` | 6 | `0x9BEC40` | (`0x9BEC44`: hidden characters unlocked; KOF XI International keeps its language at `0x9BEC46`) |
| `0x294FE` | | | end of the records; the rest of the buffer stays zero |

Both functions stop the program (`*(int *)1 = 1`) if the records would run past the buffer.

`card_snapshot_take` / `card_snapshot_differs` (`src/game/mcard.c`) copy and compare a shorter set of the same records against
another buffer (0x115F080): `0x9CB288`, `0x9BF240`, `0x9CB280`, `0x9CB270`, `0x9CB268`, the KEY SETTING; and
`key_setting_snapshot_take` / `key_setting_changed` keep a copy of the KEY SETTING (0x9E7EC0) to tell whether it changed.
