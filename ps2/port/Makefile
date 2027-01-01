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
          $(SDL)/lib/libSDL3.a -ldinput8 -lole32 -loleaut32 -limm32 -lversion -luuid -ladvapi32 -lsetupapi -lshell32 -luser32 -lgdi32 -lwinmm -lmsimg32 -lws2_32 -lstdc++ -lpthread
# both versions in one program: the arcade's is beside this folder (ARCADE= without it)
ARCADE ?= $(patsubst %/port/Makefile,%,$(wildcard $(R)/../arcade/port/Makefile))
ifneq ($(ARCADE),)
EXE    := $(O)/kofxi$(if $(DEV),-dev).exe
UNITED := $(ARCADE)/build/port-united$(if $(DEV),-dev)/atomiswave.o
endif
else
CC     := gcc
NM     := nm
OBJCOPY := objcopy
O      := $(B)/linux
P      :=
EXE    := $(O)/kofxi-ps2
LINK   := -no-pie -Wl,-Ttext-segment=0x40000000 -lpthread
# LINUX=1: with a window, sound, gamepads and the arcade version, for who plays. Without it, the one for the tests
ifdef LINUX
SDL    := $(R)/build/sdl-linux32
TLS    := $(R)/build/tls-linux32
O      := $(B)/linux-sdl$(if $(DEV),-dev)
EXE    := $(O)/kofxi-united
ARCADE := $(patsubst %/port/Makefile,%,$(wildcard $(R)/../arcade/port/Makefile))
UNITED := $(ARCADE)/build/port-united-linux$(if $(DEV),-dev)/atomiswave.o
LINK   += -Wl,-z,noexecstack -static-libgcc -static-libstdc++ -s $(SDL)/lib/libSDL3.a $(TLS)/lib/libmbedtls.a $(TLS)/lib/libmbedx509.a $(TLS)/lib/libmbedcrypto.a \
          -Wl,-Bstatic -lstdc++ -Wl,-Bdynamic -ldl -lm
endif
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
PORT   := $(FLAGS) -O2 -D_GNU_SOURCE -D_FILE_OFFSET_BITS=64 -std=gnu11 -Wall -Wno-unused-function -Iinclude -I$(R)/include -Isrc -I$(BOTH) $(if $(DEV),-DKOFXI_DEV) $(if $(LINUX),-DWITH_SDL)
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
	$(MAKE) -C $(ARCADE)/port united$(if $(LINUX),-linux) DEV=$(DEV) SDL=$(abspath $(SDL)) VANS=$(abspath $(PATCH))
FORCE:
ifdef LINUX
$(O)/port_window_sdl.o: PORT += -I$(ARCADE)/port/src
$(O)/port_window_sdl.o $(O)/port_desk.o: PORT += -I$(SDL)/include
# the library's own structures: not laid out as the console's
$(O)/port_secure.o: PORT := $(filter-out -malign-double,$(PORT)) -DWITH_TLS -DMBEDTLS_THREADING_C -DMBEDTLS_THREADING_PTHREAD -I$(TLS)/include
else
$(O)/port_window_win32.o: PORT += -DWITH_ARCADE -I$(ARCADE)/port/src
$(O)/icon.o: kofxi.rc $(BOTH)/release.h $(ARCADE)/port/res/kofxi.ico | $(O)
	i686-w64-mingw32-windres -I $(ARCADE)/port/res -I $(BOTH) -O coff $(if $(DEV),-DKOFXI_DEV) $< -o $@
