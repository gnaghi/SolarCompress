/*
 * codec_lz8.c - LZ8, LZ13 and LZ14: groups of 8 items preceded by a flag byte
 * (low bit first), copies coded on 16 bits.
 */
#include <string.h>

#include "codec/solar/solar.h"

/* ================================================================== */
/* LZ8 */
/* ================================================================== */

void sc_lz8_decode(struct sc_dec *d)
{
	u8 a = 0, b = 0;
	u32 end = sc_dec_u16(d, 1);

	end += d->pos;
	while (d->run && d->pos < end) {
		u32 literal = sc_dec_flag_lsb(d);

		if (d->pos >= end)
			break;
		sc_dec_u8(d, &a);
		if (literal) {
			sc_dec_put(d, a);
			continue;
		}
		if (d->pos >= end)
			break;
		sc_dec_u8(d, &b);
		sc_dec_copy(d, d->size - (a | (b & 0xf0u) << 4),
			    (b & 0xfu) + 3);
	}
}

static u32 lz8_code(u32 at, u32 dist, u32 len)
{
	(void)at;
	return (dist & 0xff) | (dist & 0xf00) << 4 | (len - 3) << 8;
}

static const struct sc_groups lz8 = { 0x12, 0xfff, 0, lz8_code,
				      sc_groups_find_lazy };

/* Last group, then size of the compressed data. */
static void lz8_finish(struct sc_enc *e)
{
	if (e->nbits != 0)
		sc_enc_group_flush(e);
	e->out[0] = (u8)((e->size - 2) >> 8);
	e->out[1] = (u8)(e->size - 2);
}

static void lz8_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	(void)arg;
	e->size = 2;
	sc_groups_best(j, e, &lz8);
	lz8_finish(e);
}

void sc_lz8_encode(struct sc_enc *e)
{
	if (e->smallest && e->n >= 2) {
		sc_smallest(e, lz8_best, 0);
		return;
	}
	if (!sc_enc_index(e, 0))
		return;
	e->size = 2;
	sc_groups_encode(e, &lz8);
	lz8_finish(e);
}

/* ================================================================== */
/* LZ13: chained blocks holding a variable number of flags */
/* ================================================================== */

/* State specific to the LZ13 decoder. */
struct lz13 {
	u32 base; /* origin of the block offsets */
	u32 block_end;
	u32 left; /* flags left */
	u32 flags;
};

static int lz13_next_block(struct sc_dec *d, struct lz13 *z)
{
	u8 head = 0;

	if (d->pos > z->block_end) {
		d->run = 0;
		d->size = 0;
		return 0;
	}
	sc_dec_u8(d, &head);
	z->left = head & 0x3f;
	if (z->left == 0) {
		d->run = 0;
		return 0;
	}
	z->block_end = sc_dec_u16(d, 0) + z->base;
	if (z->block_end < d->pos) {
		d->run = 0;
		d->size = 0;
		return 0;
	}
	return 1;
}

static u32 lz13_flag(struct sc_dec *d, struct lz13 *z)
{
	while (z->left == 0) {
		u8 b = (u8)z->flags;

		z->left = 8;
		if (d->pos >= z->block_end && !lz13_next_block(d, z))
			return 0;
		sc_dec_u8(d, &b);
		z->flags = b;
		if (b != 0)
			break;
		/* Zero byte: eight literals at once. */
		sc_dec_literal(d, 8);
		z->left = 0;
		if (!d->run)
			return 0;
	}
	u32 r = z->flags & 1;

	z->flags >>= 1;
	z->left--;
	return r;
}

void sc_lz13_decode(struct sc_dec *d)
{
	struct lz13 z = { d->pos, 0, 0, 0 };
	u32 mode, resume, first = sc_dec_u16(d, 0);
	u8 a = (u8)first; /* value kept if `mode` is outside the file */

	z.block_end = first + z.base + 2;
	resume = d->pos;
	sc_seek(z.block_end);
	sc_read(&a, 1);
	mode = a >> 6;
	sc_seek(resume);

	while (d->run) {
		u32 copy = lz13_flag(d, &z);

		if (!d->run)
			break;
		if (copy) {
			u32 v = sc_dec_u16(d, 0);

			if (mode == 0)
				sc_dec_copy(d, d->size - (v & 0xfff),
					    (v >> 12) + 3);
			else
				sc_dec_copy(d, d->size - (v & 0x7ff),
					    (v >> 11) + 3);
		} else {
			sc_dec_u8(d, &a);
			sc_dec_put(d, a);
		}
	}
}

/*
 * Fills in the offset left blank in the header of the current block. That of
 * the very first one (block == 0) is counted from the byte that follows it, the
 * others from the start.
 */
static void lz13_patch(struct sc_enc *e, u32 block)
{
	u32 v = e->size - (block == 0 ? 2 : 0);

	e->out[block] = (u8)v;
	e->out[block + 1] = (u8)(v >> 8);
}

static void lz13_block(struct sc_enc *e, u32 *block, u32 mode, u32 count)
{
	lz13_patch(e, *block);
	/*
	 * The mode is only read in the first block; the DLL writes 1 in the
	 * following ones.
	 */
	if (*block != 0 && mode == 0)
		mode = 1;
	sc_enc_put(e, mode << 6 | count);
	*block = e->size;
	sc_enc_put16(e, 0, 0);
}

#define BLOCK_FLAGS_MAX 0x3fu /* 6-bit counter */
/* below this, the DLL does not open a block of literals */
#define RAW_BLOCK_MIN 0x18u

/*
 * The literals complete the current group; if many are left, a separate block
 * saves them the flag bytes.
 */
