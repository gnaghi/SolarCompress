/*
 * sprites.c - draws a run of graphics of Star Ocean (Japan), which its S-DD1
 * chip decompresses.
 *
 *   sprites rom.sfc offset(hex) count size sheet.bmp
 *   for example: sprites rom.sfc 0D30CE 30 64 sheet.bmp
 *   (docs/games/star_ocean_sdd1.md lists all the runs)
 *
 * Shows how to read blocks that follow one another: LastROMPosition is the
 * start of the next one. SC_SDD1 does not store the size of a block, so it is
 * given in Format2.
 */
#include <stdio.h>
#include <stdlib.h>

#include "example.h"

#define PER_LINE 16u /* tiles */
#define TILE_SIZE 32u

int main(int argc, char **argv)
{
	static u8 block[BLOCK_MAX], pixels[BLOCK_MAX / TILE_SIZE * TILE_PIXELS];
	unsigned int palette[256] = { 0 };
	unsigned int at, count, size, tiles;
	struct picture sheet;

	if (argc != 6)
		fail("usage: %s rom.sfc offset count size sheet.bmp", argv[0]);
	at = (unsigned int)strtoul(argv[2], NULL, 16);
	count = (unsigned int)strtoul(argv[3], NULL, 10);
	size = (unsigned int)strtoul(argv[4], NULL, 10);
	tiles = size / TILE_SIZE;
	if (count == 0 || count > 0x4000 || tiles == 0 || size > BLOCK_MAX)
		fail("count or size out of range");
	open_rom(argv[1], "Star Ocean (Japan)", 0x600000);
	for (unsigned int i = 0; i < 16; i++)
		palette[i] = i * 0x111111u;

	sheet = new_picture(8 * PER_LINE,
			    8 * ((count * tiles + PER_LINE - 1) / PER_LINE), 0);
	for (unsigned int i = 0; i < count; i++) {
		if (SolarDecompress(block, at, sizeof(block), SC_SDD1, size,
				    &at) != size)
			fail("block %u cannot be read", i);
		SolarCreatePixelMap(block, pixels, tiles, SC_4BPP);
		for (unsigned int t = 0; t < tiles; t++) {
			unsigned int place = i * tiles + t;

			SolarRender8x8(sheet.pixels, (int)sheet.width,
				       (int)sheet.height,
				       (int)(8 * (place % PER_LINE)),
				       (int)(8 * (place / PER_LINE)), pixels,
				       palette, t, SC_DRAW);
		}
	}
	printf("the run ends at 0x%06X\n", at);
	save_picture(&sheet, argv[5]);
	SolarCloseFile();
	return 0;
}
