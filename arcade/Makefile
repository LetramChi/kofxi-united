# KOF XI (Atomiswave) matching build.
#
# Inputs you provide (never committed): see README.md.
#   ROM        your ax3201p01.fmem1
#   FUNCTIONS  optional: an external functions table; by default our own census is used
#   SHC_DIR    folder with shc.exe, asmsh.exe and lnk.exe (Katana R2.00J, SHC 5.1 R13)
#   SDK_LIBS   folder with Katana R2.00J's libraries
#   WIBO       path to wibo on Linux/macOS; leave empty on Windows
# `make sdk SETUP1=path/to/_SETUP.1` extracts both from the SDK installer into build/katana and
# then SHC_DIR and SDK_LIBS can be left out.
ROM       ?= rom/ax3201p01.fmem1
# the Atomiswave part: library sources, tables of KOF XI and the tools to read Hitachi's objects
AWSDK     ?= atomiswave
FUNCTIONS ?= $(B)/census.tsv
SHC_DIR   ?= $(if $(wildcard build/katana/bin/shc.exe),$(abspath build/katana/bin))
WIBO      ?=
PYTHON    ?= python3 -I
SHA1      := $(shell cat config/kofxi.sha1)
SPLIT     ?=            # --whole for a single block
B         := build


all: check units linkplan

# your kofxi.zip in rom/ is enough
rom/ax3201p01.fmem1:
	@test -f rom/kofxi.zip || (echo "put your kofxi.zip (or its ax3201p01.fmem1) in rom/"; exit 1)
	$(PYTHON) tools/getrom.py rom/kofxi.zip $@

$(B)/kofxi.bin: $(ROM)
	@mkdir -p $(B)
	$(PYTHON) $(AWSDK)/tools/awrom.py decrypt $(ROM) --key 0xD3 -o $@
	@echo "$(SHA1)  $@" | sha1sum -c -

$(B)/census.tsv: $(B)/kofxi.bin tools/census.py tools/sh4.py
	$(PYTHON) tools/census.py $< $(AWSDK) --out $@

$(B)/units.tsv: $(B)/census.tsv tools/units.py
	$(PYTHON) tools/units.py $(B)/kofxi.bin $(AWSDK) $< --out $@

census: $(B)/census.tsv
units: $(B)/units.tsv

$(B)/regions.tsv: $(B)/kofxi.bin $(FUNCTIONS)
	$(PYTHON) tools/regionmap.py $< $(AWSDK) $(FUNCTIONS) --out $@

layout: $(B)/kofxi.bin
	$(PYTHON) tools/layout.py $< $(AWSDK)

split: $(B)/regions.tsv layout
	$(PYTHON) tools/split.py $(B)/kofxi.bin $(B)/regions.tsv $(B) $(SPLIT)

check: split
	$(PYTHON) tools/fakelink.py $(B) $(SHA1)

# Real build with Hitachi's tools: assemble every block, link, compare. The tools take Windows
# paths, so they run inside build/ with backslashes (asmsh reads a / as an option).
TOOL = $(WIBO) $(abspath $(SHC_DIR))
export SHC_LIB = $(abspath $(SHC_DIR))

link: split
	@test -n "$(SHC_DIR)" || (echo "set SHC_DIR to the folder with asmsh.exe and lnk.exe"; exit 1)
	@mkdir -p $(B)/obj
	@cd $(B)/asm && for f in *.src; do n=$${f%.src}; \
	  $(TOOL)/asmsh.exe $$f -cpu=sh4 -endian=little -object=..\\obj\\$$n.obj > ../obj/$$n.log 2>&1 \
	    || { cat ../obj/$$n.log; exit 1; }; done
	cd $(B) && $(TOOL)/lnk.exe -subcommand=kofxi.sub > lnk.log 2>&1 || { cat lnk.log; exit 1; }
	$(PYTHON) tools/elfimage.py $(B)/kofxi.abs $(B)/kofxi_built.bin $(SHA1) 8C132820

# Stage 4: Sega's modules from their libraries.
SDK_LIBS  ?= $(if $(wildcard build/katana/lib),$(abspath build/katana/lib))
# Katana R10.1's Hitachi libraries (C:\katana\Lib): some of KOF XI's Sega modules are only there.
SDK_R10   ?= $(if $(wildcard build/katana_r10/lib),$(abspath build/katana_r10/lib))

# The Atomiswave libraries: their sources compiled here (SHC_SYSINC: the SDK's headers).
SHC_SYSINC ?= $(abspath $(B)/katana/inc)
awobjs: $(B)/kofxi.bin
	SHC_DIR=$(abspath $(SHC_DIR)) SHC_SYSINC=$(SHC_SYSINC) WIBO=$(WIBO) $(PYTHON) tools/awobjs.py $< $(AWSDK) $(B)

# Stage 5: SNK's code in C (src/game). A file goes into the link only once all of it matches.
gameobjs: $(B)/kofxi.bin
	SHC_DIR=$(abspath $(SHC_DIR)) SHC_SYSINC=$(SHC_SYSINC) WIBO=$(WIBO) $(PYTHON) tools/gameobjs.py $< $(AWSDK) $(B)

# The start-up (src/boot, assembly in the original too) and Sega's modules of another build
bootobjs: $(B)/kofxi.bin
	SHC_DIR=$(abspath $(SHC_DIR)) WIBO=$(WIBO) $(PYTHON) tools/bootobjs.py $< $(AWSDK) $(B) $(SDK_LIBS)

# Katana R10.1's modules in the program, by atomiswave/tools/modscan.py (the same scan as R2.00J's list)
$(B)/modules_r10.tsv: $(B)/kofxi.bin
	$(PYTHON) $(AWSDK)/tools/modscan.py $< $(SDK_R10) --base 0x8C010000 -o $@ > /dev/null

