# The PC port (docs/port.md). From the root, after `make`:
#   make -C port                 Linux, 32 bits (gcc-multilib)
#   make -C port sdl             once, before Windows: SDL: gamepads, Vulkan and Direct3D 12 (cmake, ninja, git, g++-mingw-w64-i686)
#   make -C port WIN=1           Windows (gcc-mingw-w64-i686)
R      := ..
B      := $(R)/build/port
# what is the same in the two versions' ports
BOTH   := $(R)/../port/src
SDL    ?= $(R)/build/sdl-win32
ifdef WIN
CC     := i686-w64-mingw32-gcc
NM     := i686-w64-mingw32-nm
OBJCOPY := i686-w64-mingw32-objcopy
O      := $(B)/win$(if $(DEV),-dev)
P      := _
EXE    := $(O)/kofxi-ps2.exe
LINK   := -Wl,-T,$(O)/windows.ld -Wl,--image-base=0xF0000 -Wl,--large-address-aware -Wl,--disable-dynamicbase -Wl,--disable-reloc-section -Wl,--stack=8388608 -s -static -mwindows -lopengl32 -lgdi32 -lwinmm -lcomdlg32 \
          $(SDL)/lib/libSDL3.a -ldinput8 -lole32 -loleaut32 -limm32 -lversion -luuid -ladvapi32 -lsetupapi -lshell32 -luser32 -lgdi32 -lwinmm
