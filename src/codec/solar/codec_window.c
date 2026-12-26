/*
 * codec_window.c - LZ10, LZ11, LZ12 and LZ21: copies located by an absolute
 * index in a circular window whose starting position is fixed.
 */
#include <stdlib.h>
#include <string.h>

#include "codec/solar/solar.h"
#include "codec/sfc_formats.h"

/* Window index -> position in the output (may be "negative"). */
static u32 window_source(u32 size, u32 start, u32 mask, u32 index)
{
	u32 cur = (start + size) & mask;
	u32 dist = index < cur ? cur - index : cur + mask + 1 - index;

	return size - dist;
}

/* Distance -> window index. */
static u32 window_index(u32 pos, u32 start, u32 mask, u32 dist)
{
	return (start + pos - dist) & mask;
}

/*
 * LZ11 and LZ21: groups of eight items, 16-bit copies whose high byte shares
 * its bits between the index and the length (`len_bits`).
 */
static void decode_groups(struct sc_dec *d, u32 total, u32 start, u32 mask,
			  u32 len_bits)
{
	u32 len_mask = (1u << len_bits) - 1;
	u8 a = 0, b = 0;

	while (d->run) {
		int literal = (int)sc_dec_flag_lsb(d);

		sc_dec_u8(d, &a);
		if (literal) {
			sc_dec_put(d, a);
		} else {
			sc_dec_u8(d, &b);
			u32 index = a | (u32)b >> len_bits << 8;

			sc_dec_copy_window(
				d, window_source(d->size, start, mask, index),
				(b & len_mask) + 3, 0);
		}
		sc_dec_check_total(d, total);
	}
}

/* ================================================================== */
/* LZ10: bit stream, window of 256 bytes */
/* ================================================================== */

#define LZ10_START 0xefu
#define LZ10_FILL 0x20

static u32 read_bits(struct sc_dec *d, u32 n)
{
	u32 v = 0;

	while (n-- > 0)
		v = v << 1 | sc_dec_flag_msb(d);
	return v;
}

void sc_lz10_decode(struct sc_dec *d)
{
	u32 total = sc_dec_u16(d, 0);

	if (total == 0)
		total = SC_BLOCK_MAX;
	while (d->run) {
		if (sc_dec_flag_msb(d)) {
			sc_dec_put(d, (u8)read_bits(d, 8));
		} else {
			u32 index = read_bits(d, 8), len = read_bits(d, 4) + 2;

			sc_dec_copy_window(d,
					   window_source(d->size, LZ10_START,
							 0xff, index),
					   len, LZ10_FILL);
		}
		sc_dec_check_total(d, total);
	}
}

static void put_bits(struct sc_enc *e, u32 v, u32 n)
{
	while (n-- > 0) {
		e->flag = e->flag << 1 | (v >> n & 1);
		if (++e->nbits == 8) {
			sc_enc_put(e, e->flag);
			e->flag = 0;
			e->nbits = 0;
		}
	}
}

static void lz10_literals(struct sc_enc *e, u32 end)
{
	while (e->lit < end)
		put_bits(e, 0x100u | e->src[e->lit++], 9);
}

static void lz10_copy(struct sc_enc *e, u32 at, u32 dist, u32 len)
{
	put_bits(e, 0, 1);
	put_bits(e, window_index(at, LZ10_START, 0xff, dist), 8);
	put_bits(e, len - 2, 4);
}

static void lz10_finish(struct sc_enc *e)
{
	while (e->nbits != 0)
		put_bits(e, 1, 1);
}

/*
 * The initial window would be usable, but the DLL never draws from it in LZ10
 * and LZ11: neither do we.
 */
static void lz10_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	struct sc_plan p;
	struct sc_step c;

	(void)arg;
	sc_plan_lzss(&p, j, 0, 2, 0x11, 0x100, 13);
	sc_enc_put16(e, e->n, 0);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == 0)
			put_bits(e, 0x100u | p.s[c.at], 9);
		else
			lz10_copy(e, c.at - p.start, c.dist, c.len);
	}
	lz10_finish(e);
}

void sc_lz10_encode(struct sc_enc *e)
{
	if (e->smallest && e->n >= 2) {
		sc_smallest(e, lz10_best, 0);
		return;
	}
	if (!sc_enc_index(e, 0))
		return;
	sc_enc_put16(e, e->n, 0);
	while (e->ok && e->pos + 2 <= e->n) {
		u32 pos = e->pos, max = sc_min(e->n - pos, 0x11), src = 0;
		u32 len = sc_enc_find(e, pos, max,
				      pos > 0x100 ? pos - 0x100 : 0, 2, &src);
		if (len == 0) {
			e->pos++;
			continue;
		}
		lz10_literals(e, pos);
		lz10_copy(e, pos, pos - src, len);
		sc_enc_advance(e, len);
	}
	lz10_literals(e, e->n);
	lz10_finish(e);
}

