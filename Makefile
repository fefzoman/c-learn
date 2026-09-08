CC = cc
STD ?= c17
BUILD ?= build
CPPFLAGS ?=
CFLAGS ?= -O0 -g
WARN = -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wstrict-prototypes
LDFLAGS ?=
LDLIBS ?=

DEMOS = 01_intro 02_integers 03_expressions 04_addresses 05_pointers \
        06_arrays 07_lifetime 08_allocation 09_strings 10_layout \
        11_io 13_abi 14_representation 15_assertions 17_callbacks
PROGRAMS = $(addprefix $(BUILD)/,$(DEMOS)) $(BUILD)/12_modules $(BUILD)/18_numbers

.PHONY: all check sanitize check-sanitize c23 ub stages threads
all: $(PROGRAMS)

$(BUILD):
	mkdir -p $@

$(BUILD)/%: src/%.c | $(BUILD)
	$(CC) $(CPPFLAGS) -std=$(STD) $(WARN) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD)/counter.o: src/modules/counter.c src/modules/counter.h | $(BUILD)
	$(CC) $(CPPFLAGS) -std=$(STD) $(WARN) $(CFLAGS) -c $< -o $@

$(BUILD)/modules_main.o: src/modules/main.c src/modules/counter.h | $(BUILD)
	$(CC) $(CPPFLAGS) -std=$(STD) $(WARN) $(CFLAGS) -c $< -o $@

$(BUILD)/12_modules: $(BUILD)/modules_main.o $(BUILD)/counter.o
	$(CC) $(CFLAGS) $^ $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD)/18_numbers: src/project/main.c src/project/intvec.c src/project/parse.c src/project/intvec.h src/project/parse.h | $(BUILD)
	$(CC) $(CPPFLAGS) -std=$(STD) $(WARN) $(CFLAGS) src/project/main.c src/project/intvec.c src/project/parse.c $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD)/test_project: src/project/test_project.c src/project/intvec.c src/project/parse.c src/project/intvec.h src/project/parse.h | $(BUILD)
	$(CC) $(CPPFLAGS) -std=$(STD) $(WARN) $(CFLAGS) src/project/test_project.c src/project/intvec.c src/project/parse.c $(LDFLAGS) $(LDLIBS) -o $@

check: all $(BUILD)/test_project
	python3 tools/check.py $(BUILD)

sanitize:
	$(MAKE) BUILD=build/sanitize CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined' LDFLAGS='-fsanitize=address,undefined' all

check-sanitize:
	$(MAKE) BUILD=build/sanitize CFLAGS='-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined' LDFLAGS='-fsanitize=address,undefined' check

c23:
	$(MAKE) STD=c23 BUILD=build/c23 build/c23/16_c23 build/c23/16_checked

threads: $(BUILD)/19_threads

$(BUILD)/19_threads: src/19_threads.c | $(BUILD)
	$(CC) $(CPPFLAGS) -std=$(STD) $(WARN) $(CFLAGS) -pthread $< $(LDFLAGS) $(LDLIBS) -o $@

# Intentional UB: only build here; run each executable explicitly.
ub: | $(BUILD)
	$(CC) -std=c17 $(WARN) -O0 -g -fsanitize=address src/unsafe/out_of_bounds.c -o $(BUILD)/ub_bounds
	$(CC) -std=c17 $(WARN) -O0 -g -fsanitize=address src/unsafe/use_after_free.c -o $(BUILD)/ub_lifetime
	$(CC) -std=c17 $(WARN) -O0 -g -fsanitize=undefined -fno-sanitize-recover=undefined src/unsafe/signed_overflow.c -o $(BUILD)/ub_overflow

stages: | $(BUILD)
	$(CC) -std=c17 -E src/modules/main.c -o $(BUILD)/main.i
	$(CC) -std=c17 -O0 -S src/modules/main.c -o $(BUILD)/main.s
	$(MAKE) $(BUILD)/12_modules
