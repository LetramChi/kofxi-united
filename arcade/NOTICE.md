# Notice

This is an independent project, for study and preservation. SNK, Sammy, Sega and Hitachi have nothing to do with it
and have not approved it. *The King of Fighters* and the other names belong to their owners.

## What the license covers

The [AGPL-3.0](../LICENSE) covers what the authors of this repository wrote: the port, the tools, the documents, and
their work in the reconstruction, as far as they have rights over it.

The credit that whoever shares it must give is in [the general notice](../NOTICE.md#credit-additional-terms).

## What it does not cover

- **The game.** `src/game` is a reconstruction of SNK's program: compiled, it gives the same bytes, and it has the
  game's tables and texts. The rights over the original program are their owner's, and nobody here can license them.
- **The board's and Sega's code.** The same goes for `atomiswave/src`, a reconstruction of the board's libraries, and
  for `src/boot`.
- **What you bring.** ROMs, graphics, music, voices, Sega's SDK and Hitachi's compiler are not here. Get them and use
  them as your country's law allows.

A program built from this source, `kofxi.exe` included, contains the reconstructed code of the game. It does not
contain its graphics, music or voices.

If you own rights over something here and want to talk about it, open an issue.

## Third parties

Part of the board's library in `atomiswave/src/lib/sx` and two of the tools in `atomiswave/tools` are ez2torta's work, here with his
permission: the [README](README.md#credit) says which.

`atomiswave/src/lib/shinobi_aw/syChain.c` is based in part on gibletto's
[mvc2-naomi-dc](https://github.com/gibletto/mvc2-naomi-dc), under the same AGPL-3.0.

What the PS2 version's characters say when they win, in English and Spanish, and the letters it needs, come from
[The King of Fighters XI International](https://github.com/vans1belmont/kofxi-international), by Vans, with his permission.
They are not in this repository: if his patch, `KOFXI_International_PS2.xdelta`, is in `build`, `make -C port` puts it as it
is inside the program, that reads the phrases from it. His work is under
[CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/).

The cipher of the Atomiswave's ROMs (`atomiswave/tools/awrom.py`, `port/src/cart.c`) comes from MAME's `awboard.cpp`,
by Olivier Galibert and Andreas Naive, under this license:

> Redistribution and use in source and binary forms, with or without modification, are permitted provided that the
> following conditions are met:
>
> 1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following
>    disclaimer.
> 2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the
>    following disclaimer in the documentation and/or other materials provided with the distribution.
> 3. Neither the name of the copyright holder nor the names of its contributors may be used to endorse or promote
>    products derived from this software without specific prior written permission.
>
> THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
> INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
> DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
> SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
> SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
> WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
> OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

`kofxi.exe` includes the run-time of MinGW-w64 and GCC, under their own licenses.

The letters of the port's event mode (`port/src/letters.c`) are made from Anton, copyright 2020 The Anton Project
Authors, under the SIL Open Font License 1.1: `port/res/Anton-OFL.txt`. So are HD TEXT's (`../port/src/anton.h`), and with them those of
Archivo Black (`../port/src/archivo.h`), copyright 2017 The Archivo Black Project Authors
(https://github.com/Omnibus-Type/ArchivoBlack), under the same license: `port/res/ArchivoBlack-OFL.txt`.

`kofxi.exe` may include SDL 3 (https://libsdl.org), copyright Sam Lantinga, under the zlib license. It is not in this
repository: `make -C port sdl` gets it.
