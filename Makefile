# make            : static and shared libraries, and the solar program
# make examples   : example programs (see examples/README.md)
# make test       : tests; make -j4 test runs them in parallel
# make install    : PREFIX=/usr/local by default
CC      ?= cc
AR      ?= ar
CFLAGS  ?= -O2 -g
PREFIX  ?= /usr/local
WARN     = -std=c99 -Wall -Wextra -Wpedantic -Wshadow
BUILD   ?= build

SRC := $(wildcard src/*/*.c src/*/*/*.c)
HDR := $(wildcard src/*.h src/*/*.h) include/solar_compress.h
OBJ := $(SRC:src/%.c=$(BUILD)/obj/%.o)
LIB  = $(BUILD)/libsolarcompress.a
SO   = $(BUILD)/libsolarcompress.so

PROGRAM  = $(BUILD)/solar

TESTS := solar formats blocks texts search images tool

all: $(LIB) $(SO) $(PROGRAM)

$(BUILD)/obj/%.o: src/%.c $(HDR)
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) -fPIC -fvisibility=hidden -Iinclude -Isrc -c $< -o $@

$(LIB): $(OBJ)
	rm -f $@
	$(AR) rcs $@ $^

$(SO): $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -shared -o $@ $^

$(PROGRAM): $(wildcard tools/solar/*.[ch]) $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) -Iinclude $(filter %.c,$^) $(LIB) $(LDFLAGS) -o $@

examples: $(LIB)
	$(MAKE) -C examples

$(BUILD)/test_%: tests/test_%.c tests/testing.c tests/testing.h $(wildcard tests/data/*.inc) $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) -Iinclude -Itests $< tests/testing.c $(LIB) $(LDFLAGS) -o $@

# Each test has its own directory: they write temporary files.
run_%: $(BUILD)/test_%
	@mkdir -p $(BUILD)/run/$*
	cd $(BUILD)/run/$* && ../../test_$* $(ARGUMENTS)

run_tool: ARGUMENTS = ../../solar
run_tool: $(PROGRAM)

test: $(TESTS:%=run_%)

install: all
	mkdir -p $(DESTDIR)$(PREFIX)/lib $(DESTDIR)$(PREFIX)/include $(DESTDIR)$(PREFIX)/bin
	cp $(LIB) $(SO) $(DESTDIR)$(PREFIX)/lib/
	cp include/solar_compress.h $(DESTDIR)$(PREFIX)/include/
	cp $(PROGRAM) $(DESTDIR)$(PREFIX)/bin/

clean:
	rm -rf $(BUILD)
	$(MAKE) -C examples clean

.PHONY: all examples test install clean
.SECONDARY: $(TESTS:%=$(BUILD)/test_%)
