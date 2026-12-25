# Contributing

Reports and changes are welcome.

## Never add

ROMs or parts of them, files taken out of the cartridge, Sega's SDK or Hitachi's compiler, or links to them. Not in a
commit, an issue or a picture of a listing. `tests/repo.py` stops what is not text.

## The game's code (`src/game`, `src/boot`, `atomiswave`)

It has to keep giving the original program: `make WIBO=... rom` ends with *the same as the original ROM*. Better names,
comments and types that do not change the code are very useful. What the port needs to do differently goes inside
`#ifdef KOFXI_PORT` or `PORT_ONLY(...)`; what changes the game for the board, inside a definition of its own.
`docs/matching.md` explains how SHC thinks.

## The port

    make -C port && make -C port check && python3 tests/cart.py

Texts in the game, the menu and `kofxi.ini` are in English.

## Reporting a crash

Attach `kofxi-crash.txt` and say which characters, which stage and what was happening. If something looks or sounds
different from the arcade, say where it can be compared.