static void lz13_literals(struct sc_enc *e, u32 *block, u32 mode, u32 end)
{
	if (e->lit < end) {
		while (e->nbits != 8 && e->lit < end) {
			sc_enc_flag_lsb(e, 0);
			sc_enc_pend(e, e->src[e->lit++]);
		}
		u32 n = end - e->lit;

		if (n > RAW_BLOCK_MIN && e->flag != 0) {
			/* 8: the current group */
			n = sc_min(n, BLOCK_FLAGS_MAX - 8);
			lz13_block(e, block, mode, n + 8);
			for (u32 i = 0; i < n; i++)
				sc_enc_pend(e, e->src[e->lit++]);
			sc_enc_group_flush(e);
		}
	}
	sc_enc_flagged_literals(e, end, 0);
}

/* Lengths and distances of the two modes. */
static const struct sc_groups lz13_modes[2] = {
	{ 0x12, 0xfff, 0, NULL, sc_groups_find_lazy },
	{ 0x22, 0x7ff, 0, NULL, sc_groups_find_lazy },
};

static void lz13_copy(struct sc_enc *e, u32 *block, u32 mode, u32 dist, u32 len)
{
	u32 v = dist | (len - 3) << (mode ? 11 : 12);

	lz13_literals(e, block, mode, e->pos);
	sc_enc_flag_lsb(e, 1);
	sc_enc_pend(e, v);
	sc_enc_pend(e, v >> 8);
	sc_enc_advance(e, len);
}

static void lz13_finish(struct sc_enc *e, u32 *block, u32 mode)
{
	if (!e->ok)
		return;
	lz13_literals(e, block, mode, e->n);
	if (e->nbits != 0) {
		lz13_block(e, block, mode, e->nbits);
		sc_enc_group_finish(e);
	}
	lz13_patch(e, *block);
	sc_enc_put(e, mode << 6);
}

static void lz13_encode_mode(struct sc_enc *e, u32 mode)
{
	const struct sc_groups *g = &lz13_modes[mode];
	u32 block = 0;

	sc_enc_restart(e, 2);
	while (e->ok && e->pos + 3 <= e->n) {
		u32 dist = 0, len = g->find(e, g, &dist);

		if (len == 0)
			e->pos++;
		else
			lz13_copy(e, &block, mode, dist, len);
	}
	lz13_finish(e, &block, mode);
}

/* Same output as lz13_encode_mode, with copies chosen by the plan. */
static void lz13_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	const struct sc_groups *g = &lz13_modes[arg];
	u32 block = 0;
	struct sc_plan p;
	struct sc_step c;

	sc_plan_lzss(&p, j, 0, 3, g->longest, g->window, 17);
	sc_enc_restart(e, 2);
	while (sc_plan_next(&p, &c) && e->ok) {
		if (c.tag == 0)
			continue;
		e->pos = c.at;
		lz13_copy(e, &block, arg, c.dist, c.len);
	}
	lz13_finish(e, &block, arg);
}

void sc_lz13_encode(struct sc_enc *e)
{
	struct sc_trials t;
	int started = sc_trials_start(&t);

	for (u32 mode = 0; started && mode < 2; mode++) {
		if (e->smallest && e->n >= 2)
			sc_smallest(e, lz13_best, mode);
		else if (sc_enc_index(e, 0)) /* each pass consumes it */
			lz13_encode_mode(e, mode);
		sc_trials_offer(&t, e, mode);
	}
	sc_trials_finish(&t, e);
}

/* ================================================================== */
/* LZ14 */
/* ================================================================== */

/* Copy whose source may start before the data. */
static void lz14_copy(struct sc_dec *d, u32 dist, u32 len)
{
	if (dist > d->size) {
		/* The window is filled with zeros at the start. */
		u32 zeros = sc_min(((dist - d->size - 1) & 0xff) + 1, len);

		for (u32 i = 0; i < zeros; i++)
			sc_dec_put(d, 0);
		len -= zeros;
		dist = d->size;
	}
	if (len != 0)
		sc_dec_copy(d, d->size - dist, len);
}

void sc_lz14_decode(struct sc_dec *d)
{
	u32 total = sc_dec_u16(d, 0);
	u8 a = 0;

	while (d->run) {
		if (sc_dec_flag_lsb(d)) {
			sc_dec_u8(d, &a);
			sc_dec_put(d, a);
		} else {
			u32 v = sc_dec_u16(d, 0);

			lz14_copy(d, v >> 4, (v & 0xf) + 3);
		}
		sc_dec_check_total(d, total);
	}
}

static u32 lz14_code(u32 at, u32 dist, u32 len)
{
	(void)at;
	return dist << 4 | (len - 3);
}

/* A run of zeros can also come from the initial window. */
static u32 lz14_find(struct sc_enc *e, const struct sc_groups *g, u32 *dist)
{
	const u8 *cur = e->src + e->pos;
	u32 max = sc_min(e->n - e->pos, g->longest), zeros,
	    len = sc_groups_find(e, g, dist);

	if (len == max || cur[0] != 0 || cur[1] != 0)
		return len;
	zeros = sc_run_length(cur, max);
	/* The distance must fit in 12 bits. */
	if (zeros < 3 || zeros <= len || e->pos + zeros > g->window)
		return len;
	*dist = e->pos + zeros;
	return zeros;
}

/* The 18 zeros before the data are those of the initial window. */
static const struct sc_groups lz14 = { 0x12, 0xfff, 0x12, lz14_code,
				       lz14_find };

static void lz14_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	(void)arg;
	sc_enc_put16(e, e->n, 0);
	sc_groups_best(j, e, &lz14);
	sc_enc_group_finish(e);
}

void sc_lz14_encode(struct sc_enc *e)
{
	sc_groups_encode16(e, &lz14, 2, lz14_best);
}
