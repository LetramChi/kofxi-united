# What the PS2 version changes

What the code itself shows, function by function, where kofxi-atomiswave's C had to change to give the PS2's bytes.
Names are still addresses where the meaning is not certain; "?" marks a guess.

## The mode

`D_009E9780` is the mode being played. Values seen: 0 (the arcade game, also what the name entry and the debug select
set), 6 (?: shares the ranking code with 0; the name entry only looks at the wins in a row), 7 practice, 8 (?: watched from a
side, `D_009E9748`; no KO clip, goes straight on), 13 (the network game ?: its own waits for the other side, no CPU opponent
rules). `D_009E9720` is the side of the practice dummy.

## One against one

`D_0092F35A`, 0 with teams, 1 and 3 one against one, 2 (?). When it is not 0: no member changes (`f_8C0A3CAC` and its
callers give 255 at once), the select puts one member in the team, the perfect is counted on one life bar, and the victory
screen takes its bonuses from the player's record (84-96) instead of working them out. `D_0092F35B` (1: 8 helpers a side,
else 16) also limits how old an input may be for a special move.

## Practice

`D_01DFBEE4` (what the menu asks for), `D_01DFBEDC` and `D_01DFBEE0` (what the player has done), `D_01DFBED0`, `D_01DFBEDB` and
`D_01DFBF14` (the dummy's options). The fighters' code sets bits as moves happen: throws, knock-downs, special moves...

## The fight

- Damage, guard damage and stun are multiplied by a new percentage of the one who is hit (entry 1 of the character's
  table 0x18DED0 reads): characters have their own defence.
- 48 characters in the select (0-47), the PS2's own from 40 on; the hidden ones (33-39, 41-47) have a bit each in
  `g_8C18F09A` (unlocked). Two of them (30 and 47) can't be in the same team.
- 17 stages (0-16), the ones after the ninth loaded from other lists. `D_0092F340` is the stage; from 9 on the size is fixed,
  1536 x 704.

## The rest

- A picture's texture is put into its list by hand (`filename = data`) instead of with `njSetTextureName`.
- The director's loader prints `lodGameLoadDirector %i` with the frames it took.

## The score tables

The arcade keeps two tables of scores in its backup memory. The PS2 fills five with the defaults: three of the first kind
(`D_0092EE90`, `D_0092EDF0`, `D_0092ED50`) and two of the second (`D_0092ECD0`, `D_0092EC50`, the latter with defaults of
its own at `D_0035E5E0`). A place in the ranking
is looked up in `D_0092EDF0` in mode 4, in `D_0092ED50` in mode 2 and in `D_0092EE90` otherwise; for the wins, in
`D_0092EC50` in mode 6 and in `D_0092ECD0` otherwise. Modes 1, 3, 5, 7 and 13 have no ranking (`func_0017C330` and the one
after it).

## More stages

`D_0092F340` is the stage. The arcade's are 0 to 8; the PS2 goes on from 9, and those are built another way
(`func_00154190` instead of the arcade's planes: `func_00150CC0`), with tints of their own for the characters
(`func_00152CC0`). `D_0092F35B` equal to 1 keeps the game to the arcade's seven stages: the order of a game comes from
`D_0035E710` (7 stages) or else from `D_0035E660` (15: the seven, then 9 to 16), and it also sets how many partners' tasks a
side can have (8, or else 16). Taking a stage at random leaves out 7 and 8 (`func_00150940`).

## Practice's exercises

In practice (mode 7) the damage function (`func_0018BC80`) takes no damage from some attacks while an exercise that needs
another thing is asked: `D_01DFBEE4` has a bit for each exercise asked and `D_01DFBEDC` one for each done.
