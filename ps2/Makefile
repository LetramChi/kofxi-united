# KOF XI (PlayStation 2, Japan, SLPS-25660) matching build.
#
# Inputs you provide (never committed): see README.md.
#   DISC     your disc image (.iso or .chd) or the executable SLPS_256.60 already out of it
# Tools (tools/setup.py downloads them into tools/, which git ignores): binutils for the R5900, wibo, mwccps2.
DISC   ?=
PYTHON ?= python3 -I
B      := build
ELF    := $(B)/SLPS_256.60
# where the code ends and the constants and data begin (docs/executable.md)
DATA_START := 0x358400

all: rebuild

setup:
	$(PYTHON) tools/setup.py

# Stage 0: the executable out of your disc, checked against config/SLPS_256.60.md5
$(ELF):
	@test -n "$(DISC)" || (echo "make DISC=<your .iso, .chd or SLPS_256.60>"; exit 1)
	$(PYTHON) tools/extract.py "$(DISC)" -o $@

extract: $(ELF)

info: $(ELF)
	$(PYTHON) tools/elfinfo.py $(ELF)
	$(PYTHON) tools/compiler_id.py $(ELF)

# Stage 1: the cut. config/splat.yaml is written once from the executable (then kept and edited by hand)
config/splat.yaml:
	$(MAKE) $(ELF)
	$(PYTHON) tools/mkconfig.py $(ELF) -o $@ --data-start $(DATA_START) --subalign 16

# the census: every function the code reaches, named or not (build/census.tsv), for splat (build/census_syms.txt)
census: $(ELF)
	$(PYTHON) tools/census.py $(ELF) --text 0x100000 $(DATA_START) --out $(B)/census.tsv --splat $(B)/census_syms.txt

split: $(ELF) config/splat.yaml config/symbol_addrs.txt census
	rm -rf $(B)/asm assets
	python3 -m splat split config/splat.yaml

rebuild: split
	$(PYTHON) tools/build.py

clean:
	rm -rf $(B)/asm $(B)/assets assets $(B)/rebuilt.* $(B)/*.ld $(B)/undefined_*.txt

# which builds of mwccps2 give SNK's code of src/check/compiler_check.c
compiler-check: $(ELF)
	$(PYTHON) tools/fmatch.py src/check/compiler_check.c

.PHONY: all setup extract info census split rebuild clean compiler-check
