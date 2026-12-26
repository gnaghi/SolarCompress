/*
 * testing.c - tools shared by the tests of the formats.
 */
#include <stdio.h>
#include <string.h>

#include "solar_compress.h"
#include "testing.h"

static int failures, checks;

unsigned int seed;

void check(int ok, const char *what, unsigned int format, unsigned int size)
{
	checks++;
	if (!ok) {
		failures++;
		printf("FAILED: %s, format %u, %u bytes\n", what, format, size);
	}
}

unsigned int rnd(unsigned int n)
{
	seed = (seed * 1103515245u + 12345u) & 0xffffffffu;
	return (seed >> 8) % n;
}

/* Repeated bytes, copies, increasing runs, tiles and noise, as per `kind`. */
void make_sample(u8 *p, unsigned int n, unsigned int kind)
{
	seed = 7u + kind;
	for (unsigned int i = 0; i < n;) {
		unsigned int len = 1 + rnd(kind == 1 ? 300 : 40), type = rnd(6),
			     a = rnd(256);
		unsigned int back = i ? 1 + rnd(i) : 0;

		if (kind == 2)
			type = 0;
		for (; len > 0 && i < n; len--, i++) {
			switch (type) {
			case 0:
				p[i] = (u8)rnd(kind == 3 ? 16 : 256);
				break;
			case 1:
				p[i] = (u8)a;
				break;
			case 2:
				p[i] = (u8)(i & 1 ? a : 0);
				break;
			case 3:
				p[i] = (u8)(a + i);
				break;
			case 4:
				p[i] = back ? p[i - back] : 0;
				break;
			default:
				p[i] = 0;
				break;
			}
		}
	}
}

int decodes_with(const u8 *packed, unsigned int n, unsigned int format,
		 unsigned int format2, const u8 *expected, unsigned int size,
		 unsigned int *last)
{
	static u8 file[0x10100], out[0x10000];

	/* Other data follow the block, as in a ROM. */
	memset(file, 0xa5, sizeof(file));
	memcpy(file, packed, n);
	SolarOpenRAMFile(file, SC_READONLY, n + 64);
	size = SolarDecompress(out, 0, sizeof(out), format, format2, last) ==
		       size &&
	       memcmp(out, expected, size) == 0;
	SolarCloseFile();
	return (int)size;
}

void put_bits(struct bits *b, unsigned int v, unsigned int n)
{
	while (n-- > 0) {
		u8 mask = (u8)(0x80u >> (b->at & 7));

		b->p[b->at >> 3] = (u8)((b->p[b->at >> 3] & ~mask) |
					(v >> n & 1 ? mask : 0));
		b->at++;
	}
}

void set16(u8 *p, unsigned int v)
{
	p[0] = (u8)v;
	p[1] = (u8)(v >> 8);
}

/* Decompresses and recompresses `packed`; the result must be the same. */
/* The decompressed size, for the formats that do not store it. */
unsigned int format2_for(unsigned int format, unsigned int size)
{
	switch (format) {
	case SC_OLIVIAS_MYSTERY:
	case SC_SOTSUGYOU_BANGAI_HEN:
	case SC_SUPER_BOMBERMAN_5:
	case SC_SUPER_JINSEI_GAME:
	case SC_SUPER_SOUKOBAN:
	case SC_WIZARDRY_5_2:
	case SC_SKY_BLAZER:
	case SC_SECRET_OF_MANA_TILES:
	case SC_SECRET_OF_MANA_MAP:
	case SC_SDD1:
	case SC_MEGA_MAN_X2:
	case SC_BREATH_OF_FIRE:
	case SC_BREATH_OF_FIRE_2:
	case SC_TRIALS_OF_MANA_XOR:
		return size;
	case SC_SPC7110: /* mode 0 */
		return 4 * size;
	default:
		return 0;
	}
}

int decodes(const u8 *packed, unsigned int n, unsigned int format,
	    const u8 *expected, unsigned int size, unsigned int *last)
{
	return decodes_with(packed, n, format,
			    format == SC_TRIALS_OF_MANA_LZSS ?
				    n :
				    format2_for(format, size),
			    expected, size, last);
}

void check_layout(const char *what, unsigned int format, unsigned int format2,
		  const u8 *packed, unsigned int n, const u8 *clear,
		  unsigned int size)
{
	u8 again[256];
	unsigned int last = 0;

	check(decodes_with(packed, n, format, format2, clear, size, &last) &&
		      last == n,
	      what, format, last);
	check(SolarRecompress(clear, again, size, sizeof(again), format,
			      format2) == n &&
		      !memcmp(again, packed, n),
	      what, format, n);
}

int report(void)
{
	printf("%d checks, %d failed\n", checks, failures);
	return failures != 0;
}
