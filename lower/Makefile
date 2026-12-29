# Phase 3. Host and mixed replay harness. Include from the project root.
GS2_SRC ?= $(HOME)/src/gssquared/src
MERLIN32 ?= $(HOME)/src/Merlin32_v1.2_b2/MacOs/Merlin32
MERLIN_LIB ?= $(HOME)/src/Merlin32_v1.2_b2/Library
LB := build/lower
LOWER := $(LB)/pacman-lower
LOWER_ONLY := $(LB)/pacman-lower-only
LOWER_BIN := $(LB)/lower.bin
LOWER_LOGIC := $(filter-out idiom/ram.c,$(IDIOM_GAME))
LOWER_CFLAGS := $(IDIOM_FLAGS) -O3 -Ilower/host -I$(LB) $(SDL_CFLAGS)
LOWER_CPPFLAGS := -std=c++17 -O3 -w -DGS2_FETCH_CACHE_MODE=1 -Ilower/host/shim -I$(GS2_SRC) -Ilower/host $(SDL_CFLAGS)
LOWER_DEPS := $(IDIOM_HDR) $(wildcard lower/host/*.h) lower/Makefile
LOWER_CORE := $(LB)/cpu65.o $(LB)/gs2cpu.o
LOWER_CABINET := $(addprefix $(LB)/,board.o bus.o corpus.o ram.o input.o video.o audio.o cabinet.o)
LOWER_MIXED := $(patsubst idiom/%.c,$(LB)/c/%.o,$(LOWER_LOGIC))
LOWER_HOST := $(addprefix $(LB)/,main.o bridge.o selftest.o)
LOWER_REFS := $(addprefix $(IDIOM_DATA)/,$(notdir $(SESSIONS) $(EXTRA)))

.PHONY: lower lower-selftest
lower: $(BIN) $(LOWER) $(LOWER_BIN)
lower-selftest: lower
	$(LOWER) --selftest

$(LB):
	mkdir -p $@

$(LB)/generated: py/lower/generate.py lower/entries.txt $(LOWER_LOGIC) $(IDIOM_HDR) lower/Makefile | $(LB)
	python3 py/lower/generate.py
	touch $@

$(LOWER_BIN): $(wildcard lower/*.s) $(LB)/generated idiom/ram.c py/lower/assemble.py $(MERLIN32)
	python3 py/lower/assemble.py "$(MERLIN32)" "$(MERLIN_LIB)"

$(LB)/cpu65.o: lower/host/cpu65.cpp lower/host/l65.h lower/host/shim/NClock.hpp lower/Makefile | $(LB)
	$(CXX) $(LOWER_CPPFLAGS) -MMD -MP -c -o $@ $<

$(LB)/gs2cpu.o: $(GS2_SRC)/cpu.cpp lower/host/shim/NClock.hpp lower/Makefile | $(LB)
	$(CXX) $(LOWER_CPPFLAGS) -MMD -MP -c -o $@ $<

-include $(LOWER_CORE:.o=.d)

$(LB)/cabinet.o: idiom/main.c $(LOWER_DEPS) | $(LB)
	sed -e 's/pacman-idiom/pacman-lower/g' -e 's/idiom-check/lower-check/g' -e 's@build/idiom/check-corpus@build/lower/check-corpus@g' -e 's@corpus/idiom@corpus/lower@g' $< >$(LB)/cabinet.c
	$(CC) $(LOWER_CFLAGS) -Dmain=cabinet_main -c -o $@ $(LB)/cabinet.c

$(LB)/%.o: idiom/%.c $(LOWER_DEPS) | $(LB)
	$(CC) $(LOWER_CFLAGS) -c -o $@ $<

$(LOWER_HOST): $(LB)/%.o: lower/host/%.c $(LOWER_DEPS) $(LB)/generated
	$(CC) $(LOWER_CFLAGS) -c -o $@ $<

$(LOWER_MIXED): $(LB)/c/%.o: $(LB)/generated $(LOWER_DEPS)
	$(CC) $(LOWER_CFLAGS) -c -o $@ $(LB)/c/$*.c

$(LOWER): $(LOWER_CORE) $(LOWER_CABINET) $(LOWER_HOST) $(LOWER_MIXED)
	$(CXX) -o $@ $^ $(SDL_LIBS)

.PHONY: lower-only lower-references lower-check lower-only-check lower-stages

LOWER_STANDALONE := $(addprefix $(LB)/only/,main.o bridge.o only.o)
$(LOWER_STANDALONE): $(LB)/only/%.o: lower/host/%.c $(LOWER_DEPS) $(LB)/generated
	mkdir -p $(LB)/only
	$(CC) $(LOWER_CFLAGS) -DLOWER_ONLY -c -o $@ $<

$(LOWER_ONLY): $(LOWER_CORE) $(LOWER_CABINET) $(LOWER_STANDALONE) $(LB)/selftest.o
	$(CXX) -o $@ $^ $(SDL_LIBS)

lower-only: $(BIN) $(LOWER_BIN) $(LOWER_ONLY)

lower-references: verify idiom-reference $(IDIOM_REF) c-fixtures
	@set -e; for d in $(EXTRA); do \
		$(IDIOM_REF) "$$d" "$(IDIOM_DATA)/$$(basename "$$d")"; \
	done

lower-check: lower-selftest lower-references
	$(LOWER) --audit --batch $(LOWER_REFS)

lower-only-check: lower-only lower-references
	$(LOWER_ONLY) --selftest
	$(LOWER_ONLY) --frame-log $(LB)/frames.tsv --batch $(LOWER_REFS)
	$(LOWER_ONLY) --check 600

lower-stages: lower-selftest lower-references
	python3 py/lower/stages.py $(LOWER_REFS)

# Only test executables below this point link the arcade reference, or
# call individual game entries from the host outside game_tick.
LOWER_TEST_OBJS := $(LOWER_CORE) $(LB)/only/bridge.o $(LB)/test_api.o
LOWER_CXXLIBS ?= $(if $(filter Darwin,$(shell uname -s)),-lc++,-lstdc++)
$(LB)/test_api.o: $(LB)/generated $(LOWER_DEPS)
	$(CC) $(LOWER_CFLAGS) -c -o $@ $(LB)/test_api.c

$(LB)/records: tests/lower/runner.c tests/idiom/records.c $(LOWER_TEST_OBJS) \
		$(LB)/board.o $(LB)/bus.o $(LB)/corpus.o $(LB)/ram.o
	$(CC) $(LOWER_CFLAGS) -o $@ $< $(filter %.o,$^) $(LOWER_CXXLIBS)

LOWER_PROBE_SRC := c/test/mixed.c $(Z80_CORE) tests/lower/runner.c tests/idiom/edges.c \
	tests/idiom/candidate.c build/idiom/test-bus.o
$(LB)/probe: $(LOWER_PROBE_SRC) tests/idiom/points.def tests/idiom/probe.c \
		$(IDIOM_ORACLE) $(IDIOM_DEPS) $(LOWER_TEST_OBJS)
	$(CC) $(C_FLAGS) $(Z80_FLAGS) -DCHECK_SITES -DMIXED -DARCADE_TIMING \
		-fno-strict-aliasing -o $@ $(LOWER_PROBE_SRC) $(IDIOM_ORACLE) \
		$(LOWER_TEST_OBJS) $(LOWER_CXXLIBS)

.PHONY: lower-probe lower-negative
lower-probe: $(BIN) $(LOWER_BIN) $(LB)/probe c-fixtures
	$(LB)/probe $(SESSIONS) $(EXTRA) >$(LB)/probe.log
	@tail -2 $(LB)/probe.log
	$(LB)/probe --edges

lower-negative: $(LOWER_BIN) $(LB)/records
	$(LB)/records

.PHONY: lower-long lower-test lower-clean
lower-long: lower lower-only $(LB)/probe $(IDIOM_REF) build/idiom/rollover
	python3 tests/lower/rollover.py

lower-test: lower-check lower-only-check lower-probe lower-negative lower-stages

lower-clean:
	rm -f $(LOWER) $(LOWER_ONLY) $(LOWER_BIN) $(LB)/generated $(LB)/records $(LB)/probe \
		$(LB)/*.o $(LB)/*.d $(LB)/only/*.o $(LB)/c/*.o