ICON   := $(O)/icon.o
endif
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
$(O)/port_older.o: src/older.c | $(O)
	$(CC) -m32 -O2 $(if $(LINUX),-DWITH_SDL) -D_FILE_OFFSET_BITS=64 -fno-pic -fno-builtin -c -o $@ $<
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
	cd $(R)/build/sdl-src && git checkout -q . && git apply ../../port/sdl.patch     # see the patch
	cmake -S $(R)/build/sdl-src -B $(R)/build/sdl-obj -G Ninja -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=x86 \
	  -DCMAKE_C_COMPILER=i686-w64-mingw32-gcc -DCMAKE_CXX_COMPILER=i686-w64-mingw32-g++ -DCMAKE_RC_COMPILER=i686-w64-mingw32-windres \
	  -DCMAKE_BUILD_TYPE=MinSizeRel -DHAVE_DINPUT_H=1 -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF \
	  -DSDL_AUDIO=OFF -DSDL_OPENGL=OFF -DSDL_OPENGLES=OFF -DSDL_RENDER=OFF -DSDL_CAMERA=OFF -DSDL_SENSOR=OFF -DSDL_POWER=OFF \
	  -DSDL_DIALOG=OFF -DSDL_TRAY=OFF -DCMAKE_INSTALL_PREFIX=$(abspath $(R))/build/sdl-win32
	ninja -C $(R)/build/sdl-obj install
# for Linux, of 32 bits as the program. The headers of what it opens as it runs: docs/linux.md
sdl-linux:
	test -d $(R)/build/sdl-src || git clone -q --depth 1 -b release-3.4.22 https://github.com/libsdl-org/SDL $(R)/build/sdl-src
	cd $(R)/build/sdl-src && git checkout -q . && git apply ../../port/sdl.patch     # see the patch
	PKG_CONFIG_LIBDIR=/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig cmake -S $(R)/build/sdl-src -B $(R)/build/sdl-obj-linux -G Ninja -DCMAKE_BUILD_TYPE=MinSizeRel \
	  -DCMAKE_C_FLAGS=-m32 -DCMAKE_CXX_FLAGS=-m32 -DCMAKE_SYSTEM_PROCESSOR=i686 -DCMAKE_LIBRARY_ARCHITECTURE=i386-linux-gnu -DCMAKE_PREFIX_PATH=/usr/lib/i386-linux-gnu \
	  -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TESTS=OFF -DSDL_TEST_LIBRARY=OFF -DSDL_EXAMPLES=OFF -DSDL_OPENGL=OFF -DSDL_OPENGLES=OFF -DSDL_RENDER=OFF -DSDL_CAMERA=OFF -DSDL_SENSOR=OFF \
	  -DSDL_POWER=OFF -DSDL_DIALOG=OFF -DSDL_TRAY=OFF -DSDL_HAPTIC=OFF -DSDL_KMSDRM=OFF -DSDL_JACK=OFF -DSDL_SNDIO=OFF -DSDL_HIDAPI_LIBUSB=OFF -DSDL_LIBURING=OFF \
	  -DCMAKE_INSTALL_PREFIX=$(abspath $(R))/build/sdl-linux32
	ninja -C $(R)/build/sdl-obj-linux install
# Mbed TLS, for the rooms by internet and the new versions
MBED   := mbedtls-3.6.5
tls-linux:
	test -d $(R)/build/tls-src || { mkdir -p $(R)/build/tls-src && curl -sL https://github.com/Mbed-TLS/mbedtls/releases/download/$(MBED)/$(MBED).tar.bz2 -o $(R)/build/tls.tar.bz2 && \
	  echo "4a11f1777bb95bf4ad96721cac945a26e04bf19f57d905f241fe77ebeddf46d8  $(R)/build/tls.tar.bz2" | sha256sum -c && tar xjf $(R)/build/tls.tar.bz2 --strip-components=1 -C $(R)/build/tls-src; }
	cmake -S $(R)/build/tls-src -B $(R)/build/tls-obj -G Ninja -DCMAKE_BUILD_TYPE=MinSizeRel "-DCMAKE_C_FLAGS=-m32 -ffile-prefix-map=$(abspath $(R))/= -DMBEDTLS_THREADING_C -DMBEDTLS_THREADING_PTHREAD" -DENABLE_PROGRAMS=OFF \
	  -DENABLE_TESTING=OFF -DCMAKE_INSTALL_PREFIX=$(abspath $(R))/build/tls-linux32
	ninja -C $(R)/build/tls-obj install
clean:
	rm -rf $(B)
.PHONY: all clean sdl sdl-linux tls-linux FORCE
