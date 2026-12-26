/*
 * codec_lz5.c - LZ5 (Super Metroid): LZ1 with relative copies (6), and
 * complemented copies with an absolute (5) or relative (7) address.
 */
#include <string.h>

#include "codec/solar/solar.h"

enum { ABS = 4, INV, REL, INV_REL }; /* after the common types */

#define NEAR 0xffu /* distance of a relative copy */
/*
 * Past this, the header of a relative complemented copy would be 0xff, the end
 * mark.
 */
#define INV_REL_MAX 0x300u

static void copy_inverted(struct sc_dec *d, u32 src, u32 n)
{
	if (src >= SC_BLOCK_MAX || src + n > SC_BLOCK_MAX) {
		d->run = 0;
		return;
	}
	for (u32 i = 0; i < n; i++)
		sc_dec_put(d, (u8)~d->out[src + i]);
}

void sc_lz5_decode(struct sc_dec *d)
{
	struct sc_operands o = { 0, 0, 0 };

	while (d->run) {
		sc_dec_u8(d, &o.cmd);
		if (o.cmd == SC_CMD_END)
			break;

		u32 type, src, len = sc_dec_command(d, &o, &type);

		if (type <= SC_CMD_INC) {
			sc_dec_basic(d, &o, type, len);
			continue;
		}
		if (type == ABS || type == INV) {
			src = sc_dec_u16(d, 0);
		} else {
			sc_dec_u8(d, &o.a);
			src = d->size - o.a;
		}
		if (type == ABS || type == REL)
			sc_dec_copy(d, src, len);
		else
			copy_inverted(d, src, len);
	}
}

static void put_copy(struct sc_enc *e, u32 type, u32 len, u32 src, u32 dist)
{
	if (type == INV_REL) {
		/* This type only exists with a length on 10 bits. */
		sc_enc_put(e, 0xfc | ((len - 1) >> 8 & 3));
		sc_enc_put(e, len - 1);
	} else {
		sc_enc_command(e, type, len);
	}
	if (type == ABS || type == INV)
		sc_enc_put16(e, src, 0);
	else
		sc_enc_put(e, dist);
}

/* ------------------------------------------------------------------ */
/* Smallest result (SC_SMALLEST), costs in bytes */
/* ------------------------------------------------------------------ */

static const struct sc_cmd lz5_cmds[] = {
	SC_FORMS(SC_CMD_RAW, SC_LITERAL, 1, .per = 1),
	SC_FORMS(SC_CMD_RUN, SC_RUN, 2, .per = 0),
	SC_FORMS(SC_CMD_INC, SC_INC, 2, .per = 0),
	SC_FORMS(ABS, SC_COPY, 3, .dist = 0xffff),
	SC_FORMS(REL, SC_COPY, 2, .dist = NEAR),
	SC_FORMS(SC_CMD_ALT, SC_BY_HOOK, 3, .per = 0), /* 10 */
	SC_FORMS(INV, SC_BY_HOOK, 3, .per = 0), /* 12 */
	/* 14 */
	SC_HOOKED(INV_REL, 1, INV_REL_MAX, 3),
};

struct lz5_best {
	struct sc_matcher *inv; /* on complement(source) + source */
	u32 n, alt;
};

static void lz5_hook(struct sc_plan *p, u32 i, void *user)
{
	struct lz5_best *u = user;
	u32 src = 0, len;

	u->alt = sc_plan_alternate(p, i, u->alt);
	sc_plan_forms(p, i, lz5_cmds + 10, 2, u->alt, 0);

	sc_matcher_key(u->inv, i, -1);
	len = sc_matcher_find(u->inv, u->n + i, 0, &src);
	sc_plan_forms(p, i, lz5_cmds + 12, 2, len, src);
	len = sc_matcher_find(u->inv, u->n + i, (int32_t)i - (int32_t)NEAR,
			      &src);
	sc_plan_forms(p, i, lz5_cmds + 14, 1, len, src);
}

static struct sc_matcher *inverted_matcher(struct sc_job *j)
{
	u8 *x = sc_alloc(j, 2 * (size_t)j->n + 1);
	struct sc_matcher *m;

	for (u32 i = 0; i < j->n; i++) {
		x[i] = (u8)~j->src[i];
		x[j->n + i] = j->src[i];
	}
	m = sc_matcher_new(j, x, 2 * j->n);
	for (u32 i = 0; i < j->n; i++)
		sc_matcher_key(m, j->n + i, -1);
	return m;
}

