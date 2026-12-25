# The executable

`SLPS_256.60` of the Japanese disc, v1.03: 3,168,728 bytes, MD5 `336650d6c0dd2a84dca7910ac134e20d`,
SHA-1 `5b40279f5de311847c5df352022dbb045d3ddd9c` (`make info`, 22 Dec 2026).

## Layout

| Program header | File | Address | File size | Memory size | |
|---|---|---|---|---|---|
| LOAD | `0x100` | `0x00100000` | `0x305700` | `0x1CFBF80` | code, constants, data; zeros (.bss) from `0x405700` to `0x1DFBF80` (27 MB) |
| LOAD | `0x305800` | `0x01DFBF80` | 0 | 0 | empty |
| LOAD | `0x305800` | `0x70000000` | 0 | `0x19E0` | the scratchpad (16 KB of fast RAM): 6,624 bytes of variables |

Entry `0x00100008`: Sony's start-up (crt0) zeroes the registers, clears .bss from `0x405700` to `0x1DFBF80`, and goes on.
`$gp` is not used for small data (Metrowerks without `-sdata`): splat needs no `gp_value`.

The section headers are there but without names: one section covers the loaded block, then `.comment`
(`MW MIPS C Compiler (2.4.1.01)`) and `.reginfo`. So the code/data edge comes from the code: the last `jr ra` is at
`0x359C88`, its delay slot ends at `0x359C90`. `0x359C90-0x405700` (701 KB) are constants and data.
But the last code is at `0x3583B4` (a `jr ra` and its delay slot): `0x358400` starts with libgraph's data
(`PsIIlibgraph3100`), and the `jr ra` at `0x359C88` is a word of data. The edge is `0x358400` (`DATA_START` in the Makefile).

## Compiler

A 3.0.1 build of mwccps2 (2003-2006), at `-O3`/`-O4`: see docs/compiler.md. Sony's and CRI's libraries were compiled by
their makers; they are linked as they are.

## Who wrote what (first map)

From the strings each stretch of code refers to and how its functions are aligned (Metrowerks starts every function on
16 bytes, the libraries' compilers on 8), 22 Dec 2026. SNK's edges are exact: Metrowerks saves the registers a function
uses with `sq`, the libraries' gcc with `sd`. The others are approximate (to a few functions):

| From | To | What |
|---|---|---|
| `0x100000` | `0x12E830` | Sony: crt0, libgraph, libdma, libvu0, libipu/libmpeg, libkernl (SIF, stdio), libcdvd, libmc; Metrowerks' C library (MSL: printf) |
| `0x12E830` | `0x1A5908` | **SNK** (487 KB): selects and directors, stages, effects, sound, files, the module loading |
| `0x1A5908` | `0x203C50` | libnetcnfif (with a piece of **SNK**'s at `0x1A7B70`-`0x1A7EB8`: the main loop's end); CRI ADX (ADXF, ADXT, ADXB...), CRI's file layer (cvFs), Sofdec (MW, SFD, SFX) |
| `0x203C50` | `0x20ED00` | **SNK** (45 KB): the tasks and screens that use KDDI's lobby |
| `0x20ED00` | `0x220000` | KDDI's GameSync lobby (`gss...`) |
| `0x220000` | `0x2E8000` | Sony libeenet, libhttps, libscf, with RSA's SSL/crypto (BSAFE) |
| `0x2E8000` | `0x2FD030` | GameSync match, Sony's HTTP |
| `0x2FD030` | `0x3583B8` | **SNK** (373 KB): memory card, menus, the HUD, training/pause, directors, the network menu |

So about 907 KB of the 2.4 MB of code is SNK's (kofxi-atomiswave: 624 KB); the rest is linked as it is.

## Libraries named in it

| Library | Version |
|---|---|
| Sony: libgraph, libdma, libvu0, libipu, libkernl, libsdr, libcdvd, libpad, libmc, libtimer, libeenet, libhttps, libscf | SDK 3.1.0 (`PsIIlib... 3100`) |
| CRI ADX: ADXRT 3.020, ADXF 7.44, ADXT 9.71, ADXPS2 2.63, CRI CFG 1.01 | built 13 Dec 2005 |
| CRI Sofdec (the movies): SFD/MPV/M2V/MPS 1.976, SFH 1.19, SFX 2.32, CFT 1.80, SUD 0.05 | built 28 Nov 2005 |

libeenet, libhttps and libscf are the network (the removed NETWORK MATCH); the native port takes their IOP modules out.

## Census (tools/census.py)

11,315 functions in `0x100000-0x358400`; 91.8 % of the bytes are instructions a path reaches. Found by: `jal` 5,533,
code pointers in data 2,765, sweep of the gaps 2,642, tail calls 348, named 26, entry 1. A first pass: some of the
pointer- and sweep-found starts may be inside a function (a pointer into a table of labels, data among code); they are
checked as the libraries are set apart (stage 2). It does not change the build: the bytes are the same either way.

## Data among the code

21 words inside library functions written by hand (CRI and Sony asm, e.g. `0x274B4C`, `0x2DA384`, `0x2E473C`) decode as
MIPS III opcodes the R5900 lacks (`ll`, `sc`, `lld`, `scd`, `swc2`): `tools/build.py` writes them as `.word`.
