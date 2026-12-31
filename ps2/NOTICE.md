# Notice

This is an independent project, for study and preservation. SNK Playmore, Sony, CRI, Sega and Metrowerks have nothing to
do with it and have not approved it. *The King of Fighters* and the other names belong to their owners.

## What the license covers

The [AGPL-3.0](../LICENSE) covers what the authors of this repository wrote: the tools, the documents, and their work in
the reconstruction, as far as they have rights over it.

The credit that whoever shares it must give is in [the general notice](../NOTICE.md#credit-additional-terms).

## What it does not cover

- **The game.** `src/` is a reconstruction of SNK's program: compiled, it gives the same bytes, and it has some of the
  game's tables and texts. The rights over the original program are their owner's, and nobody here can license them.
- **What you bring.** The disc, its executable, graphics, music, voices, Sony's SDK and Metrowerks' compiler are not
  here. Get them and use them as your country's law allows.

If you own rights over something here and want to talk about it, open an issue.

## Third parties

Most of `src/game` and `include/game` comes from [kofxi-atomiswave](../arcade), the
reconstruction of the arcade version, under the same AGPL-3.0.

The tools that `make setup` downloads (binutils, wibo) and the Python packages in `requirements.txt` are not part of
this repository and keep their own licenses. The research that the names come from is credited in the
[README](README.md#credits) and in [docs/sources.md](docs/sources.md).

## Vans

The English and Spanish win quotes that `tools/make_guest.py` can add are from The King of Fighters XI International, by Vans
(https://github.com/vans1belmont/kofxi-international, CC BY-NC-SA 4.0), used with his permission. None of it is in this
repository. Thank you, Vans.

The PC port has the languages, HOW TO PLAY and the mended stages of the same work, by his patch, which goes in the released program and
not in this repository. The concert's banner in it is by Keku.

## Anton

`../port/src/anton.h` has the outlines of some letters of Anton, copyright 2020 The Anton Project Authors
(https://github.com/googlefonts/AntonFont.git), under the SIL Open Font License 1.1: `port/res/Anton-OFL.txt`.

## Noto Sans JP

`port/src/skill_font.h` has the outlines of some letters of Noto Sans JP, copyright 2014-2021 Adobe (http://www.adobe.com/), with Reserved Font Name
'Source', under the SIL Open Font License 1.1: `port/res/NotoSansJP-OFL.txt`.

## Mukta

`../port/src/thin.h` has the outlines of letters of Mukta, copyright 2014 Girish Dalvi, Ek Type, under the SIL Open Font License,
Version 1.1: `port/res/Mukta-OFL.txt`, with the J and the Q changed: the letters of the rankings in HD.

## Archivo Black

`../port/src/archivo.h` has the outlines of letters of Archivo Black, copyright 2017 The Archivo Black Project Authors
(https://github.com/Omnibus-Type/ArchivoBlack), under the SIL Open Font License 1.1: `port/res/ArchivoBlack-OFL.txt`.
