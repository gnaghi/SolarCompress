/*
 * codec_lz7.c - LZ7: six possible splits between length and distance; the
 * encoder tries them all and keeps the smallest result.
 *
 * Header: mode (0 to 5), zero, decompressed size on 16 big-endian bits (hence
 * 0xffff bytes at most).
 */
#include "codec/solar/solar.h"

void sc_lz7_decode(struct sc_dec *d)
{
	u8 mode = 0, zero = 0, cmd = 0, a = 0;
	u32 total;

	sc_dec_u8(d, &mode);
	if (mode > 5)
		return;
	sc_dec_u8(d, &zero);
	if (zero != 0)
		return;
	total = sc_dec_u16(d, 1);

	while (d->run) {
		sc_dec_u8(d, &cmd);
		if (cmd < 0x80) {
			sc_dec_literal(d, cmd + 1u);
		} else {
			u32 dist = cmd & (0x1fu >> mode);
			u32 len = (cmd & 0x7fu) >> (5 - mode);

			sc_dec_u8(d, &a);
			sc_dec_copy(d, d->size - (dist << 8 | a) - 1, len + 3);
		}
		if (d->size >= total)
			d->run = 0;
	}
}

#define LITERAL_MAX 0x80u
#define HEADER_LENGTH 4u

static void put_copy(struct sc_enc *e, u32 mode, u32 dist, u32 len)
{
	sc_enc_put(e, 0x80 | (len - 3) << (5 - mode) | (dist - 1) >> 8);
	sc_enc_put(e, dist - 1);
}

/* The longest copy; at equal length, the nearest. */
static u32 find(const struct sc_enc *e, u32 longest, u32 window, u32 *dist)
{
	const u8 *cur = e->src + e->pos;
	u32 max = sc_min(e->n - e->pos, longest), best = 0;

	for (u32 p = e->head[sc_pair(cur)]; p != SC_NIL && p < e->pos;
	     p = e->next[p]) {
		u32 len;

		if (e->pos - p > window)
			continue;
		len = sc_match(e->src + p, cur, 2, max);
		if (len > 2 && len >= best) {
			best = len;
			*dist = e->pos - p;
		}
	}
	return best;
}

static void encode_mode(struct sc_enc *e, u32 mode)
{
	e->pos = 0;
	e->lit = 0;
	e->size = HEADER_LENGTH; /* filled in by sc_lz7_encode */
	while (e->ok && e->pos + 3 <= e->n) {
		u32 dist = 0,
		    len = find(e, (4u << mode) + 2, 0x2000u >> mode, &dist);

		if (len == 0) {
			e->pos++;
			if (e->pos - e->lit == LITERAL_MAX)
				sc_enc_short_literals(e, e->pos, LITERAL_MAX);
			continue;
		}
		sc_enc_short_literals(e, e->pos, LITERAL_MAX);
		put_copy(e, mode, dist, len);
		sc_enc_advance(e, len);
	}
	sc_enc_short_literals(e, e->n, LITERAL_MAX);
}

/* The six modes, each with the plan of minimum cost (in bytes). */
static void lz7_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	u32 best_cost = SC_NIL, best_mode = 0;
	struct sc_plan p;
	struct sc_step c;

	(void)arg;
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	for (u32 pass = 0; pass < 7; pass++) {
		u32 mode = pass < 6 ? pass : best_mode;
		struct sc_cmd cmds[2] = {
			SC_BYTES(0, 1, LITERAL_MAX, 1, 1),
			SC_COPIES(1, 3, (4u << mode) + 2, 2, 0x2000u >> mode),
		};
		sc_plan_clear(&p);
		sc_plan_add(&p, cmds, 2);
		sc_plan_solve(&p);
		if (sc_plan_cost(&p) < best_cost) {
			best_cost = sc_plan_cost(&p);
			best_mode = mode;
		}
	}
	sc_enc_put(e, best_mode);
	sc_enc_put(e, 0);
	sc_enc_put16(e, e->n, 1);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == 0) {
			sc_enc_put(e, c.len - 1);
			sc_enc_block(e, p.s + c.at, c.len);
		} else {
			put_copy(e, best_mode, c.dist, c.len);
		}
	}
}

void sc_lz7_encode(struct sc_enc *e)
{
	struct sc_trials t;

	if (e->smallest && e->n >= 2 && e->n < SC_BLOCK_MAX) {
		sc_smallest(e, lz7_best, 0);
		return;
	}
	if (e->n >= SC_BLOCK_MAX || !sc_enc_index(e, 0)) {
		e->ok = 0;
		return;
	}
	e->ok = sc_trials_start(&t);
	/* A single index is enough: encode_mode does not modify it. */
	for (u32 mode = 0; mode < 6 && e->ok; mode++) {
		encode_mode(e, mode);
		sc_trials_offer(&t, e, mode);
	}
	if (!e->ok) /* a mode that overflows makes everything fail */
		t.size = SC_NIL;
	if (!sc_trials_finish(&t, e))
		return;
	e->out[0] = (u8)t.mode;
	e->out[1] = 0;
	e->out[2] = (u8)(e->n >> 8);
	e->out[3] = (u8)e->n;
}
