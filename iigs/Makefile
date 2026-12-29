# Pac-Man IIgs. All assembly, listings and disk writes stay in build/.
CP2 ?= $(HOME)/src/cp2_1.0.5_osx-x64_sc/cp2
GSSQUARED ?= $(HOME)/src/gssquared/build/GSSquared
GS2_PY ?= $(HOME)/src/gssquared/clients/python/src
DWEBP ?= dwebp
GSOS_PROD ?= 1
IIGS := build/iigs$(if $(filter 0,$(GSOS_PROD)),/profile)
GFX := build/gfx
SYS16 := $(IIGS)/gsos/PACMAN.SYS16
PAC_DISK := $(IIGS)/PacMan.2mg
GFX_PRODUCTS := $(addprefix $(GFX)/,assets.bin tiles6.bin sprites14x12.bin palette.bin palette_data.s compiled_sprites.s)
IIGS_SOURCES := $(wildcard iigs/*.s) py/iigs/assemble.py py/iigs/omf_fix_align.py \
	$(LOWER_BIN) $(BIN) $(MERLIN32) $(GFX)/assets.bin $(GFX)/title.bin $(GFX)/wave_data.s iigs/Makefile
IIGS_ASM = python3 py/iigs/assemble.py $(1) "$(MERLIN32)" "$(MERLIN_LIB)" $(if $(filter 0,$(GSOS_PROD)),--profile)

.PHONY: iigs iigs-lower gfx iigs-lower-gsos iigs-gsos-prod iigs-run iigs-force
$(IIGS) $(GFX):
	mkdir -p $@

# Both generators write multiple files. Also rebuild after a partial clean
# on the Apple-supplied make, which predates grouped targets.
ifneq ($(filter-out $(wildcard $(GFX_PRODUCTS)),$(GFX_PRODUCTS)),)
$(GFX)/assets.bin: iigs-force
endif
ifeq ($(wildcard $(IIGS)/lower_game.bin),)
$(IIGS)/lower_host.bin: iigs-force
endif

$(GFX)/assets.bin: assets/tiles_6x6_clean.ppm assets/sprites_14x12_clean.ppm assets/death_poses.txt \
	pacman/82s123.7f pacman/82s126.4a $(BIN) py/iigs/graphics.py \
	py/iigs/sheets.py py/iigs/blit_emit.py | $(GFX)
	python3 py/iigs/graphics.py

$(GFX)/wave_data.s: pacman/82s126.1m py/iigs/gen_wave_data.py | $(GFX)
	python3 py/iigs/gen_wave_data.py --prom $< -o $@

$(GFX)/title: iigs/title.cpp iigs/Makefile | $(GFX)
	$(CXX) -std=c++17 -O2 -Wall -Wextra -o $@ $<

$(GFX)/title.shr: pac_marquee.webp $(GFX)/title
	"$(DWEBP)" -quiet -ppm $< -o - | $(GFX)/title $@

$(GFX)/title.bin: $(GFX)/title.shr py/iigs/pack_title.py
	python3 py/iigs/pack_title.py $< $@

gfx: $(GFX)/assets.bin $(GFX)/title.bin

$(IIGS)/lower_host.bin: $(IIGS_SOURCES) | $(IIGS)
	$(call IIGS_ASM,static)

$(SYS16): $(IIGS_SOURCES) | $(IIGS)
	$(call IIGS_ASM,gsos)

$(PAC_DISK): $(SYS16) assets/template.2mg
	cp assets/template.2mg $(IIGS)/assembling.2mg
	"$(CP2)" rename $(IIGS)/assembling.2mg / PACMAN
	cd $(IIGS)/gsos && "$(CP2)" add --strip-paths --no-strip-ext ../assembling.2mg PACMAN.SYS16
	"$(CP2)" set-attr $(IIGS)/assembling.2mg type=0xb3,aux=0x0000 PACMAN.SYS16
	mv $(IIGS)/assembling.2mg $@

iigs-lower: $(IIGS)/lower_host.bin
iigs-lower-gsos: $(PAC_DISK)
iigs-gsos-prod:
	$(MAKE) iigs-lower-gsos GSOS_PROD=1

iigs: iigs-lower iigs-lower-gsos

iigs-run: iigs-lower-gsos
	"$(GSSQUARED)" -p 5 -ds7d1="$(abspath $(PAC_DISK))"

LOWER_IIGS_FRAMES ?= 600
LOWER_IIGS_SESSIONS ?= $(LOWER_REFS)
IIGS_PROFILE_ARGS ?=
IIGS_JOYSTICK_ARGS ?=
GS2_PYTHON = PYTHONPATH="$(GS2_PY)" IIGS_BUILD="$(abspath $(IIGS))" python3 -u
GS2_RUN = $(GS2_PYTHON) py/iigs/gs2.py --gs2 "$(GSSQUARED)"

.PHONY: lower-iigs-check iigs-lower-demo iigs-check iigs-irq-check iigs-long iigs-timing iigs-profile iigs-title iigs-controls iigs-joystick iigs-handoff iigs-clean
# Full emulator, with per-frame debug stops and Ensoniq state checks.
lower-iigs-check: iigs-lower lower-references
	$(GS2_RUN) --frames $(LOWER_IIGS_FRAMES) $(LOWER_IIGS_SESSIONS)

iigs-lower-demo: iigs-lower
	$(GS2_RUN) --play

# Native-speed batch replay with the same host and game binaries.
$(IIGS)/testbus.so: tests/iigs/mmu.cpp $(LOWER_CORE) | $(IIGS)
	$(CXX) $(LOWER_CPPFLAGS) -fPIC -shared -o $@ $^

iigs-check: iigs-lower lower-references $(IIGS)/testbus.so
	python3 py/iigs/blit_emit.py
	$(GS2_PYTHON) tests/iigs/replay.py $(LOWER_IIGS_SESSIONS)

iigs-irq-check: iigs-lower lower-references $(IIGS)/testbus.so
	$(GS2_PYTHON) tests/iigs/replay.py --irqs $(LOWER_IIGS_SESSIONS)

iigs-long: iigs-lower verify $(IDIOM_REF) build/idiom/rollover $(IIGS)/testbus.so
	$(GS2_PYTHON) tests/iigs/rollover.py

iigs-timing: iigs
	$(GS2_PYTHON) py/iigs/profile.py --gs2 "$(GSSQUARED)" $(IIGS_PROFILE_ARGS)

iigs-profile:
	$(MAKE) iigs-timing GSOS_PROD=0

iigs-title: iigs
	$(GS2_PYTHON) tests/iigs/title.py --gs2 "$(GSSQUARED)"

iigs-controls: iigs-lower-gsos
	$(GS2_PYTHON) tests/iigs/controls.py --gs2 "$(GSSQUARED)"

iigs-joystick: iigs-lower-gsos
	$(GS2_PYTHON) tests/iigs/joystick.py --gs2 "$(GSSQUARED)" $(IIGS_JOYSTICK_ARGS)

iigs-handoff: iigs-lower lower-references
	$(GS2_PYTHON) tests/iigs/handoff.py --gs2 "$(GSSQUARED)"

iigs-clean:
	rm -f $(GFX_PRODUCTS) $(GFX)/wave_data.s $(GFX)/title $(GFX)/title.shr $(GFX)/title.bin
	rm -f $(foreach d,build/iigs build/iigs/profile,$(addprefix $(d)/,lower_game.bin lower_host.bin gsos/PACMAN.SYS16 PacMan.2mg assembling.2mg testbus.so))
