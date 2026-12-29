# Keeping each game

Three things are to stay possible for good, whatever is added to the program that plays both:

1. **The originals.** SNK's own program of each game, from the C in this repository, the same to the last byte.
2. **Each game by itself.** A program for Windows with only one of the two.
3. **What was learnt.** How each one works, and what each version changed.

## 1. The originals

| | PlayStation 2 | Atomiswave |
|---|---|---|
| Its code | `ps2/src` | `arcade/src` |
| Command | `make check-ps2` | `make check-arcade WIBO=path/to/wibo` |
| What it makes | `SLPS_256.60`, 3,168,728 bytes | `ax3201p01.fmem1`, 8,388,608 bytes |
| It has to be | MD5 `336650d6c0dd2a84dca7910ac134e20d` | MD5 `36cde602c9bb8dc7b1e0749d663db8b9` |
| How, in full | [ps2/README.md](../ps2/README.md) | [arcade/BUILDING.md](../arcade/BUILDING.md) |

What the ports change in the games' code is always between `#ifdef KOFXI_PORT` and `#endif`: these two builds do not see it. A change
outside of that is a mistake, and these two commands tell it. Last seen well: 28 Dec 2026, both.

## 2. Each game by itself

| | Command | Program |
|---|---|---|
| Both, as it is published | `make` | `ps2/build/port/win/kofxi.exe` |
| Only the PlayStation 2 version | `make only-ps2` | `ps2/build/port/win-only/kofxi-ps2.exe` |
| Only the arcade version | `make only-arcade` | `arcade/build/port-windows/kofxi.exe` |

Fights online are the arcade version's, and their menu is in the PlayStation 2 version's: neither has them by itself. These two are the games
with the port's changes (the window, the options, the picture), and not the bare originals. All of those changes in the games' code can be found with
`grep -rn KOFXI_PORT ps2/src arcade/src`.

## 3. What was learnt

| | |
|---|---|
| The arcade's program, how it was matched, its port | [arcade/docs](../arcade/docs) |
| The console's program, its compiler, how it was matched, its port, its save | [ps2/docs](../ps2/docs) |
| What the console's version changed and added | [ps2-differences.md](../ps2/docs/ps2-differences.md), [ps2-extras.md](../ps2/docs/ps2-extras.md) |
| Fights online | [netplay.md](netplay.md) |

## What is not in this repository

Nothing of SNK's, Sega's, Sony's or Metrowerks' can be here. Without these files the originals cannot be built again, so keep your own copies, in two places,
one of them not this computer. The SHA-256 says that a copy is still good (`certutil -hashfile FILE SHA256` in Windows).

| File | For | SHA-256 |
|---|---|---|
| Your image of the disc SLPS-25660 (`.iso`, 2,540,208,128 bytes, SHA-1 `5df730fae1e8f13294cd497f2b0939497038033e`) | both PS2 builds, and to play | its `SLPS_256.60`: `ab4aa3eb485b88dec565f6aeda4de3d47d7c7ec9e0c6304ee4befad6b4ebe4bd` |
| Your `kofxi.zip` | the arcade's ROM, and to play | its `ax3201p01.fmem1`: `4131ec97f94f5311f40888342436b8aec59ee98e9359d971cf0f8a4a2543db39` |
| `_SETUP.1`, of Sega's Katana SDK R2.00J: the installer's files (InstallShield 3, 18 Sep 2000, 394,022,156 bytes), with SHC 5.1 Release 13, `lnk` 6.0E, Ninja, Kamui and Shinobi | the arcade's compiler and libraries | `2602eb737ffb4338a399d68162535ebaec4d627eb55d150984473367b4fd36a8` |
| `KOFXI_International_PS2.xdelta`, of Vans | the languages, in the PS2 version's port (`ps2/build`) | `8c43463abbfb638a424eabddf9fc54028f9e2728a577442714e5a6c6543b2677` |

These come from the internet as they are needed. They are public, but a page can go away: keep a copy, above all of the compiler, that nobody makes any more.

| | Version used |
|---|---|
| The PS2 compiler, Metrowerks' `mwccps2.exe` 3.0.1 b198. `make setup` brings it, as [decomp.me](https://github.com/decompme/compilers/releases/tag/compilers) keeps it: `mwcps2-3.0.1b198-051011.tar.gz` | SHA-256 of the `.exe`: `41983e892a7b4a34b3ba96c2dd9d45f6a52d96a5ac4120dc479246786b124184` |
| [wibo](https://github.com/decompals/wibo), to run those compilers in Linux | 0.7.0 for the PS2; built from its source for the arcade |
| [binutils for the PS2](https://github.com/decompals/binutils-mips-ps2-decompals) | what `make setup` leaves in `ps2/tools/binutils` |
| [SDL](https://github.com/libsdl-org/SDL) | 3.4.22, with `ps2/port/sdl.patch` |
| Python's: splat64, spimdisasm, rabbitizer, dclimplode, pycparser | 0.50.1, 1.43.0, 1.16.2, 0.0.1.0, 3.12 |

## A copy of all this

`git clone --mirror` brings the repository with all its history, and `git bundle create kofxi.bundle --all` leaves it in one file, that needs
nobody's server: `git clone kofxi.bundle` opens it again. That file and those of the table above are everything.
