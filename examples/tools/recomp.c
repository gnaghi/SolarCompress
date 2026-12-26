/*
 * recomp - compresses a file and puts the result in another one.
 *
 *   recomp source destination offset(hex) limit(hex) format [format2]
 *
 * limit is the largest size accepted, 0 = any. format2 is decimal, or
 * hexadecimal after 0x. The destination is created if it does not exist.
 */
#include <stdio.h>
#include <stdlib.h>

#include "solar_compress.h"

int main(int argc, char **argv)
{
	static unsigned char data[0x10000 + 1], packed[0x10000];
	unsigned int offset, limit, format, format2, size, packed_size;
	FILE *in;

	if (argc < 6) {
		fprintf(stderr,
			"usage: %s source destination offset(hex) limit(hex) format [format2]\n",
			argv[0]);
		return 2;
	}
	offset = (unsigned int)strtoul(argv[3], NULL, 16);
	limit = (unsigned int)strtoul(argv[4], NULL, 16);
	format = (unsigned int)strtoul(argv[5], NULL, 10);
	format2 = argc > 6 ? (unsigned int)strtoul(argv[6], NULL, 0) : 0;

	in = fopen(argv[1], "rb");
	if (!in) {
		fprintf(stderr, "Cannot read %s\n", argv[1]);
		return 1;
	}
	size = (unsigned int)fread(data, 1, sizeof(data), in);
	fclose(in);
	if (size > 0x10000) {
		fprintf(stderr, "A block holds 64 KB at most.\n");
		return 1;
	}
	/*
	 * Some formats read a dictionary in the destination ROM.
	 */
	SolarOpenFile(argv[2], SC_READONLY);
	packed_size = SolarRecompress(data, packed, size, sizeof(packed),
				      format, format2);
	SolarCloseFile();
	if (packed_size == 0) {
		fprintf(stderr, "Compression failed.\n");
		return 1;
	}
	printf("Original size:   0x%X\nCompressed size: 0x%X\n", size,
	       packed_size);
	if (limit != 0 && packed_size > limit) {
		fprintf(stderr,
			"The result is over the limit; nothing was written.\n");
		return 1;
	}
	if (!SolarOpenFile(argv[2], SC_READWRITE) &&
	    !SolarOpenFile(argv[2], SC_CREATEREADWRITE)) {
		fprintf(stderr, "Cannot open %s\n", argv[2]);
		return 1;
	}
	if (!SolarWriteFile(packed, packed_size, offset, SC_SEEK) ||
	    !SolarCloseFile()) {
		fprintf(stderr, "Cannot write to %s\n", argv[2]);
		return 1;
	}
	return 0;
}
