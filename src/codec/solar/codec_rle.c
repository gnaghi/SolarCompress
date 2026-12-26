/*
 * codec_rle.c - RLE1 to RLE4.
 */
#include <stdlib.h>

#include "codec/sfc_core.h"

/* ================================================================== */
/* RLE1 (ended by ff ff) and RLE2 (no end mark) */
/* ================================================================== */

static void decode(struct sc_dec *d, int terminated)
{
	u8 cmd = 0, b = 0;

	while (d->run) {
		sc_dec_u8(d, &cmd);
		if (cmd < 0x80) {
			sc_dec_literal(d, cmd + 1u);
		} else {
			sc_dec_u8(d, &b);
			if (terminated && cmd == 0xff && b == 0xff &&
			    d->size != 0)
				break;
			sc_dec_fill(d, b, (cmd & 0x7fu) + 1);
		}
		if (!terminated && d->size >= d->max)
			d->run = 0;
	}
}

void sc_rle1_decode(struct sc_dec *d)
{
	decode(d, 1);
}

void sc_rle2_decode(struct sc_dec *d)
{
	decode(d, 0);
}

#define LITERAL_MAX 0x80u

static void encode(struct sc_enc *e, int terminated)
{
	while (e->ok && e->pos + 2 < e->n) {
		const u8 *cur = e->src + e->pos;
		u32 run = 0;

		if (cur[0] == cur[1])
			run = sc_run_length(cur, sc_min(e->n - e->pos, 0x80));
		if (run < 3) {
			e->pos++;
			if (e->pos - e->lit == LITERAL_MAX)
				sc_enc_short_literals(e, e->pos, LITERAL_MAX);
			continue;
		}
		sc_enc_short_literals(e, e->pos, LITERAL_MAX);
		/*
		 * ff ff is the end mark: the run is shortened by one byte.
		 */
		if (terminated && cur[0] == 0xff && run == 0x80 && e->size != 0)
			run--;
		sc_enc_put(e, 0x80 | (run - 1));
		sc_enc_put(e, cur[0]);
		e->pos += run;
		e->lit = e->pos;
	}
	sc_enc_short_literals(e, e->n, LITERAL_MAX);
	if (terminated)
		sc_enc_put16(e, 0xffff, 0);
}

/* RLE1: 0x80 bytes ff would be written ff ff, the end mark. */
static void rle_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	static const struct sc_cmd cmds[] = {
		SC_BYTES(0, 1, 0x80, 1, 1),
		SC_RUNS(1, 1, 0x7f, 2),
		SC_RUNS_OF(SC_ZERO, 1, 0x80, 0x80, 2),
		SC_RUNS_OF(SC_NOT_ZERO_FF, 1, 0x80, 0x80, 2),
		SC_RUNS_OF(SC_FF, 1, 0x80, 0x80, 2),
	};
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, cmds, arg ? 4 : 5); /* arg: RLE1 */
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == 0) {
			sc_enc_put(e, c.len - 1);
			sc_enc_block(e, p.s + c.at, c.len);
		} else {
			sc_enc_put(e, 0x80 | (c.len - 1));
			sc_enc_put(e, p.s[c.at]);
		}
	}
	if (arg)
		sc_enc_put16(e, 0xffff, 0);
}

static void encode_best(struct sc_enc *e, int terminated)
{
	if (e->smallest && e->n >= 2)
		sc_smallest(e, rle_best, (u32)terminated);
	else
		encode(e, terminated);
}

void sc_rle1_encode(struct sc_enc *e)
{
	encode_best(e, 1);
}

void sc_rle2_encode(struct sc_enc *e)
{
	encode_best(e, 0);
}

/* ================================================================== */
/* RLE3: by groups of 8, the most frequent byte + the exceptions */
/* ================================================================== */

void sc_rle3_decode(struct sc_dec *d)
{
	u8 mask = 0, common = 0, b = 0;

	if (d->fmt2 != 0)
		d->max = sc_min(d->max, d->fmt2);
	u32 total = d->fmt2 ? d->fmt2 : d->max;

	while (d->run && d->size < total) {
		sc_dec_u8(d, &mask);
		sc_dec_u8(d, &common);
		for (u32 bit = 0x80; bit != 0; bit >>= 1) {
			if (mask & bit) {
				sc_dec_u8(d, &b);
				sc_dec_put(d, b);
			} else {
				sc_dec_put(d, common);
			}
		}
	}
}

void sc_rle3_encode(struct sc_enc *e)
{
	u32 size = e->fmt2 ? e->fmt2 : e->n;
	u8 *src;

	src = size <= 0x7fffffffu ? sc_enc_padded_source(e, (size + 7) & ~7u) :
				    NULL;
	if (!src) {
		e->ok = 0;
		return;
	}
	for (u32 pos = 0; pos < size && e->ok; pos += 8) {
		const u8 *p = src + pos;
		u32 best = 0, common = 0, mask = 0;

		for (u32 i = 0; i < 8; i++) {
			u32 count = 0;

			for (u32 k = 0; k < 8; k++)
				count += p[k] == p[i];
			if (count > best) {
				best = count;
				common = p[i];
			}
		}
		for (u32 i = 0; i < 8; i++)
			if (p[i] != common)
				mask |= 0x80u >> i;
		sc_enc_put(e, mask);
		sc_enc_put(e, common);
		for (u32 i = 0; i < 8; i++)
			if (p[i] != common)
				sc_enc_put(e, p[i]);
	}
	free(src);
}

/* ================================================================== */
/* RLE4: a doubled byte is followed by the number of repetitions left */
/* ================================================================== */

void sc_rle4_decode(struct sc_dec *d)
{
	u32 total = sc_min(d->fmt2 ? d->fmt2 : d->max, SC_BLOCK_MAX);
	u8 previous = 0, b = 0, count = 0;
	int armed = 0;

	while (d->run && d->size < total) {
		sc_dec_u8(d, &b);
		if (armed && b == previous) {
			sc_dec_u8(d, &count);
			u32 n = count ? count : 0x10000u;

			while (n-- > 0 && d->run)
				sc_dec_put(d, b);
			armed = 0;
		} else {
			sc_dec_put(d, b);
			armed = 1;
		}
		previous = b;
	}
	d->size = sc_min(d->size, total);
}

void sc_rle4_encode(struct sc_enc *e)
{
	while (e->ok && e->pos + 1 < e->n) {
		const u8 *cur = e->src + e->pos;
		u32 run;

		if (cur[0] != cur[1]) {
			e->pos++;
			continue;
		}
		run = sc_run_length(cur, sc_min(e->n - e->pos, 0x100));
		sc_enc_block(e, e->src + e->lit, e->pos - e->lit);
		sc_enc_put(e, cur[0]);
		sc_enc_put(e, cur[0]);
		sc_enc_put(e, run - 1);
		e->pos += run;
		e->lit = e->pos;
	}
	sc_enc_block(e, e->src + e->lit, e->n - e->lit);
}
