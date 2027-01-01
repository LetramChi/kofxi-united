# KOF XI's source built for a PC, as 32-bit code. From the repository's root:
#   make -C port            build/port/kofxi (Linux; needs gcc-multilib)
#   make -C port windows    build/port-windows/kofxi.exe (needs gcc-mingw-w64-i686)
#   make -C port check      layout of the variables and prototypes
# The files of the cartridge: put your kofxi.zip next to the program
ROOT   := ..
# what is the same in the two versions' ports
BOTH   := $(ROOT)/../port/src
B      ?= $(ROOT)/build/port
CC     := gcc
NM     ?= nm
PYTHON ?= python3
OPT    ?= -O1 -g
EXE    ?= kofxi
WINDOW ?= none
GPU    ?= gpu_none
# SDL, built by `make -C port sdl`, for Vulkan and Direct3D 12; without it there is only OpenGL
SDL    ?= $(wildcard $(ROOT)/build/sdl-win32)
LDEXTRA ?= -Wl,-z,noexecstack

# a test build for Linux compares what the card draws: `make -C port sdl-linux`, and --compare
SDLT   ?= $(wildcard $(ROOT)/build/sdl-linux32)
ifeq ($(CC)$(if $(SDLT),1)$(findstring sdl,$(WINDOW)),gcc1)
GPU    := gpu_sdl
GPUFLAGS := -I$(SDLT)/include
LIBS   += $(SDLT)/lib/libSDL3.a -ldl
endif

# Vans's patch, with the English and Spanish phrases of the PS2 version's characters (NOTICE.md): inside the program if it is there
VANS   ?= $(wildcard $(ROOT)/build/KOFXI_International_PS2.xdelta)