/* ================================================================== */
/* LZ11: window of 2 KB */
/* ================================================================== */

#define LZ11_START 0x7deu

void sc_lz11_decode(struct sc_dec *d)
{
	u32 total = sc_dec_u16(d, 0);

	sc_dec_u16(d, 0); /* high part of the size, ignored */
	if (total == 0)
		d->run = 0;
	decode_groups(d, total, LZ11_START, 0x7ff, 5);
}

static u32 lz11_code(u32 at, u32 dist, u32 len)
{
	u32 index = window_index(at, LZ11_START, 0x7ff, dist);

	return (index & 0xff) | (index & 0x700) << 5 | (len - 3) << 8;
}

static const struct sc_groups lz11 = { 0x22, 0x800, 0, lz11_code,
				       sc_groups_find };

static void lz11_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	(void)arg;
	sc_enc_put16(e, e->n, 0);
	sc_enc_put16(e, 0, 0);
	sc_groups_best(j, e, &lz11);
	sc_enc_group_finish(e);
}

void sc_lz11_encode(struct sc_enc *e)
{
	sc_groups_encode16(e, &lz11, 4, lz11_best);
}

/* ================================================================== */
/* LZ12: window of 1 KB, compressed size first */
/* ================================================================== */

#define LZ12_START 0x3dfu

void sc_lz12_decode(struct sc_dec *d)
{
	u32 end = d->pos;
	u8 cmd = 0, a = 0;

	end += sc_dec_u16(d, 0);
	while (d->run && d->pos < end) {
		sc_dec_u8(d, &cmd);
		if (cmd < 0x80) {
			sc_dec_u8(d, &a);
			u32 index = (cmd & 3u) << 8 | a;

			sc_dec_copy_window(d,
					   window_source(d->size, LZ12_START,
							 0x3ff, index),
					   (cmd >> 2) + 2u, 0);
		} else if (cmd < 0xa0) {
			sc_dec_literal(d, cmd & 0x1f);
		} else if (cmd < 0xc0) {
			for (u32 i = 0; i < (cmd & 0x1fu) + 2; i++) {
				sc_dec_put(d, 0);
				sc_dec_u8(d, &a);
				sc_dec_put(d, a);
			}
		} else if (cmd < 0xe0) {
			sc_dec_u8(d, &a);
			sc_dec_fill(d, a, (cmd & 0x1fu) + 2);
		} else {
			sc_dec_fill(d, 0, (cmd & 0x1fu) + 2);
		}
	}
	if (d->run && d->pos > end)
		d->size = 0;
}

static void lz12_literals(struct sc_enc *e, u32 end)
{
	u32 n = end - e->lit;

	if (n != 0) {
		sc_enc_put(e, 0x80 | n);
		sc_enc_block(e, e->src + e->lit, n);
		e->lit = end;
	}
}

/* What each command would produce; 0: nothing. */
struct lz12_found {
	u32 copy, src;
	u32 zeros, run;
	u32 pairs; /* a zero byte, then any byte, etc. */
};

static struct lz12_found lz12_find(struct sc_enc *e)
{
	const u8 *cur = e->src + e->pos;
	u32 left = e->n - e->pos, max = sc_min(left, 0x21);
	struct lz12_found f = { 0, 0, 0, 0, 0 };

	f.copy = sc_enc_find(e, e->pos, max,
			     e->pos > 0x3ff ? e->pos - 0x3ff : 0, 3, &f.src);
	if (cur[0] == cur[1])
		*(cur[0] == 0 ? &f.zeros : &f.run) = sc_run_length(cur, max);
	if (cur[0] == 0) {
		u32 limit = sc_min(left, 0x42);

		f.pairs = 2;
		while (f.pairs + 1 < limit && cur[f.pairs] == 0)
			f.pairs += 2;
		if (f.pairs < 4)
			f.pairs = 0;
	}
	return f;
}

/*
 * Emits the command that saves the most bytes and returns the length produced,
 * or 0. Order and thresholds imposed by binary compatibility.
 */
