SJASMPLUS ?= $(if $(wildcard ../mspacman/sjasmplus/build/sjasmplus),../mspacman/sjasmplus/build/sjasmplus,sjasmplus)
BIN := build/pacman.bin
ROMS := $(addprefix pacman/pacman.6,e f h j)

.PHONY: all verify clean
.DELETE_ON_ERROR:

all: $(BIN)

$(BIN): src/pacman.asm Makefile
	mkdir -p build
	$(SJASMPLUS) --raw=$@ --lst=build/pacman.lst $<

verify: $(BIN) $(ROMS)
	@set -e; test "$$(wc -c < $(BIN))" -eq 16384; \
	index=0; for rom in $(ROMS); do \
		dd if=$(BIN) bs=4096 skip=$$index count=1 2>/dev/null | cmp "$$rom" -; \
		echo "$$rom matches (4096 bytes)"; \
		index=$$((index+1)); \
	done

clean: lower-clean iigs-clean
	rm -f $(BIN) build/pacman.lst $(LIFT) $(C_BIN) build/c/sites build/c/two_players build/c/switches
	rm -f $(IDIOM) $(IDIOM_REF) $(IDIOM_PROBE) $(IDIOM_COV) build/idiom/arcade-board.o \
		build/idiom/test-bus.o build/idiom/records build/idiom/rollover

LIFT := build/lift/pacman-lift
LIFT_SRC := $(wildcard lift/*.c) lift/third_party/Z80/sources/Z80.c
SDL_CFLAGS ?= -I/usr/local/include
SDL_LIBS ?= -L/usr/local/lib -lSDL3 -Wl,-rpath,/usr/local/lib

.PHONY: lift lift-check
lift: $(BIN) $(LIFT)

$(LIFT): $(LIFT_SRC) lift/lift.h Makefile
	mkdir -p build/lift
	$(CC) -std=c11 -O2 -Wall -Wextra -DZ80_STATIC -DZ80_WITH_EXECUTE \
		-I lift/third_party/Z80/API -I lift/third_party/Zeta/API \
		$(SDL_CFLAGS) -o $@ $(LIFT_SRC) $(SDL_LIBS)

lift-check: lift
	$(LIFT) --check 600

.PHONY: record replay
record: lift verify
	mkdir -p corpus
	$(LIFT) --record corpus/attract --frames 4800
	$(LIFT) --record corpus/play1 --frames 4800 --play1

replay: lift
	@set -e; test -n "$(SESSIONS)"; for d in $(SESSIONS); do \
		echo "$$d"; $(LIFT) --replay "$$d"; \
	done

# Phase 2. Neither the C executable nor its replays link a Z80 core.
C_BIN := build/c/pacman-c
C_FLAGS := -std=c11 -O2 -Wall -Wextra -Ic
C_GAME := $(wildcard c/game/*.c)
C_HEADERS := $(wildcard c/*.h c/game/*.h)
C_SHARED := lift/input.c lift/video.c lift/audio.c lift/corpus.c
C_HOST := c/board.c c/corpus.c
C_SRCS := c/main.c c/devices.c $(C_HOST) $(C_GAME)
SESSIONS ?= $(sort $(patsubst %/frames,%,$(wildcard corpus/*/frames)))
Z80_FLAGS := -DZ80_STATIC -DZ80_WITH_EXECUTE -Ilift/third_party/Z80/API -Ilift/third_party/Zeta/API
Z80_CORE := lift/third_party/Z80/sources/Z80.c
Z80_TEST := lift/board.c lift/corpus.c $(Z80_CORE)
EXTRA := build/c/2p build/c/rack build/c/cocktail build/c/service

.PHONY: c c-check c-only-check c-sites c-extra c-fixtures c-stages
c: $(BIN) $(C_BIN)

build/c:
	mkdir -p $@

.PHONY: recordings
recordings: lift build/c/record-inputs
	python3 tests/recordings/restore.py

build/c/record-inputs: tests/recordings/record.c lift/lift.h $(Z80_TEST) Makefile | build/c
	$(CC) -std=c11 -O2 -Wall -Wextra -Ilift $(Z80_FLAGS) -o $@ $< $(Z80_TEST)

$(C_BIN): $(C_SRCS) $(C_HEADERS) $(C_SHARED) Makefile | build/c
	$(CC) $(C_FLAGS) $(SDL_CFLAGS) -o $@ $(C_SRCS) $(SDL_LIBS)

c-check c-only-check: c
	@set -e; test -n "$(SESSIONS)"; for d in $(SESSIONS); do \
		echo "$$d"; $(C_BIN) --c-only --replay "$$d"; \
	done
	$(C_BIN) --check 600