# in the link order of the original (config/order.txt): the variables in RAM depend on it
GAME   := $(filter-out dbgflags dbgbank dbgmem dbgwin,$(shell cat $(ROOT)/config/order.txt))
PORT   := $(sort $(basename $(notdir $(wildcard src/*.c $(BOTH)/*.c))))
GOBJ   := $(patsubst %,$(B)/game/%.o,$(GAME))
# the board's own library, from its original source; the port has the rest (port/src/board.c)
SX     := $(filter-out sx_Gun sx_LongBook sx_SramUtl,$(basename $(notdir $(wildcard $(ROOT)/atomiswave/src/lib/sx/*.c))))
SOBJ   := $(patsubst %,$(B)/board/%.o,$(SX))
CHIPS  := -e 's/0xA0200000/((unsigned long)board_sram)/g' -e 's/0xA00\(1[0-9A-F]\{4\}\)\b/((unsigned long)board_flash + 0x\1)/g' \
          -e 's/0xA0600\(2[0-9A-F]\{2\}\)\b/((unsigned long)board_port + 0x\1)/g' -e 's/0xA05F[0-9A-F]\{4\}\b/((unsigned long)board_dma)/g' \
          -e 's/0xA[45]000000\b/board_ram/g' \
          -e 's/= \(time->month\[i\]\) \/ games;/= games ? \1 \/ games : 0;/'  # a month without games: Hitachi'\''s division gives 0
POBJ   := $(patsubst %,$(B)/port/%.o,$(filter-out dbgwin mark window_% gpu_% pads_%,$(PORT)) window_$(WINDOW) $(GPU) $(if $(filter win32gpu_sdl sdlgpu_sdl,$(WINDOW)$(GPU)),pads_sdl,pads_none) $(if $(filter win32,$(WINDOW)),gpu_gl))

# GekkoNet: the rollback's reckoning (port/gekkonet)
GEKKO  := $(ROOT)/../port/gekkonet
NETOBJ := $(patsubst $(GEKKO)/src/%.cpp,$(B)/gekko/%.o,$(wildcard $(GEKKO)/src/*.cpp))
CXX    := $(if $(findstring mingw,$(CC)),i686-w64-mingw32-g++,g++)

ARCH   := -m32 -msse2 -mfpmath=sse
GFLAGS := $(ARCH) $(OPT) -std=gnu89 -w -DKOFXI_PORT -fno-builtin -fno-pic -fno-stack-protector -fno-common \
          -fno-toplevel-reorder -malign-data=abi -fno-zero-initialized-in-bss -fno-strict-aliasing -fwrapv \
          -ffp-contract=off -fsingle-precision-constant -I$(ROOT)/src/include -Iinclude -include port.h
PFLAGS := $(ARCH) $(OPT) -std=gnu99 -Wall -fno-pic -fno-strict-aliasing -I$(ROOT)/src/include -Iinclude -Isrc -I$(BOTH) $(if $(DEV),-DKOFXI_DEV)
NETLIBS := -lstdc++ $(if $(findstring mingw,$(CC)),-lws2_32)
NETFLAGS := $(ARCH) -O2 -std=gnu++20 -w -fno-pic -DGEKKONET_STATIC -DGEKKONET_NO_ASIO -I$(GEKKO)/include -I$(GEKKO)/include/private -I$(GEKKO)

$(B)/$(EXE): $(NETOBJ) $(GOBJ) $(B)/port/dbgwin.o $(POBJ) $(SOBJ) $(B)/port/mark0.o $(B)/port/mark1.o $(RES) $(ROOT)/tools/portstubs.py $(ROOT)/config/aliases.tsv
	$(PYTHON) $(ROOT)/tools/portstubs.py --nm $(NM) $(B)/missing $(GOBJ) $(B)/port/dbgwin.o $(POBJ) $(SOBJ)
	$(CC) $(ARCH) -w -fno-pic -c $(B)/missing.c -o $(B)/missing.o
	$(CC) $(ARCH) -no-pie -o $@ $(LINKORDER) $(B)/missing.o $(B)/missing.ld $(RES) -lm -lpthread $(LDEXTRA) $(LIBS) $(NETLIBS)

# dbgwin.o takes the place of dbgwin.cpp; what is between the marks goes back when the board restarts
LINKORDER = $(B)/port/mark0.o $(foreach n,$(shell cat $(ROOT)/config/order.txt),$(if $(filter dbgwin,$(n)),$(B)/port/dbgwin.o,\
            $(if $(filter $(n),$(GAME)),$(B)/game/$(n).o))) $(SOBJ) $(B)/port/mark1.o $(POBJ) $(if $(findstring KOFXI_UNITED,$(CC)),,$(NETOBJ))

$(B)/game/main.o: GFLAGS += -Dmain=kof_main
$(B)/game/%.o: $(ROOT)/src/game/%.c include/port.h $(wildcard $(ROOT)/src/include/*.h)
	@mkdir -p $(@D)
	$(CC) $(GFLAGS) -c $< -o $@
$(B)/board/%.o: $(ROOT)/atomiswave/src/lib/sx/%.c include/board.h Makefile
	@mkdir -p $(@D)
	sed $(CHIPS) $< > $(B)/board/$*.c
	$(CC) $(filter-out -include port.h,$(GFLAGS)) -include board.h -I$(ROOT)/atomiswave/src/lib/sx -c $(B)/board/$*.c -o $@
# there it writes to the chip that restarts the board
$(B)/board/sx_System.o: GFLAGS += -DsxSysReset=sxSysResetBoard
# the game asks for a fifth player
$(B)/board/sx_Input.o: GFLAGS += -DsxInputGetPlayer=sxInputPlayerOf
$(B)/port/gpu_sdl.o $(B)/port/pads_sdl.o $(B)/port/window_sdl.o $(B)/port/desk.o: PFLAGS += $(GPUFLAGS)
$(B)/port/disc.o: PFLAGS += -O2 $(if $(VANS),-DVANS='"$(VANS)"')
$(B)/port/net.o $(B)/port/link.o: PFLAGS += -DGEKKONET_STATIC -I$(GEKKO)/include
$(B)/gekko/%.o: $(GEKKO)/src/%.cpp $(wildcard $(GEKKO)/include/*.h $(GEKKO)/include/private/*.h $(GEKKO)/include/private/session/*.h)
	@mkdir -p $(@D)
	$(CXX) $(NETFLAGS) -c $< -o $@
$(B)/port/raster.o: PFLAGS += -O3 -fno-math-errno
$(B)/port/dbgwin.o: PFLAGS += -fno-toplevel-reorder -fno-common
$(B)/port/mark%.o: src/mark.c
	@mkdir -p $(@D)
	$(CC) $(PFLAGS) -fno-common -DMARK=$* -c $< -o $@
$(B)/port/report.o $(B)/port/net.o: $(B)/version.h
$(B)/port/report.o $(B)/port/net.o: PFLAGS += -I$(B)
# the commit, and a sum of the source: two who play online have to have the same, whatever system each one has. Written again only when it changes
$(B)/version.h: FORCE
	@mkdir -p $(@D)
	@echo '#define VERSION "$(shell git -C $(ROOT) log -1 --format="%h of %cs" 2>/dev/null || echo unknown)$(if $(shell git -C $(ROOT) status --porcelain -uno 2>/dev/null), with changes)"' > $@.new
	@echo '#define SOURCE "$(shell cat $(sort $(wildcard $(ROOT)/src/game/* $(ROOT)/src/include/* $(ROOT)/atomiswave/src/lib/sx/* $(filter-out src/window_% src/gpu%,$(wildcard src/*)) include/* $(BOTH)/*.c $(BOTH)/*.h $(GEKKO)/src/* $(GEKKO)/include/*.h)) 2>/dev/null | cksum)"' >> $@.new
	@cmp -s $@.new $@ && rm $@.new || mv $@.new $@
FORCE:
$(B)/port/%.o: src/%.c $(wildcard src/*.h $(BOTH)/*.h)
	@mkdir -p $(@D)
	$(CC) $(PFLAGS) -c $< -o $@
$(B)/port/%.o: $(BOTH)/%.c $(wildcard src/*.h $(BOTH)/*.h)
	@mkdir -p $(@D)
	$(CC) $(PFLAGS) -c $< -o $@

# the icon and what Explorer says of the file
$(B)/kofxi.res.o: res/kofxi.rc res/kofxi.ico $(BOTH)/release.h
	@mkdir -p $(@D)
	$(WINDRES) -I res -I $(BOTH) $< -O coff -o $@

windows:
	$(MAKE) $(if $(SDL),GPU=gpu_sdl GPUFLAGS=-I$(SDL)/include) CC=i686-w64-mingw32-gcc NM=i686-w64-mingw32-nm B=$(ROOT)/build/port-windows EXE=kofxi.exe WINDOW=win32 WINDRES=i686-w64-mingw32-windres \
	  RES=$(ROOT)/build/port-windows/kofxi.res.o \
	  LDEXTRA="-mwindows -Wl,--large-address-aware" LIBS="-static $(if $(SDL),$(SDL)/lib/libSDL3.a -limm32 -lole32 -loleaut32 -lversion -luuid -ladvapi32 -lsetupapi -lshell32) \
	  -lopengl32 -lgdi32 -lmsimg32 -luser32 -lwinmm -lcomdlg32 -ladvapi32"

# both versions in one program (port/src/united.h): this one in an object, for `ps2/port`'s Makefile
UNITED := $(ROOT)/build/port-united$(if $(DEV),-dev)
united:
	$(MAKE) $(if $(SDL),GPU=gpu_sdl GPUFLAGS=-I$(SDL)/include) CC="i686-w64-mingw32-gcc -DKOFXI_UNITED" NM=i686-w64-mingw32-nm B=$(UNITED) WINDOW=win32 \
	  WINDRES=i686-w64-mingw32-windres RES= $(UNITED)/atomiswave.o
# the same, for Linux
UNITED_LINUX := $(ROOT)/build/port-united-linux$(if $(DEV),-dev)
united-linux:
	$(MAKE) GPU=gpu_sdl GPUFLAGS=-I$(SDL)/include CC="gcc -DKOFXI_UNITED -DWITH_SDL" NM=nm US= BINUTILS= B=$(UNITED_LINUX) WINDOW=sdl RES= $(UNITED_LINUX)/atomiswave.o
# who puts them together, and what goes before each name in an object
BINUTILS := i686-w64-mingw32-
US     := _
$(B)/gekko.a: $(NETOBJ)
	rm -f $@; $(BINUTILS)ar rcs $@ $^
$(B)/atomiswave.o: $(B)/gekko.a $(GOBJ) $(B)/port/dbgwin.o $(POBJ) $(SOBJ) $(B)/port/mark0.o $(B)/port/mark1.o $(ROOT)/tools/portstubs.py $(ROOT)/config/aliases.tsv
	$(PYTHON) $(ROOT)/tools/portstubs.py --nm $(NM) $(B)/missing $(GOBJ) $(B)/port/dbgwin.o $(POBJ) $(SOBJ)
	$(CC) $(ARCH) -w -fno-pic -c $(B)/missing.c -o $(B)/missing.o
	$(CC) $(ARCH) $(if $(US),,-no-pie) -nostdlib -r -o $(B)/all.o $(LINKORDER) $(B)/missing.o
	(echo $(US)atomiswave_run; cut -f2 $(ROOT)/config/aliases.tsv | grep '^g_' | sort -u | sed 's/^/$(US)/') > $(B)/seen.txt
	# config/aliases.tsv is for who links it: missing.ld. The other version has variables of the same names: these get aw_ in front
	(cat $(B)/seen.txt; cut -f1 $(ROOT)/config/aliases.tsv | sed 's/^/$(US)/') | grep '^$(US)g_' | sort -u | sed 's/.*/& $(US)aw$(if $(US),,_)&/' > $(B)/names.txt
	$(BINUTILS)objcopy --keep-global-symbols=$(B)/seen.txt $(B)/all.o $(B)/some.o
	$(BINUTILS)objcopy --redefine-syms=$(B)/names.txt $(B)/some.o $@
	sed -i 's/\b$(US)g_/$(US)aw_g_/g' $(B)/missing.ld

# SDL for the 32-bit Windows program, only with what the port uses (needs cmake, ninja, git and g++-mingw-w64-i686)
sdl:
	test -d $(ROOT)/build/sdl-src || git clone -q --depth 1 -b release-3.4.22 https://github.com/libsdl-org/SDL $(ROOT)/build/sdl-src
	cmake -S $(ROOT)/build/sdl-src -B $(ROOT)/build/sdl-obj -G Ninja -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=x86 \
	  -DCMAKE_C_COMPILER=i686-w64-mingw32-gcc -DCMAKE_CXX_COMPILER=i686-w64-mingw32-g++ -DCMAKE_RC_COMPILER=i686-w64-mingw32-windres -DCMAKE_BUILD_TYPE=MinSizeRel \
	  -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF -DSDL_AUDIO=OFF -DSDL_JOYSTICK=ON -DSDL_HIDAPI=ON -DSDL_HIDAPI_LIBUSB=OFF -DSDL_HAPTIC=OFF \
	  -DSDL_CAMERA=OFF -DSDL_SENSOR=OFF -DSDL_RENDER=OFF -DSDL_POWER=OFF -DSDL_DIALOG=OFF -DSDL_OPENGLES=OFF \
	  -DCMAKE_INSTALL_PREFIX=$(abspath $(ROOT))/build/sdl-win32
	ninja -C $(ROOT)/build/sdl-obj install

sdl-linux:
	test -d $(ROOT)/build/sdl-src || git clone -q --depth 1 -b release-3.4.22 https://github.com/libsdl-org/SDL $(ROOT)/build/sdl-src
	CFLAGS=-m32 cmake -S $(ROOT)/build/sdl-src -B $(ROOT)/build/sdl-obj32 -G Ninja -DCMAKE_BUILD_TYPE=MinSizeRel \
	  -DCMAKE_C_FLAGS=-m32 -DCMAKE_CXX_FLAGS=-m32 -DSDL_UNIX_CONSOLE_BUILD=ON \
	  -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF -DSDL_AUDIO=OFF -DSDL_JOYSTICK=OFF -DSDL_HAPTIC=OFF \
	  -DSDL_CAMERA=OFF -DSDL_SENSOR=OFF -DSDL_RENDER=OFF -DSDL_POWER=OFF -DSDL_DIALOG=OFF -DSDL_OPENGL=OFF -DSDL_OPENGLES=OFF \
	  -DSDL_X11=OFF -DSDL_WAYLAND=OFF -DSDL_KMSDRM=OFF -DSDL_DBUS=OFF -DSDL_IBUS=OFF -DSDL_LIBUDEV=OFF \
	  -DCMAKE_INSTALL_PREFIX=$(abspath $(ROOT))/build/sdl-linux32
	ninja -C $(ROOT)/build/sdl-obj32 install

check: $(B)/$(EXE)
	$(PYTHON) $(ROOT)/tools/portproto.py
	$(PYTHON) $(ROOT)/tools/portlayout.py $(NM) $<

clean:
	rm -rf $(B)/game $(B)/port $(B)/board $(B)/missing.* $(B)/$(EXE)

.PHONY: windows united united-linux sdl sdl-linux check clean
