/*
 * sc_model.c - predictive model of sc_model.h.
 *
 * Each bit is predicted by several contexts (previous bytes, bytes located 16
 * or 32 bytes above, longest repetition), whose opinions are weighted by
 * weights that adjust themselves. This is the method of the compressors of the
 * PAQ family, in integers.
 */
#include <stdlib.h>
#include <string.h>

#include "search/sc_model.h"

#define CONTEXTS 7u
#define INPUTS (CONTEXTS + 1) /* and the repetition */
#define SLOTS 0x10000u
#define HASH_BITS 14
#define HASH 0x9e3779b1u
#define PROBABILITY 4096 /* probability 1 */
#define SURE 2047 /* largest value of stretch */

struct sc_model {
	short stretch[PROBABILITY]; /* logarithm of p / (1 - p) */
	u16 cost[PROBABILITY + 1]; /* -log2(p), in 1/256 of a bit */
	u16 p[CONTEXTS][SLOTS]; /* probability of a 1, on 16 bits */
	u8 seen[CONTEXTS][SLOTS];
	u32 last[1 << HASH_BITS]; /* end of the last groups of 3 bytes */
	u32 slots; /* slots used per context, a power of 2 */
};

/* 4096 / (1 + exp(-d / 256)), by interpolation */
static int squash(int d)
{
	static const short t[] = { 1,	 2,    3,    6,	   10,	 16,   27,
				   45,	 73,   120,  194,  310,	 488,  747,
				   1101, 1546, 2047, 2549, 2994, 3348, 3607,
				   3785, 3901, 3975, 4024, 4050, 4068, 4079,
				   4085, 4089, 4092, 4093, 4094 };
	int low;

	if (d > SURE)
		return PROBABILITY - 1;
	if (d < -SURE)
		return 1;
	d += 2048;
	low = d & 127;
	d >>= 7;
	return (t[d] * (128 - low) + t[d + 1] * low + 64) >> 7;
}

u32 sc_model_log2(u32 v)
{
	u32 whole = 0, part = 0;

	if (v == 0)
		return 0;
	while (v >> whole > 1)
		whole++;
	/* mantissa between 1 and 2, on 15 bits, squared at each step */
	v = whole > 15 ? v >> (whole - 15) : v << (15 - whole);
	for (u32 bit = 128; bit != 0; bit >>= 1) {
		v = v * v >> 15;
		if (v >> 16) {
			v >>= 1;
			part |= bit;
		}
	}
	return whole << 8 | part;
}

struct sc_model *sc_model_new(void)
{
	struct sc_model *m = calloc(1, sizeof(*m));
	int next = 0;

	if (!m)
		return NULL;
	for (int d = -SURE; d <= SURE; d++)
		for (int v = squash(d); next <= v; next++)
			m->stretch[next] = (short)d;
	for (; next < PROBABILITY; next++)
		m->stretch[next] = SURE;
	for (u32 i = 1; i <= PROBABILITY; i++)
		m->cost[i] = (u16)((12 << 8) - sc_model_log2(i));
	m->cost[0] = m->cost[1];
	return m;
}

void sc_model_free(struct sc_model *m)
{
	free(m);
}

static u32 byte_at(const u8 *p, u32 i, u32 back)
{
	return i >= back ? p[i - back] : 0;
}

/* Contexts of byte i, each reduced to a well mixed number. */
static void set_contexts(u32 *h, const u8 *p, u32 i)
{
	u32 a = byte_at(p, i, 1), b = byte_at(p, i, 2), c = byte_at(p, i, 3);

	h[0] = 0;
	h[1] = a + 1;
	h[2] = (b << 8 | a) + 0x20000;
	h[3] = (c << 16 | b << 8 | a) + 0x5000000;
	h[4] = (b + 0x300) << 1 | (i & 1);
	h[5] = (byte_at(p, i, 16) << 8 | b) + 0x70000;
	h[6] = (byte_at(p, i, 32) << 8 | b) + 0x90000;
	for (u32 k = 1; k < CONTEXTS; k++)
		h[k] *= HASH;
}