static void lz5_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	struct lz5_best u = { inverted_matcher(j), j->n, 0 };
	struct sc_plan p;
	struct sc_step c;

	(void)arg;
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = lz5_hook;
	p.user = &u;
	sc_plan_add(&p, lz5_cmds, SC_COUNT(lz5_cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		if (c.tag <= SC_CMD_INC)
			sc_enc_basic(e, c.tag, c.len, p.s + c.at);
		else
			put_copy(e, c.tag, c.len, c.src, c.dist);
	}
	sc_enc_put(e, SC_CMD_END);
}

/* ------------------------------------------------------------------ */
/* Same choices as the DLL */
/* ------------------------------------------------------------------ */

/* Best copy of each type, from ABS to INV_REL; length 0: none. */
struct found {
	u32 len, src;
};

static void keep(struct found *f, u32 len, u32 src)
{
	if (len > f->len) {
		f->len = len;
		f->src = src;
	}
}

static void find_copies(const struct sc_enc *e, u32 max, struct found *found)
{
	const u8 *s = e->src, *cur = s + e->pos;

	for (u32 p = e->head[sc_pair(cur)]; p != SC_NIL && p < e->pos;
	     p = e->next[p]) {
		u32 len = sc_match(s + p, cur, 2, max);

		if (len > 3)
			keep(&found[ABS], len, p);
		if (len > 2 && e->pos - p <= NEAR)
			keep(&found[REL], len, p);
		if (found[REL].len == max)
			break;
	}
}

static void find_inverted(const struct sc_enc *e, u32 max, struct found *found)
{
	const u8 *s = e->src, *cur = s + e->pos;

	for (u32 p = e->head[~sc_pair(cur) & 0xffff]; p != SC_NIL && p < e->pos;
	     p = e->next[p]) {
		u32 len = 2;

		while (len < max && (u8)~s[p + len] == cur[len])
			len++;
		if (len < 4)
			continue;
		keep(&found[INV], len, p);
		if (e->pos - p <= NEAR)
			keep(&found[INV_REL], sc_min(len, INV_REL_MAX), p);
		if (found[INV_REL].len == max)
			break;
	}
}

/*
 * Copy to use, or 0 if a fill is better. Order and thresholds imposed by binary
 * compatibility. Cost in bytes: run, ramp and relative copy 2; alternation,
 * absolute copies and relative complemented copy 3. Hence the + 1 when a 3-byte
 * command is compared with a 2-byte one.
 */
static u32 choose_copy(const struct found *c, const struct sc_fills *f,
		       u32 margin)
{
	u32 fixed = c[ABS].len, rel = c[REL].len, inv = c[INV].len,
	    inv_rel = c[INV_REL].len;
	/* length that a 3-byte copy must exceed */
	u32 least = sc_max(sc_max(f->run, f->inc) + 1, f->alt);

	if (fixed > rel + margin && fixed > least && fixed > inv &&
	    fixed > inv_rel)
		return ABS;
	if (rel > f->run && rel >= f->alt && rel > f->inc && rel >= inv &&
	    rel >= inv_rel)
		return REL;
	if (inv > least && inv >= inv_rel)
		return INV;
	return inv_rel > least ? INV_REL : 0;
}

void sc_lz5_encode(struct sc_enc *e)
{
	if (e->smallest && e->n >= 2) {
		sc_smallest(e, lz5_best, 0);
		return;
	}
	/* Format2 & 1: allows absolute copies one byte shorter. */
	u32 margin = (e->fmt2 & 1) ? 0 : 1;

	if (!sc_enc_index(e, 0))
		return;

	while (e->ok && e->pos + 3 <= e->n) {
		const u8 *cur = e->src + e->pos;
		u32 max = sc_min(e->n - e->pos, SC_CMD_LONGEST), type, len;
		struct found c[INV_REL + 1] = { { 0, 0 } };
		struct sc_fills f = sc_find_fills(cur, max);

		find_copies(e, max, c);
		if (c[REL].len != max)
			find_inverted(e, max, c);
		if (!c[ABS].len && !c[REL].len && !c[INV].len &&
		    !c[INV_REL].len && !f.run && !f.alt && !f.inc) {
			sc_enc_command_skip(e, SC_CMD_LONGEST);
			continue;
		}

		sc_enc_command_literals(e, e->pos, SC_CMD_LONGEST);
		type = choose_copy(c, &f, margin);
		if (type) {
			len = c[type].len;
			put_copy(e, type, len, c[type].src,
				 e->pos - c[type].src);
		} else {
			len = sc_enc_fill(e, &f, cur);
		}
		sc_enc_advance(e, len);
	}
	sc_enc_command_literals(e, e->n, SC_CMD_LONGEST);
	sc_enc_put(e, SC_CMD_END);
}
