/*
 * detect.c - which format does a block have?
 *
 *   detect rom.sfc address [number of answers]
 */
#include <stdio.h>
#include <stdlib.h>

#include "example.h"

#define MOST 50u

int main(int argc, char **argv)
{
	SolarBlock b[MOST];
	unsigned int address, wanted = 5, n;

	if (argc < 3)
		fail("usage: %s rom.sfc address [number of answers]", argv[0]);
	address = (unsigned int)strtoul(argv[2], NULL, 0);
	if (argc > 3)
		wanted = (unsigned int)strtoul(argv[3], NULL, 0);
	if (wanted > MOST)
		wanted = MOST;
	if (!SolarOpenFile(argv[1], SC_READONLY))
		fail("cannot open %s", argv[1]);
	n = SolarDetect(address, b, wanted);
	SolarCloseFile();
	if (n == 0)
		fail("nothing that looks like a known format at 0x%X", address);
	puts("format  chance  ends at   compressed  decompressed");
	for (unsigned int i = 0; i < n; i++)
		printf("%6u  %5u%%  0x%06X  %10u  %12u\n", b[i].Format,
		       b[i].Score, b[i].End, b[i].End - b[i].Address,
		       b[i].Size);
	return 0;
}
