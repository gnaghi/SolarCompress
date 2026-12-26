/*
 * decomp - extracts and decompresses a block of a file.
 *
 *   decomp source destination offset(hex) format [format2]
 *
 * format2 is decimal, or hexadecimal after 0x.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "solar_compress.h"

int main(int argc, char **argv)
{
	static unsigned char data[0x10000];
	unsigned int offset, format, format2, size, last = 0;
	FILE *out;

	if (argc < 5) {
		fprintf(stderr,
			"usage: %s source destination offset(hex) format [format2]\n",
			argv[0]);
		return 2;
	}
	if (strcmp(argv[1], argv[2]) == 0) {
		fprintf(stderr,
			"The source and the destination are the same file.\n");
		return 2;
	}
	offset = (unsigned int)strtoul(argv[3], NULL, 16);
	format = (unsigned int)strtoul(argv[4], NULL, 10);
	format2 = argc > 5 ? (unsigned int)strtoul(argv[5], NULL, 0) : 0;

	if (!SolarOpenFile(argv[1], SC_READONLY)) {
		fprintf(stderr, "Cannot read %s\n", argv[1]);
		return 1;
	}
	size = SolarDecompress(data, offset, sizeof(data), format, format2,
			       &last);
	SolarCloseFile();
	if (size == 0) {
		fprintf(stderr,
			"Failed: empty or damaged block, or unknown format.\n");
		return 1;
	}
	if (size > sizeof(data))
		size = sizeof(data);
	printf("Compressed size:   0x%X\nDecompressed size: 0x%X\n",
	       last - offset, size);

	out = fopen(argv[2], "wb");
	if (!out || fwrite(data, 1, size, out) != size || fclose(out) != 0) {
		fprintf(stderr, "Cannot write %s\n", argv[2]);
		return 1;
	}
	return 0;
}