static void learn(struct sc_model *m, u32 k, u32 slot, u32 bit)
{
	/* 0x10000 / (2 + i): an average, then a gradual forgetting */
	static const u16 rate[] = { 32768, 21845, 16384, 13107, 10922,
				    9362,  8192,  7281,	 6553,	5957,
				    5461,  5041,  4681,	 4369,	4096 };
	int p = m->p[k][slot];

	p += ((bit ? 0xffff : 0) - p) * rate[m->seen[k][slot]] / 0x10000;
	m->p[k][slot] = (u16)p;
	if (m->seen[k][slot] < 14)
		m->seen[k][slot]++;
}

/* Cost of a byte; `expected` is the one the repetition predicts, or -1. */
static u32 byte_cost(struct sc_model *m, const u32 *h, int *weights, u32 byte,
		     int expected, u32 length)
{
	u32 seen = 1, total = 0;

	for (int bit = 7; bit >= 0; bit--) {
		int in[INPUTS], *w = weights, p, error;
		u32 slot[CONTEXTS], y = byte >> bit & 1;
		int64_t sum = 0;

		for (u32 k = 0; k < CONTEXTS; k++) {
			slot[k] = k ? ((h[k] + seen * 0x3d4d51cbu) >> 7 ^
				       h[k] >> 16) &
						  (m->slots - 1) :
				      seen;
			in[k] = m->seen[k][slot[k]] ?
					m->stretch[m->p[k][slot[k]] >> 4] :
					0;
		}
		in[CONTEXTS] = 0;
		if (expected >= 0 &&
		    ((u32)expected | 0x100) >> (bit + 1) == seen) {
			int trust = length > 31 ? 2000 : 200 + (int)length * 56;

			in[CONTEXTS] = expected >> bit & 1 ? trust : -trust;
			w += INPUTS; /* separate weights when it answers */
		}
		for (u32 k = 0; k < INPUTS; k++)
			sum += (int64_t)w[k] * in[k];
		p = squash((int)(sum / 0x10000));
		p = p < 8 ? 8 : p > PROBABILITY - 8 ? PROBABILITY - 8 : p;
		total += m->cost[y ? p : PROBABILITY - p];
		error = ((y ? PROBABILITY : 0) - p) * 10;
		for (u32 k = 0; k < INPUTS; k++)
			w[k] += in[k] * error / 0x4000;
		for (u32 k = 0; k < CONTEXTS; k++)
			learn(m, k, slot[k], y);
		seen = seen << 1 | y;
	}
	return total;
}

u32 sc_model_bits(struct sc_model *m, const u8 *p, u32 n, u32 *bits)
{
	int weights[2 * INPUTS];
	u32 match = 0, length = 0, total = 0;

	/* Small tables are enough for small blocks, and are quickly cleared. */
	m->slots = 0x1000;
	while (m->slots < SLOTS && m->slots < n * 8)
		m->slots *= 2;
	memset(m->last, 0, sizeof(m->last));
	for (u32 k = 0; k < CONTEXTS; k++) {
		memset(m->seen[k], 0, m->slots);
		for (u32 i = 0; i < m->slots; i++)
			m->p[k][i] = 0x8000;
	}
	for (u32 k = 0; k < 2 * INPUTS; k++)
		weights[k] = 0x10000 * 3 / 10;

	for (u32 i = 0; i < n; i++) {
		u32 h[CONTEXTS], key;

		if (bits)
			bits[i] = total >> 8;
		set_contexts(h, p, i);
		total += byte_cost(m, h, weights, p[i], length ? p[match] : -1,
				   length);
		if (length && p[match] == p[i]) {
			length++;
			match++;
		} else {
			length = 0;
		}
		if (i < 2)
			continue;
		key = (p[i] | (u32)p[i - 1] << 8 | (u32)p[i - 2] << 16) *
			      HASH >>
		      (32 - HASH_BITS);
		if (length == 0 && m->last[key] != 0) {
			match = m->last[key];
			while (length < 32 && length < match &&
			       p[match - 1 - length] == p[i - length])
				length++;
		}
		m->last[key] = i + 1;
	}
	if (bits)
		bits[n] = total >> 8;
	return total >> 8;
}