static u32 lz12_put(struct sc_enc *e, const struct lz12_found *f)
{
	const u8 *cur = e->src + e->pos;
	u32 copy = f->copy ? f->copy - 1 : 0,
	    zeros = f->zeros ? f->zeros - 1 : 0, pairs = f->pairs / 2;

	if (!copy && !zeros && !f->run && !pairs)
		return 0;
	lz12_literals(e, e->pos);
	if (copy > zeros && copy > f->run && copy > pairs) {
		u32 index = window_index(e->pos, LZ12_START, 0x3ff,
					 e->pos - f->src);

		sc_enc_put(e, index >> 8 | (f->copy - 2) << 2);
		sc_enc_put(e, index);
		return f->copy;
	}
	if (zeros && zeros >= f->run && zeros >= pairs) {
		sc_enc_put(e, 0xe0 | (f->zeros - 2));
		return f->zeros;
	}
	if (f->run && f->run >= pairs) {
		sc_enc_put(e, 0xc0 | (f->run - 2));
		sc_enc_put(e, cur[0]);
		return f->run;
	}
	sc_enc_put(e, 0xa0 | (pairs - 2));
	for (u32 i = 1; i < f->pairs; i += 2)
		sc_enc_put(e, cur[i]);
	return f->pairs;
}

void sc_lz12_encode(struct sc_enc *e)
{
	static const struct sc_sfc best = { SC_LZ12, NULL,   sc_konami_1_encode,
					    NULL,    0x8000, 1 };

	if (e->fmt2 != 0 || e->smallest) {
		sc_sfc_encode(&best, e);
		return;
	}
	if (!sc_enc_index(e, 0))
		return;
	e->size = 2;
	while (e->ok && e->pos + 2 <= e->n) {
		struct lz12_found f = lz12_find(e);
		u32 len = lz12_put(e, &f);

		if (len != 0) {
			sc_enc_advance(e, len);
			continue;
		}
		e->pos++;
		if (e->pos - e->lit == 0x1f)
			lz12_literals(e, e->pos);
	}
	lz12_literals(e, e->n);
	if (e->size > 0xffff) { /* the DLL then writes an unreadable block */
		e->ok = 0;
		return;
	}
	e->out[0] = (u8)e->size;
	e->out[1] = (u8)(e->size >> 8);
}

/* ================================================================== */
/* LZ21: window of 1 KB; the decompressed size is in Format2 */
/* ================================================================== */

#define LZ21_START 0x3beu
#define LZ21_WINDOW 0x400u

void sc_lz21_decode(struct sc_dec *d)
{
	if (d->fmt2 != 0)
		decode_groups(d, d->fmt2, LZ21_START, 0x3ff, 6);
}

static u32 lz21_code(u32 at, u32 dist, u32 len)
{
	u32 index = window_index(at, LZ21_START, 0x3ff, dist);

	return (index & 0xff) | (index & 0x300) << 6 | (len - 3) << 8;
}

/* The game and the DLL draw from the zeros of the initial window. */
static const struct sc_groups lz21 = { 0x42, LZ21_WINDOW, 0x42, lz21_code,
				       sc_groups_find };

static void lz21_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	u32 size = e->fmt2 ? e->fmt2 : e->n;
	u8 *buf;

	(void)arg;
	if (size > SC_BLOCK_MAX)
		sc_fail(j);
	buf = sc_alloc(j, size + 1);
	memcpy(buf, j->src, sc_min(size, j->n));
	j->src = buf;
	j->n = size;
	sc_groups_best(j, e, &lz21);
	sc_enc_group_finish(e);
}

void sc_lz21_encode(struct sc_enc *e)
{
	const u8 *original = e->src;
	u32 size = e->fmt2 ? e->fmt2 : e->n;
	u8 *buf;

	if (e->smallest && e->n >= 2) {
		sc_smallest(e, lz21_best, 0);
		return;
	}

	buf = size <= 0x7fffffffu ? calloc(1, LZ21_WINDOW + (size_t)size) :
				    NULL;
	if (!buf) {
		e->ok = 0;
		return;
	}
	/* The initial window, filled with zeros, can be used as a source. */
	memcpy(buf + LZ21_WINDOW, original, sc_min(size, e->n));
	e->src = buf;
	e->n = size + LZ21_WINDOW;
	e->pos = LZ21_WINDOW;
	e->lit = LZ21_WINDOW;
	/* Only its part located after LZ21_START is usable. */
	if (sc_enc_index(e, LZ21_START)) {
		sc_groups_encode(e, &lz21);
		sc_enc_group_finish(e);
	}
	e->src = original;
	free(buf);
}
