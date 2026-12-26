/*
 * codec_brr.c - SC_SNES_BRR, the sound compression of the audio processor of
 * the console.
 *
 * A block of 9 bytes gives 16 samples: a header %ddddffbe, then 16 values of 4
 * bits, high bits first. d: shift; f: filter, which predicts a sample from the
 * two previous ones; b: the sound loops; e: last block. Unlike the other
 * formats, compression loses information, except for samples that already come
 * from this format.
 *
 *   decompressed data      signed 16-bit little-endian samples (always even)
 *   Format2                compression: 0, or number + 1 of the block where the
 *                          sound restarts
 *                          decompression: number of blocks whose output is
 *                          ignored, to read a sound of more than 64 KB in
 *                          several times
 */
#include <string.h>

#include "codec/sfc_formats.h"

#define BLOCK 9u
#define SAMPLES 16u
#define END 1u
#define LOOP 2u
#define MAX_SHIFT 12u
#define BEAM 8u /* block sequences kept by the encoder */

/* Prediction; the samples kept by the console are doubled, hence p2 / 2. */
static int32_t predict(u32 filter, int32_t p1, int32_t p2)
{
	p2 >>= 1;
	switch (filter) {
	case 1:
		return (p1 >> 1) + ((-p1) >> 5);
	case 2:
		return p1 - p2 + (p2 >> 4) + ((p1 * -3) >> 6);
	case 3:
		return p1 - p2 + ((p1 * -13) >> 7) + ((p2 * 3) >> 4);
	default:
		return 0;
	}
}

/* Value added to the prediction, for q from -8 to 7. */
static int32_t scale(int32_t q, u32 shift)
{
	if (shift > MAX_SHIFT)
		return q < 0 ? -2048 : 0;
	return (q * (1 << shift)) >> 1;
}

/* Saturation to 16 bits, then doubling, which can overflow. */
static int32_t output(int32_t v)
{
	v = v > 32767 ? 32767 : v < -32768 ? -32768 : v;
	v = (v * 2) & 0xffff;
	return v >= 0x8000 ? v - 0x10000 : v;
}

void sc_brr_decode(struct sc_job *j)
{
	int32_t p1 = 0, p2 = 0;
	u32 at = 0, head = 0, skip = j->fmt2;

	while (!(head & END) && sc_more(j)) {
		if (j->n - at < BLOCK)
			sc_fail(j);
		head = j->src[at];
		for (u32 i = 0; i < SAMPLES; i++) {
			int32_t q = j->src[at + 1 + i / 2] >> (i % 2 ? 0 : 4) &
				    15,
				v;

			q = q >= 8 ? q - 16 : q;
			v = output(predict(head >> 2 & 3, p1, p2) +
				   scale(q, head >> 4));
			p2 = p1;
			p1 = v;
			if (skip == 0) {
				sc_put(j, (u32)v & 0xff);
				sc_put(j, (u32)v >> 8 & 0xff);
			}
		}
		if (skip != 0)
			skip--;
		at += BLOCK;
	}
	j->end = at;
}

struct state {
	u64 error; /* sum of the squared differences since the start */
	int32_t p1, p2;
	u8 block[BLOCK];
	u8 from; /* rank of the previous state */
};

/*
 * Best 4-bit value to obtain `want`; *v receives the sample produced.
 */
static u32 choose(int32_t want, int32_t base, u32 shift, int32_t *v, u64 *error)
{
	u64 least = ~(u64)0;
	u32 best = 0;
	/*
	 * Because of the overflow, another sum can give the same sample.
	 */
	int32_t targets[2] = { want >> 1,
			       (want >> 1) + (want < 0 ? 0x8000 : -0x8000) };

	for (u32 t = 0; t < 2; t++) {
		int32_t guess = (2 * (targets[t] - base)) >> shift;

		for (int32_t q = guess - 1; q <= guess + 1; q++) {
			int32_t k = q < -8 ? -8 : q > 7 ? 7 : q;
			int32_t got = output(base + scale(k, shift));
			int64_t gap = (int64_t)got - want;

			if ((u64)(gap * gap) < least) {
				least = (u64)(gap * gap);
				best = (u32)k & 15;
				*v = got;
			}
		}
	}
	*error += least;
	return best;
}

/*
 * Inserts s among the BEAM best states, only one for each pair (p1, p2).
 */
static void keep(struct state *list, u32 *n, const struct state *s)
{
	u32 at = *n;

	for (u32 i = 0; i < *n; i++)
		if (list[i].p1 == s->p1 && list[i].p2 == s->p2) {
			if (list[i].error <= s->error)
				return;
			memmove(list + i, list + i + 1,
				(*n - i - 1) * sizeof(*list));
			--*n;
			break;
		}
	at = *n;
	while (at > 0 && list[at - 1].error > s->error)
		at--;
	if (at == BEAM)
		return;
	if (*n == BEAM)
		--*n;
	memmove(list + at + 1, list + at, (*n - at) * sizeof(*list));
	list[at] = *s;
	++*n;
}

/* Encodes a block of 16 samples from state s, and updates s. */
static void encode_block(struct state *s, const u8 *src, u32 filter, u32 shift)
{
	memset(s->block, 0, sizeof(s->block));
	s->block[0] = (u8)(shift << 4 | filter << 2);
	for (u32 i = 0; i < SAMPLES; i++) {
		int32_t want = (int32_t)sc_pair(src + 2 * i), v = 0;
		u32 q;

		if (want >= 0x8000)
			want -= 0x10000;
		q = choose(want, predict(filter, s->p1, s->p2), shift, &v,
			   &s->error);
		s->block[1 + i / 2] |= (u8)(q << (i % 2 ? 0 : 4));
		s->p2 = s->p1;
		s->p1 = v;
	}
}

/*
 * Extends the `count` states of `list` by one block, with all filters and
 * shifts; returns the number of states kept in `next`.
 */
static u32 extend_states(const struct state *list, u32 count, const u8 *src,
			 u32 filters, struct state *next)
{
	const u32 shifts = MAX_SHIFT + 1;
	u32 n = 0;

	for (u32 k = 0; k < count; k++)
		for (u32 c = 0; c < filters * shifts; c++) {
			struct state s = list[k];

			s.from = (u8)k;
			encode_block(&s, src, c / shifts, c % shifts);
			keep(next, &n, &s);
		}
	return n;
}

void sc_brr_encode(struct sc_job *j)
{
	u32 blocks = j->n / (2 * SAMPLES), loop = j->fmt2, count = 1, rank = 0;
	struct state(*list)[BEAM] = sc_alloc(j, (blocks + 1) * sizeof(*list));
	struct sc_out o = sc_new(j, blocks * BLOCK, 0);

	if (loop > blocks)
		sc_fail(j);
	for (u32 b = 0; b < blocks; b++) {
		/*
		 * At the start and at the loop point, the previous samples are
		 * not known.
		 */
		u32 filters = b == 0 || b + 1 == loop ? 1 : 4;

		count = extend_states(list[b], count, j->src + b * 2 * SAMPLES,
				      filters, list[b + 1]);
	}
	for (u32 b = blocks; b > 0; b--) {
		const struct state *s = &list[b][rank];

		memcpy(o.p + (b - 1) * BLOCK, s->block, BLOCK);
		rank = s->from;
	}
	o.p[(blocks - 1) * BLOCK] |= (u8)(END | (loop ? LOOP : 0));
	sc_offer(j, &o);
}
