/*
 * test_formats.c - all the formats that do not need a ROM: data from sfc-comp,
 * round trips and damaged data.
 *
 * sfc_vectors.inc holds, for each format of sfc-comp, the sample of make_vector
 * compressed by sfc-comp itself: these tests therefore do not depend on our
 * encoders.
 */
#include <stdio.h>
#include <string.h>

#include "solar_compress.h"
#include "testing.h"

#define FIRST_GAME SC_ARDY_HUFFMAN
#define LAST_GAME SC_TRIALS_OF_MANA_BLOCKS
#define FIRST SC_ACTION_PACHIO
/* the next ones need a ROM: see test_trials */
#define LAST_BYTE SC_FRONT_MISSION_TILES
#define LAST SC_TRIALS_OF_MANA_CHAIN
#define VECTOR_SIZE 128u
#define SIZE_MAX_TESTED 2048u

static void make_vector(u8 *p)
{
	make_sample(p, VECTOR_SIZE, 0);
}

static const u8 vectors[] = {
#include "data/sfc_vectors.inc"
};

/*
 * vectors[]: for each format, its number, the size of the data, and the
 * data.
 */
static void test_vectors(void)
{
	u8 expected[VECTOR_SIZE];
	unsigned int last;

	make_vector(expected);
	for (size_t at = 0; at < sizeof(vectors); at += 2u + vectors[at + 1])
		check(decodes(vectors + at + 2, vectors[at + 1], vectors[at],
			      expected, VECTOR_SIZE, &last),
		      "data from sfc-comp", vectors[at], vectors[at + 1]);
}

/*
 * Numbers of the formats without a ROM: two ranges; between and after them, the
 * texts, which need one, and a few others.
 */
static unsigned int next_format(unsigned int f)
{
	switch (f) {
	case LAST_GAME:
		return SC_ARDY_ZERO;
	case SC_ARDY_ZERO:
		return SC_RIVERSE_KIDS;
	case SC_MEGA_MAN_X2:
		return SC_DRAGON_QUEST_5;
	case LAST_BYTE:
		return SC_BREATH_OF_FIRE;
	case SC_BREATH_OF_FIRE_2:
		return SC_TRIALS_OF_MANA_XOR;
	case SC_TRIALS_OF_MANA_XOR: /* test_trials_frame does the next one */
		return SC_TRIALS_OF_MANA_CHAIN;
	default:
		return f + 1; /* FIRST follows SC_DRAGON_QUEST_5 */
	}
}

/*
 * Bytes per cell of the map pieces, which start with their width and
 * height.
 */
static unsigned int cell_size(unsigned int format)
{
	return format == SC_SECRET_OF_MANA_PIECE ? 1 :
	       format == SC_TRIALS_OF_MANA_PIECE ? 2 :
						   0;
}

/*
 * The values of SC_DRAGON_SLAYER have 9 bits; a map piece has
 * dimensions.
 */
static void adapt_sample(u8 *p, unsigned int n, unsigned int format)
{
	unsigned int cells = cell_size(format) ? (n - 2) / cell_size(format) :
						 0,
		     w = 64;

	for (unsigned int i = 1; format == SC_DRAGON_SLAYER && i < n; i += 2)
		p[i] &= 1;
	if (n < 3 || cells == 0)
		return;
	while (cells % w)
		w--;
	p[0] = (u8)w;
	p[1] = (u8)(cells / w);
	for (unsigned int i = 2; i < n; i++)
		p[i] &= format == SC_SECRET_OF_MANA_PIECE ? 0x7f :
			i % 2				  ? 0xc0 :
							    0xf7;
}

/*
 * Only these formats refuse a size: one that is not a multiple of the given
 * value.
 */
static unsigned int unit_of(unsigned int format)
{
	switch (format) {
	case SC_DRAGON_SLAYER:
	case SC_SECRET_OF_MANA_MAP:
		return 2;
	case SC_TALES_TILEMAP:
	case SC_SPC7110:
		return 8;
	case SC_TRIALS_OF_MANA_BLOCKS:
		return 2048;
	case SC_BREATH_OF_FIRE:
	case SC_BREATH_OF_FIRE_2:
		return 16;
	default:
		return 32; /* formats of tiles */
	}
}