# Tests below this point explicitly use the Z80 as an independent oracle.
build/c/two_players: c/test/two_players.c lift/input.c lift/lift.h $(Z80_TEST) Makefile | build/c
	$(CC) -std=c11 -O2 -Wall -Wextra -Ilift $(Z80_FLAGS) $(SDL_CFLAGS) -o $@ $< $(Z80_TEST)

build/c/switches: c/test/switches.c lift/lift.h $(Z80_TEST) Makefile | build/c
	$(CC) -std=c11 -O2 -Wall -Wextra -Ilift $(Z80_FLAGS) -o $@ $< $(Z80_TEST)

c-fixtures: lift build/c/two_players build/c/switches
	build/c/two_players build/c/2p
	@set -e; for mode in rack cocktail service; do build/c/switches $$mode build/c/$$mode; done
	@set -e; for d in $(EXTRA); do $(LIFT) --replay "$$d"; done

c-extra: c c-fixtures
	@set -e; for d in $(EXTRA); do echo "$$d"; $(C_BIN) --replay "$$d"; done

build/c/sites: c/test/sites.c c/test/mixed.c $(C_HOST) $(C_GAME) $(C_HEADERS) lift/corpus.c $(Z80_CORE) Makefile | build/c
	$(CC) $(C_FLAGS) $(Z80_FLAGS) -DCHECK_SITES -DMIXED -o $@ \
		c/test/sites.c c/test/mixed.c $(C_HOST) $(C_GAME) $(Z80_CORE)

c-sites: $(BIN) build/c/sites
	python3 py/raise_z80/flow.py --sites >build/c/sites.txt
	build/c/sites <build/c/sites.txt

c-stages: verify c-fixtures
	python3 py/raise_z80/stages.py $(SESSIONS) $(EXTRA)
	diff -ru c/game build/c/raised

.PHONY: c-negative
c-negative: c
	python3 py/raise_z80/test_mismatches.py

