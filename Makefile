# KOF XI: both versions in one program for Windows. The folders have their own Makefile and README.
#   make sdl          once: SDL 3 (cmake, ninja, git, g++-mingw-w64-i686)
#   make              ps2/build/port/win/kofxi.exe, with the two games
#   make dev          ps2/build/port/win-dev/kofxi-dev.exe, the one for tests: it can be beside the other, with its own log
#   make only-ps2     ps2/build/port/win-only/kofxi-ps2.exe, without the arcade version (docs/preservation.md)
#   make only-arcade  arcade/build/port-windows/kofxi.exe, without the PlayStation 2 version
#   make check-ps2    the PlayStation 2 program from its C, the same as SNK's (it needs your disc: ps2/README.md)
#   make check-arcade the arcade's ROM from its C, the same as SNK's (it needs your ROM and Sega's SDK: arcade/BUILDING.md)
all:
	$(MAKE) -C ps2/port WIN=1
dev:
	$(MAKE) -C ps2/port WIN=1 DEV=1
only-ps2:
	$(MAKE) -C ps2/port WIN=1 ARCADE= O=../build/port/win-only
only-arcade:
	$(MAKE) -C arcade/port windows
sdl:
	$(MAKE) -C ps2/port sdl
check-ps2:
	$(MAKE) -C ps2
check-arcade:
	$(MAKE) -C arcade rom
.PHONY: all dev only-ps2 only-arcade sdl check-ps2 check-arcade
