/*
 * free_space.c - puts a file in the free space of a ROM.
 *
 *   free_space rom.sfc lorom|hirom data.bin format      changes rom.sfc
 *
 * The data is compressed, then written with a RAT tag, which protects it from
 * the tools that know this convention. The ROM grows if it is full. What
 * remains to be done is specific to the game: writing the address printed here
 * in place of the old one.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "example.h"

#define FIRST_ADDRESS 0x80000u /* leaves the first 512 KB alone */

static unsigned int read_file(const char *name, u8 *data, unsigned int max)
{
	FILE *f = fopen(name, "rb");
	unsigned int size;

	if (!f)
		fail("cannot read %s", name);
	size = (unsigned int)fread(data, 1, max, f);
	if (size == 0 || fgetc(f) != EOF)
		fail("%s must hold 1 to %u bytes", name, max);
	fclose(f);
	return size;
}

int main(int argc, char **argv)
{
	static u8 data[BLOCK_MAX], packed[BLOCK_MAX];
	unsigned int size, packed_size, format, address, flags, type, header;
	int hirom;

	if (argc != 5 || (strcmp(argv[2], "lorom") && strcmp(argv[2], "hirom")))
		fail("usage: %s rom.sfc lorom|hirom data.bin format", argv[0]);
	hirom = !strcmp(argv[2], "hirom");
	format = (unsigned int)strtoul(argv[4], NULL, 0);
	size = read_file(argv[3], data, sizeof(data));
	if (!SolarOpenFile(argv[1], SC_READWRITE))
		fail("cannot open %s", argv[1]);
	packed_size = SolarRecompress(data, packed, size, sizeof(packed),
				      format, SC_SMALLEST);
	if (packed_size == 0 || packed_size > sizeof(packed))
		fail("format %u cannot compress this file", format);

	/* A block must not cross the end of a bank. */
	flags = (hirom ? RATF_HIROM : RATF_LOROM) | RATF_EXPANDROM |
		RATF_NOERRORLOG;
	address = SolarWriteRatArea(packed, packed_size, FIRST_ADDRESS,
				    FIRST_ADDRESS, 0x400000, flags);
	if (address == 0)
		fail("no room for %u bytes", packed_size);
	SolarFixChecksum();
	header = SolarGetFileSize() % 0x8000 == 0x200 ? SC_HEADER : SC_NOHEADER;
	type = hirom ? SC_HIROM : SC_LOROM;
	printf("%u bytes, %u once compressed\n", size, packed_size);
	printf("file offset 0x%06X, address $%06X\n", address,
	       SolarPCtoSNES(address, type, header));
	SolarCloseFile();
	return 0;
}