# both versions in one program: the arcade's is beside this folder (ARCADE= without it)
ARCADE ?= $(patsubst %/port/Makefile,%,$(wildcard $(R)/../arcade/port/Makefile))
ifneq ($(ARCADE),)
EXE    := $(O)/kofxi$(if $(DEV),-dev).exe
UNITED := $(ARCADE)/build/port-united$(if $(DEV),-dev)/atomiswave.o
LINK   += -lmsimg32 -lws2_32 -lstdc++ -lpthread
endif
else
CC     := gcc
NM     := nm
OBJCOPY := objcopy
O      := $(B)/linux
P      :=
EXE    := $(O)/kofxi-ps2
LINK   := -no-pie -Wl,-Ttext-segment=0x40000000 -lpthread
endif
OPT    ?= -O1 -g
# the console's fields of bits, not Microsoft's
BITS   := $(if $(WIN),-mno-ms-bitfields)
FLAGS  := $(BITS) -m32 -msse2 -mfpmath=sse -mstackrealign -malign-double -fno-strict-aliasing -fwrapv -fno-pic -fno-common -fno-stack-protector $(OPT)
# what the game leaves without a value (the button of some of the computer's commands, for one) is 0, and not what the stack had:
# with that, two PCs with different cards or systems would not play the same fight; and its loops go over the ends of its tables, that the compiler must not take for impossible
ZERO   := -ftrivial-auto-var-init=zero -fno-aggressive-loop-optimizations
# names of the C library: the game's own, not the PC's
OWN    := $(foreach f,abs printf sprintf vsprintf memcpy memset strcmp strcpy strncpy rand sqrtf atanf main,-D$(f)=game_$(f))
GAME   := $(FLAGS) $(ZERO) -std=gnu89 -w -fno-builtin -Dlong="long long" -DKOFXI_PORT -I$(R)/include $(OWN)
PORT   := $(FLAGS) -O2 -D_GNU_SOURCE -D_FILE_OFFSET_BITS=64 -std=gnu11 -Wall -Wno-unused-function -Iinclude -I$(R)/include -Isrc -I$(BOTH) $(if $(DEV),-DKOFXI_DEV)
# Vans's languages, as he publishes them, inside the program (port/src/language.c)
PATCH  := $(wildcard $(R)/build/KOFXI_International_PS2.xdelta)
CSRC   := $(notdir $(wildcard $(R)/src/game/*.c $(R)/src/draft/*.c))
GOBJ   := $(patsubst $(R)/src/game/%.c,$(O)/game_%.o,$(wildcard $(R)/src/game/*.c)) $(patsubst $(R)/src/draft/%.c,$(O)/draft_%.o,$(wildcard $(R)/src/draft/*.c))
POBJ   := $(patsubst %.c,$(O)/port_%.o,$(sort $(notdir $(wildcard src/*.c $(BOTH)/*.c))))
.SECONDARY:
all: $(EXE)

# the console's memory goes first in the program, at its own address
$(O)/windows.ld: Makefile | $(O)
	$(CC) -m32 -Wl,--verbose 2>/dev/null | sed -e '1,/^=====/d' -e '/^=====/,$$d' -e 's/^  \.text  *__image_base__.*$$/  .ps2 0xF1000 : { *(.ps2) }\n  .text 0x2020000 :/' > $@

ifneq ($(UNITED),)
$(UNITED): FORCE
	$(MAKE) -C $(ARCADE)/port united DEV=$(DEV) SDL=$(abspath $(SDL)) VANS=$(abspath $(PATCH))
FORCE:
$(O)/port_window_win32.o: PORT += -DWITH_ARCADE -I$(ARCADE)/port/src
$(O)/icon.o: kofxi.rc $(BOTH)/release.h $(ARCADE)/port/res/kofxi.ico | $(O)
	i686-w64-mingw32-windres -I $(ARCADE)/port/res -I $(BOTH) -O coff $(if $(DEV),-DKOFXI_DEV) $< -o $@
ICON   := $(O)/icon.o
endif
$(EXE): $(if $(WIN),$(O)/windows.ld) $(UNITED) $(ICON) $(GOBJ) $(POBJ) $(R)/tools/portsyms.py
	cd $(R) && python3 tools/portsyms.py link build/rebuilt.elf $(patsubst $(R)/%,%,$(O)) "$(P)" $(NM) $(patsubst $(R)/%,%,$(GOBJ) $(POBJ))
	$(CC) -m32 -c -o $(O)/table.o $(O)/table.c
	$(CC) -m32 -o $@ $(GOBJ) $(POBJ) $(UNITED) $(UNITED:atomiswave.o=missing.ld) $(UNITED:atomiswave.o=gekko.a) $(ICON) $(O)/table.o $(O)/syms.ld -lm $(if $(WIN),,-pthread) $(LINK)
	$(if $(WIN),cd $(R) && python3 tools/portcheck.py $(patsubst $(R)/%,%,$@) || { rm -f $(patsubst $(R)/%,%,$@); false; })

$(B)/src/stamp: $(R)/tools/portprep.py calls.txt $(wildcard $(R)/src/game/*.c $(R)/src/draft/*.c)
	cd $(R) && python3 tools/portprep.py build/port/src
	touch $@
$(B)/src/%.c: $(B)/src/stamp ;

$(O)/port_gs.o: PORT += -O3
$(O)/port_language.o: PORT += $(if $(PATCH),-DWITH_PATCH='"$(PATCH)"')
$(O)/port_pads.o $(O)/port_card_sdl.o: PORT += -I$(SDL)/include
$(if $(WIN),$(O)/port_pads.o $(O)/port_card_sdl.o: $(SDL)/lib/libSDL3.a)
$(SDL)/lib/libSDL3.a:
	@echo "SDL is not built yet: make -C port sdl"; false
define compile
	$(CC) $(PORT) -S -o $(O)/port_$*.s $<
	python3 $(R)/tools/portsyms.py rename $(O)/port_$*.s
	$(CC) -m32 -c -o $@ $(O)/port_$*.s
endef
$(O)/port_%.o: src/%.c $(wildcard include/*.h src/*.h $(BOTH)/*.h) | $(O)
	$(compile)
$(O)/port_%.o: $(BOTH)/%.c $(wildcard include/*.h src/*.h $(BOTH)/*.h) | $(O)
	$(compile)
$(O)/%.o: $(B)/src/%.c $(wildcard $(R)/include/game/*.h) Makefile | $(O)
	$(CC) $(GAME) -S -o $(O)/$*.s $<
	python3 $(R)/tools/portsyms.py rename $(O)/$*.s
	$(CC) -m32 -c -o $@ $(O)/$*.s
	$(OBJCOPY) --wildcard --weaken-symbol='$(P)n_*' $@

$(O):
	mkdir -p $@
# HAVE_DINPUT_H: its own test fails without a reason in some MinGW, and DirectInput is what many arcade sticks need
sdl:
	test -d $(R)/build/sdl-src || git clone -q --depth 1 -b release-3.4.22 https://github.com/libsdl-org/SDL $(R)/build/sdl-src
	cd $(R)/build/sdl-src && { git apply --reverse --check ../../port/sdl.patch 2>/dev/null || git apply ../../port/sdl.patch; }     # see the patch
	cmake -S $(R)/build/sdl-src -B $(R)/build/sdl-obj -G Ninja -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=x86 \
	  -DCMAKE_C_COMPILER=i686-w64-mingw32-gcc -DCMAKE_CXX_COMPILER=i686-w64-mingw32-g++ -DCMAKE_RC_COMPILER=i686-w64-mingw32-windres \
	  -DCMAKE_BUILD_TYPE=MinSizeRel -DHAVE_DINPUT_H=1 -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF \
	  -DSDL_AUDIO=OFF -DSDL_OPENGL=OFF -DSDL_OPENGLES=OFF -DSDL_RENDER=OFF -DSDL_CAMERA=OFF -DSDL_SENSOR=OFF -DSDL_POWER=OFF \
	  -DSDL_DIALOG=OFF -DSDL_TRAY=OFF -DCMAKE_INSTALL_PREFIX=$(abspath $(R))/build/sdl-win32
	ninja -C $(R)/build/sdl-obj install
clean:
	rm -rf $(B)
.PHONY: all clean sdl FORCE