static void test_round_trips(void)
{
	static const unsigned int sizes[] = {
		1, 2, 3, 31, 32, 257, SIZE_MAX_TESTED
	};
	static u8 src[SIZE_MAX_TESTED], packed[0x4000];

	for (unsigned int f = FIRST_GAME; f <= LAST; f = next_format(f))
		for (unsigned int k = 0; k < 4; k++)
			for (size_t s = 0; s < sizeof(sizes) / sizeof(sizes[0]);
			     s++) {
				unsigned int size = sizes[s], n, last = 0;

				make_sample(src, size, k);
				adapt_sample(src, size, f);
				n = SolarRecompress(src, packed, size,
						    sizeof(packed), f, 0);
				if (n == 0) {
					check(cell_size(f) ?
						      size < 3 ||
							      size % cell_size(
									     f) :
						      size % unit_of(f) != 0,
					      "compression", f, size);
					continue;
				}
				check(decodes(packed, n, f, src, size, &last),
				      "round trip", f, size);
				check(last == n, "end of the data", f, size);
			}
}

/* Formats for which Format2 chooses the layout of the block. */
static void test_format2_variants(void)
{
	static const unsigned int sizes[] = { 2, 3, 32, 257, SIZE_MAX_TESTED };
	static u8 src[SIZE_MAX_TESTED], packed[0x4000];

	for (unsigned int k = 0; k < 4; k++)
		for (size_t s = 0; s < sizeof(sizes) / sizeof(sizes[0]); s++) {
			unsigned int size = sizes[s];
			const unsigned int cases[][2] = {
				{ SC_ARDY_LIGHTFOOT, 1 },
				{ SC_ARDY_LIGHTFOOT, size },
				{ SC_BUBSY_2, size },
				{ SC_SPC7110, 1 + 4 * size },
				{ SC_SPC7110, 2 + 4 * size },
			};

			make_sample(src, size, k);
			for (size_t c = 0; c < sizeof(cases) / sizeof(cases[0]);
			     c++) {
				unsigned int f = cases[c][0], f2 = cases[c][1],
					     last = 0;
				unsigned int n =
					SolarRecompress(src, packed, size,
							sizeof(packed), f, f2);

				if (f == SC_SPC7110 && size % 32) {
					check(n == 0, "refused size", f, size);
					continue;
				}
				check(n != 0 && decodes_with(packed, n, f, f2,
							     src, size, &last),
				      "Format2", f, size);
				check(last == n, "end of the data with Format2",
				      f, size);
			}
		}
}

/* Damaged data: no crash, no endless loop, no write outside the buffer. */
static void test_corrupt_input(void)
{
	static u8 src[2048], packed[0x2000], damaged[0x2000], out[0x10000 + 16];

	memset(out + 0x10000, 0x5a, 16);
	for (unsigned int f = FIRST_GAME; f <= LAST; f = next_format(f))
		for (unsigned int round = 0, n = 0; round < 60; round++) {
			if (round % 15 == 0) {
				make_sample(src, sizeof(src), round / 15);
				adapt_sample(src, sizeof(src), f);
				n = SolarRecompress(src, packed, sizeof(src),
						    sizeof(packed), f, 0);
			}
			memcpy(damaged, packed, n);
			seed = 5000u + round;
			for (unsigned int k = 0; k <= round % 5; k++)
				damaged[rnd(round % 2 && n > 32 ? 32 : n)] =
					(u8)rnd(256);
			SolarOpenRAMFile(damaged, SC_READONLY,
					 round % 3 ? n : 1 + rnd(n));
			check(SolarDecompress(out, 0, 0x10000, f, 0, NULL) <=
				      0x10000,
			      "damaged data", f, n);
			SolarCloseFile();
		}
	for (unsigned int k = 0; k < 16; k++)
		check(out[0x10000 + k] == 0x5a, "overflow", 0, k);
}

int main(void)
{
	test_vectors();
	test_round_trips();
	test_format2_variants();
	test_corrupt_input();
	return report();
}
