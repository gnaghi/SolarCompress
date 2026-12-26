/*
 * scan.c - lists the compressed blocks of a ROM.
 *
 *   scan rom.sfc                      finds the formats of the game first
 *   scan rom.sfc format [format...]   looks for these formats only
 *   scan -a ...                       tries every byte: much slower
 *   scan -t type ...                  text (default), json, c or csv
 *
 * For each block: address, end, SNES address, compressed and decompressed
 * sizes, chance in percent, format. The list goes to the standard output, the
 * progress to the error output.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "example.h"

#define MOST 40000u
#define FORMATS 32u

static int show_progress(unsigned int percent, unsigned int blocks, void *user)
{
	(void)user;
	fprintf(stderr, "\r%3u%%  %u candidates ", percent, blocks);
	return 1;
}

/* The SC_BLOCKS_* constants, in order. */
static unsigned int read_type(const char *name)
{
	static const char *const types[] = { "text", "json", "c", "csv" };

	for (unsigned int i = 0; i < 4; i++)
		if (!strcmp(name, types[i]))
			return i;
	fail("unknown type %s: text, json, c or csv", name);
	return 0;
}

int main(int argc, char **argv)
{
	static SolarBlock b[MOST];
	unsigned int formats[FORMATS], count = 0, flags = 0, n;
	unsigned int type = SC_BLOCKS_TEXT;
	int i = 1;

	for (; i < argc && argv[i][0] == '-'; i++) {
		if (!strcmp(argv[i], "-a"))
			flags = SC_SCAN_EVERY_BYTE;
		else if (!strcmp(argv[i], "-t") && i + 1 < argc)
			type = read_type(argv[++i]);
		else
			fail("unknown option %s", argv[i]);
	}
	if (i >= argc)
		fail("usage: scan [-a] [-t text|json|c|csv] rom.sfc [format...]");
	if (!SolarOpenFile(argv[i], SC_READONLY))
		fail("cannot open %s", argv[i]);
	while (++i < argc && count < FORMATS)
		formats[count++] = (unsigned int)strtoul(argv[i], NULL, 0);
	n = SolarScan(0, 0, count ? formats : NULL, count, flags, b, MOST,
		      show_progress, NULL);
	fprintf(stderr, "\r%u blocks                    \n", n);
	if (!SolarSaveBlocks(b, n < MOST ? n : MOST, NULL, type))
		fail("cannot write the list");
	SolarCloseFile();
	return 0;
}