linkplan: $(B)/kofxi.bin layout $(if $(SDK_LIBS),awobjs gameobjs bootobjs) $(if $(SDK_R10),$(B)/modules_r10.tsv)
	$(PYTHON) tools/linkplan.py $(B)/kofxi.bin $(AWSDK) $(B) --sha1 $(SHA1) $(if $(SDK_LIBS),--libs $(SDK_LIBS) --awsdk $(AWSDK) --aw $(B)/aw_placed.tsv --aw $(B)/game_placed.tsv --aw $(B)/boot_placed.tsv $(if $(SDK_R10),--libs-r10 $(SDK_R10) --modules-r10 $(B)/modules_r10.tsv))

link-sdk: linkplan
	@test -n "$(SHC_DIR)" || (echo "set SHC_DIR to the folder with asmsh.exe and lnk.exe"; exit 1)
	@test -n "$(SDK_LIBS)" || (echo "set SDK_LIBS to the folder with Katana R2.00J's libraries"; exit 1)
	@mkdir -p $(B)/obj_sdk $(B)/sdk
	@for l in $$(grep -o '^input sdk.[^(]*' $(B)/kofxi_sdk.sub | sort -u | sed 's|input sdk.||'); do \
	  cp "$(SDK_LIBS)/$$l" $(B)/sdk/ 2>/dev/null || cp "$(SDK_R10)/$$l" $(B)/sdk/ 2>/dev/null \
	    || cp "$(SHC_DIR)/$$l" $(B)/sdk/ || exit 1; done
	@cd $(B)/asm_sdk && for f in *.src; do [ -e $$f ] || continue; n=$${f%.src}; \
	  $(TOOL)/asmsh.exe $$f -cpu=sh4 -endian=little -object=..\\obj_sdk\\$$n.obj > ../obj_sdk/$$n.log 2>&1 \
	    || { cat ../obj_sdk/$$n.log; exit 1; }; done
	cd $(B) && $(TOOL)/lnk.exe -subcommand=kofxi_sdk.sub > lnk_sdk.log 2>&1 || { cat lnk_sdk.log; exit 1; }
	$(PYTHON) tools/elfimage.py $(B)/kofxi_sdk.abs $(B)/kofxi_sdk_built.bin $(SHA1) 8C132820

# the program back into the cartridge's first ROM, encrypted: the same as the original
rom: link-sdk
	$(PYTHON) tools/mkrom.py $(AWSDK) $(ROM) $(B)/kofxi_sdk_built.bin $(B)/ax3201p01.fmem1

# a changed program: make mod DEFINES=SIGNATURE FILES=src/game/credit.c
DEFINES ?= SIGNATURE
FILES   ?= src/game/credit.c
mod: link-sdk
	SHC_DIR=$(abspath $(SHC_DIR)) SHC_SYSINC=$(SHC_SYSINC) WIBO=$(WIBO) $(PYTHON) tools/modrom.py $(B)/kofxi.bin $(AWSDK) $(B) $(ROM) $(B)/mod.fmem1 $(DEFINES) $(FILES)

# The Katana R2.00J installer is 16-bit and does not run on 64-bit Windows: take what the build
# needs straight out of its _SETUP.1 (Group127: SHC 5.1 Release 13 and its tools; Group3: the
# libraries KOF XI was linked with; Group2: the headers). Lower-case names, as the Makefile uses.
SETUP1 ?=
sdk:
	@test -n "$(SETUP1)" || (echo "set SETUP1 to the installer's _SETUP.1"; exit 1)
	$(PYTHON) tools/is3extract.py $(SETUP1) extract $(B)/katana/raw 'Group127/*'
	$(PYTHON) tools/is3extract.py $(SETUP1) extract $(B)/katana/raw 'Group3/*'
	$(PYTHON) tools/is3extract.py $(SETUP1) extract $(B)/katana/raw 'Group2/*'
	@mkdir -p $(B)/katana/bin $(B)/katana/lib
	@for f in $(B)/katana/raw/Group127/*; do cp "$$f" $(B)/katana/bin/$$(basename "$$f" | tr A-Z a-z); done
	@cp $(B)/katana/raw/Group3/* $(B)/katana/lib/
	@rm -rf $(B)/katana/inc && cp -r $(B)/katana/raw/Group2 $(B)/katana/inc
	@strings $(B)/katana/bin/shc.exe | grep -m1 "Compiler Ver"

# Katana R10.1: the Lib folder of an installed SDK (C:\katana\Lib), zipped. Only its Hitachi
# libraries are kept (not Gnu/ or Mwerks/), renamed r10_NAME so they never shadow R2.00J's.
R10ZIP ?=
sdk-r10:
	@test -n "$(R10ZIP)" || (echo "set R10ZIP to a zip of C:\katana\Lib"; exit 1)
	@rm -rf $(B)/katana_r10 && mkdir -p $(B)/katana_r10/raw $(B)/katana_r10/lib
	cd $(B)/katana_r10/raw && unzip -q "$(abspath $(R10ZIP))"
	@for f in $$(find $(B)/katana_r10/raw -iname '*.lib' -o -iname '*.obj' | grep -iv '/gnu/\|/mwerks/\|/audio64/'); do \
	  cp "$$f" $(B)/katana_r10/lib/r10_$$(basename "$$f" | tr A-Z a-z); done
	@ls $(B)/katana_r10/lib | wc -l

clean:
	rm -rf $(B)

.PHONY: all census units layout split check link awobjs gameobjs bootobjs linkplan link-sdk sdk sdk-r10 clean
