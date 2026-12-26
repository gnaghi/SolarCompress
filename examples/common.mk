# Shared by the Makefile of every example. Each one sets:
#   PROGRAMS   the programs of the directory, one source file each
#   TOP        the path of the root of the project
CC      ?= cc
CFLAGS  ?= -O2 -g
WARN     = -std=c99 -Wall -Wextra -Wpedantic -Wshadow
BUILD   ?= build
LIB      = $(TOP)/$(BUILD)/libsolarcompress.a
COMMON   = $(TOP)/examples/common

all: $(PROGRAMS)

$(LIB):
	$(MAKE) -C $(TOP)

%: %.c $(COMMON)/example.c $(COMMON)/example.h $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) -I$(TOP)/include -I$(COMMON) $< $(COMMON)/example.c $(LIB) $(LDFLAGS) -o $@

clean:
	rm -f $(PROGRAMS)

.PHONY: all clean
