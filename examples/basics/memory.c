/*
 * memory.c - compresses and decompresses in memory, without any file.
 *
 *   memory                 compares a few formats on the same data
 *
 * SolarRecompress works from array to array. SolarDecompress reads from the
 * open file, so the compressed data must be opened as a "RAM file" first.
 */
#include <stdio.h>
#include <string.h>

#include "example.h"

#define DATA_SIZE 2048u

struct test {
	const char *name;
	unsigned int format;
	unsigned int options; /* for SolarRecompress only */
	int needs_size; /* the format does not store it: see FORMATS.md */
};

/* A few tiles, drawn from a formula, with the repeats of real ones. */
static void make_data(u8 *data)
{
	for (unsigned int i = 0; i < DATA_SIZE; i++) {
		unsigned int tile = i / 32 % 13, line = i / 2 % 8;

		unsigned int mask = 0xffu << (line + tile) % 8;

		data[i] = (u8)(tile % 3 ? mask : 0x18 * (i & 1));
	}
}

static unsigned int unpack_array(u8 *out, u8 *packed, unsigned int size,
				 const struct test *t)
{
	unsigned int n;

	if (!SolarOpenRAMFile(packed, SC_READONLY, size))
		return 0;
	n = SolarDecompress(out, 0, BLOCK_MAX, t->format,
			    t->needs_size ? DATA_SIZE : 0, NULL);
	SolarCloseFile();
	return n;
}

int main(void)
{
	static const struct test tests[] = {
		{ "SC_LZ2, same bytes as the DLL", SC_LZ2, 0, 0 },
		{ "SC_LZ2, smallest", SC_LZ2, SC_SMALLEST, 0 },
		{ "SC_LZ7", SC_LZ7, SC_SMALLEST, 0 },
		{ "SC_LZ21, size in Format2", SC_LZ21, SC_SMALLEST, 1 },
		{ "SC_KONAMI_2", SC_KONAMI_2, 0, 0 },
		{ "SC_TRIALS_OF_MANA_CHAIN", SC_TRIALS_OF_MANA_CHAIN, 0, 0 },
	};
	static u8 data[DATA_SIZE], packed[BLOCK_MAX], again[BLOCK_MAX];

	make_data(data);
	printf("%u bytes\n", DATA_SIZE);
	for (size_t i = 0; i < sizeof(tests) / sizeof(tests[0]); i++) {
		const struct test *t = &tests[i];
		unsigned int size = SolarRecompress(data, packed, DATA_SIZE,
						    sizeof(packed), t->format,
						    t->options);

		if (size == 0 || size > sizeof(packed))
			fail("%s: compression failed", t->name);
		if (unpack_array(again, packed, size, t) != DATA_SIZE ||
		    memcmp(data, again, DATA_SIZE) != 0)
			fail("%s: the data came back different", t->name);
		printf("%-32s %5u bytes\n", t->name, size);
	}
	return 0;
}
