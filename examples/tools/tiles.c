/*
 * tiles.c - edits compressed graphics in a ROM.
 *
 *   tiles x rom offset(hex) format bpp picture.png [state palette]   extracts
 *   tiles i rom offset(hex) format bpp picture.png [state palette]   puts back
 *
 * format is a number of solar_compress.h; bpp is 2, 3, 4 or 8. The picture has
 * 16 tiles per line. Without the last two parameters, it is gray. With them, it
 * takes its colors from a save state of Mesen or Snes9x: palette 0 is the first
 * one, and each holds 4 colors in 2bpp, 256 in 8bpp, and 16 otherwise.
 *
 * Edit the picture without new colors, and give the same parameters to put it
 * back. "i" changes the ROM: work on a copy.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "solar_compress.h"

#define BLOCK 0x10000u
#define MAX_TILES (BLOCK / 16)

static unsigned char block[BLOCK], packed[2 * BLOCK], pixels[MAX_TILES * 64];
static unsigned int colors[256];

/* Fills `colors`; returns 0 if the palette cannot be read. */
static int load_palette(const char *name, unsigned int number, unsigned int bpp)
{
	static SolarState state;
	unsigned int all[256], count = 1u << bpp, step = bpp == 3 ? 16 : count;

	if (!SolarLoadState(name, &state) || number >= 256 / step)
		return 0;
	SolarGetStatePalette(&state, all);
	memcpy(colors, all + number * step, count * sizeof(*colors));
	return 1;
}

static void make_grays(unsigned int bpp)
{
	unsigned int last = (1u << bpp) - 1;

	for (unsigned int i = 0; i <= last; i++)
		colors[i] = 0x010101 * (i * 255 / last);
}

int main(int argc, char **argv)
{
	unsigned int address, format, bpp, size, tiles, end = 0, room, n;
	int insert;

	if ((argc != 7 && argc != 9) ||
	    (strcmp(argv[1], "x") != 0 && strcmp(argv[1], "i") != 0)) {
		fprintf(stderr,
			"usage: tiles x|i rom offset format bpp picture.png [state palette]\n");
		return 2;
	}
	insert = argv[1][0] == 'i';
	address = (unsigned int)strtoul(argv[3], NULL, 16);
	format = (unsigned int)strtoul(argv[4], NULL, 0);
	bpp = (unsigned int)strtoul(argv[5], NULL, 10);
	if (bpp != 2 && bpp != 3 && bpp != 4 && bpp != 8) {
		fprintf(stderr, "bpp must be 2, 3, 4 or 8\n");
		return 2;
	}
	make_grays(bpp);
	if (argc == 9 &&
	    !load_palette(argv[7], (unsigned int)strtoul(argv[8], NULL, 10),
			  bpp)) {
		fprintf(stderr, "%s: unreadable, or no such palette\n",
			argv[7]);
		return 1;
	}
	if (!SolarOpenFile(argv[2], insert ? SC_READWRITE : SC_READONLY)) {
		fprintf(stderr, "cannot open %s\n", argv[2]);
		return 1;
	}
	size = SolarDecompress(block, address, sizeof(block), format, 0, &end);
	tiles = size / (bpp * 8);
	if (tiles == 0) {
		fprintf(stderr, "no tiles at this address in this format\n");
		SolarCloseFile();
		return 1;
	}
	SolarCreatePixelMap(block, pixels, tiles, bpp);

	if (!insert) {
		SolarCloseFile();
		if (!SolarSaveTiles(argv[6], pixels, tiles, 16, colors,
				    1u << bpp, 0)) {
			fprintf(stderr, "cannot write %s\n", argv[6]);
			return 1;
		}
		printf("%u tiles, %u compressed bytes\n", tiles, end - address);
		return 0;
	}

	room = end - address;
	if (SolarLoadTiles(argv[6], pixels, tiles, colors, 1u << bpp) !=
	    tiles) {
		fprintf(stderr,
			"%s: unreadable picture, wrong size, or new colors\n",
			argv[6]);
		SolarCloseFile();
		return 1;
	}
	/* the remaining bytes are kept */
	SolarCreateBppMap(pixels, block, tiles, bpp);
	n = SolarRecompress(block, packed, size, sizeof(packed), format,
			    format == SC_LZ12);
	if (n == 0 || n > room) {
		fprintf(stderr,
			"%u compressed bytes for %u available: ROM unchanged\n",
			n, room);
		SolarCloseFile();
		return 1;
	}
	n = SolarWriteFile(packed, n, address, SC_SEEK) ? n : 0;
	if (n != 0)
		SolarFixChecksum();
	SolarCloseFile();
	printf("%u bytes written out of %u\n", n, room);
	return n == 0;
}