# Phase 2.5. The game links only the idiomatic sources and SDL.
IDIOM := build/idiom/pacman-idiom
IDIOM_SRC := $(wildcard idiom/*.c)
IDIOM_HDR := $(wildcard idiom/*.h)
IDIOM_FLAGS := -std=c11 -O2 -Wall -Wextra -Wconversion -fno-strict-aliasing -Iidiom
IDIOM_REF := build/idiom/frame-reference
IDIOM_DATA := build/idiom/reference
IDIOM_PROBE := build/idiom/probe
IDIOM_GAME := $(filter-out idiom/audio.c idiom/board.c idiom/input.c idiom/video.c idiom/corpus.c idiom/main.c idiom/bus.c,$(IDIOM_SRC))
IDIOM_ORACLE := tests/idiom/arcade.c build/idiom/arcade-board.o c/corpus.c $(C_GAME)
IDIOM_DEPS := tests/idiom/arcade.h tests/idiom/probe.h $(C_HEADERS) lift/corpus.c Makefile

.PHONY: idiom idiom-check idiom-reference idiom-extra idiom-probe idiom-test
idiom: $(BIN) $(IDIOM)

build/idiom:
	mkdir -p $@

$(IDIOM): $(IDIOM_SRC) $(IDIOM_HDR) Makefile | build/idiom
	$(CC) $(IDIOM_FLAGS) $(SDL_CFLAGS) -o $@ $(IDIOM_SRC) $(SDL_LIBS)

# Observe switch reads and drawing progress in the test harness only.
build/idiom/arcade-board.o: c/board.c $(C_HEADERS) Makefile | build/idiom
	$(CC) $(C_FLAGS) -Dmem_read=phase2_read -Dmem_write=phase2_write -c -o $@ $<

$(IDIOM_REF): tests/idiom/reference.c $(IDIOM_ORACLE) $(IDIOM_DEPS) | build/idiom
	$(CC) $(C_FLAGS) -o $@ $< $(IDIOM_ORACLE)

idiom-reference: $(BIN) $(IDIOM_REF)
	mkdir -p $(IDIOM_DATA)
	@set -e; test -n "$(SESSIONS)"; for d in $(SESSIONS); do \
		$(IDIOM_REF) "$$d" "$(IDIOM_DATA)/$$(basename "$$d")"; \
	done

idiom-check: idiom idiom-reference
	@set -e; for d in $(SESSIONS); do \
		echo "$$d"; $(IDIOM) --replay "$(IDIOM_DATA)/$$(basename "$$d")"; \
	done
	$(IDIOM) --check 600

idiom-extra: idiom c-fixtures $(IDIOM_REF)
	mkdir -p $(IDIOM_DATA)
	@set -e; for d in $(EXTRA); do \
		ref="$(IDIOM_DATA)/$$(basename "$$d")"; \
		$(IDIOM_REF) "$$d" "$$ref"; $(IDIOM) --replay "$$ref"; \
	done

build/idiom/test-bus.o: idiom/bus.c $(IDIOM_HDR) Makefile | build/idiom
	$(CC) $(IDIOM_FLAGS) -Dboard_mem_write=commit_write -c -o $@ $<

IDIOM_TEST_SRC := c/test/mixed.c $(Z80_CORE) tests/idiom/probe.c tests/idiom/edges.c tests/idiom/candidate.c build/idiom/test-bus.o
$(IDIOM_PROBE): $(IDIOM_TEST_SRC) tests/idiom/points.def \
		$(IDIOM_ORACLE) $(IDIOM_DEPS) $(IDIOM_GAME) $(IDIOM_HDR) | build/idiom
	$(CC) $(C_FLAGS) $(Z80_FLAGS) -DCHECK_SITES -fno-strict-aliasing -DMIXED -o $@ \
		$(IDIOM_TEST_SRC) $(IDIOM_ORACLE) $(IDIOM_GAME)

idiom-probe: $(BIN) $(IDIOM_PROBE) c-fixtures
	$(IDIOM_PROBE) $(SESSIONS) $(EXTRA) >build/idiom/probe.log
	@tail -2 build/idiom/probe.log
	$(IDIOM_PROBE) --edges

idiom-test: verify idiom-check idiom-extra idiom-probe idiom-negative

.PHONY: idiom-cov
IDIOM_COV := build/idiom/pacman-idiom-cov
IDIOM_PROF := build/idiom/cov
LLVM_PROFDATA ?= $(shell xcrun --find llvm-profdata 2>/dev/null || echo llvm-profdata)
LLVM_COV ?= $(shell xcrun --find llvm-cov 2>/dev/null || echo llvm-cov)

$(IDIOM_COV): $(IDIOM_SRC) $(IDIOM_HDR) Makefile | build/idiom
	$(CC) $(IDIOM_FLAGS) $(SDL_CFLAGS) -fprofile-instr-generate -fcoverage-mapping \
		-o $@ $(IDIOM_SRC) $(SDL_LIBS)

idiom-cov: $(IDIOM_COV) idiom-reference idiom-extra
	mkdir -p $(IDIOM_PROF)
	@set -e; profiles=""; for d in $(SESSIONS) $(EXTRA); do \
		name=$$(basename "$$d"); file="$(IDIOM_PROF)/$$name.profraw"; \
		LLVM_PROFILE_FILE="$$file" $(IDIOM_COV) --replay "$(IDIOM_DATA)/$$name"; \
		profiles="$$profiles $$file"; \
	done; $(LLVM_PROFDATA) merge -sparse $$profiles -o $(IDIOM_PROF)/cov.profdata
	$(LLVM_COV) report $(IDIOM_COV) -instr-profile=$(IDIOM_PROF)/cov.profdata >$(IDIOM_PROF)/report.txt
	$(LLVM_COV) show $(IDIOM_COV) -instr-profile=$(IDIOM_PROF)/cov.profdata \
		-show-branches=count >$(IDIOM_PROF)/show.txt
	$(LLVM_COV) report $(IDIOM_COV) -instr-profile=$(IDIOM_PROF)/cov.profdata \
		$(filter-out idiom/ram.c,$(IDIOM_GAME)) idiom/game.h >$(IDIOM_PROF)/game.txt
	@cat $(IDIOM_PROF)/game.txt

.PHONY: idiom-negative
IDIOM_CORE := $(IDIOM_GAME) idiom/board.c idiom/bus.c idiom/corpus.c
build/idiom/records: tests/idiom/records.c $(IDIOM_CORE) $(IDIOM_HDR) Makefile | build/idiom
	$(CC) $(IDIOM_FLAGS) -o $@ $< $(IDIOM_CORE)

idiom-negative: build/idiom/records
	$<

# Compare the complete board counter cycle without keeping a second corpus.
.PHONY: idiom-long
build/idiom/rollover: tests/idiom/rollover.c lift/lift.h $(Z80_TEST) Makefile | build/idiom
	$(CC) -std=c11 -O2 -Wall -Wextra -Ilift $(Z80_FLAGS) -o $@ $< $(Z80_TEST)

idiom-long: idiom $(IDIOM_REF) $(IDIOM_PROBE) build/idiom/rollover
	python3 tests/idiom/rollover.py

include lower/Makefile
include iigs/Makefile
