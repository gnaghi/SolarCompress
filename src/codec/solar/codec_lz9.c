/*
 * codec_lz9.c - LZ9: bytes < 0x80 are direct literals; the others consume a
 * flag (high bit first) that tells them from a copy.
 */
#include "codec/solar/solar.h"

void sc_lz9_decode(struct sc_dec *d)
{
	u32 total = sc_dec_u16(d, 0), left = 8;
	u8 flags = 0, a = 0, b = 0, c = 0;

	sc_dec_u8(d, &flags);
	while (d->run) {
		sc_dec_u8(d, &a);
		if (a < 0x80) {
			sc_dec_put(d, a);
			if (d->size >= total)
				break;
			continue;
		}

		u32 copy = flags & 0x80;

		flags = (u8)(flags << 1);
		left--;
		if (!copy) {
			sc_dec_put(d, a);
		} else {
			u32 dist, len;

			sc_dec_u8(d, &b);
			dist = (a & 0x7fu) << 8 | (b & 0xf0u);
			if ((b & 0xf) == 0) {
				sc_dec_u8(d, &c);
				len = (c & 0x3fu) + 3;
				dist = 0x2000 - (dist >> 2 | c >> 6);
			} else {
				len = (b & 0xfu) + 2;
				dist = 0x800 - (dist >> 4);
			}
			sc_dec_copy(d, d->size - dist, len);
		}
		if (d->size >= total)
			break;
		if (left == 0) {
			sc_dec_u8(d, &flags);
			left = 8;
		}
	}
}

static void put_flag(struct sc_enc *e, u32 bit)
{
	e->flag |= bit << (7 - e->nbits);
	if (++e->nbits == 8)
		sc_enc_group_flush(e);
}

static void put_literals(struct sc_enc *e, u32 end)
{
	while (e->lit < end) {
		u8 b = e->src[e->lit++];

		sc_enc_pend(e, b);
		if (b & 0x80)
			put_flag(e, 0);
	}
}

/* Near (2 bytes) or far (3 bytes) copy, and its flag. */
static void put_copy(struct sc_enc *e, int far, u32 dist, u32 len)
{
	u32 v = (far ? 0x2000 : 0x800) - dist;

	if (far) {
		sc_enc_pend(e, (v >> 6 & 0x7f) | 0x80);
		sc_enc_pend(e, (v & 0x3c) << 2);
		sc_enc_pend(e, (v & 3) << 6 | (len - 3));
	} else {
		sc_enc_pend(e, (v >> 4 & 0x7f) | 0x80);
		sc_enc_pend(e, (v & 0xf) << 4 | (len - 2));
	}
	put_flag(e, 1);
}

struct lz9_match {
	u32 far_len, far_src; /* distance <= 0x2000, coded on 3 bytes */
	u32 near_len, near_src; /* distance <= 0x800, coded on 2 bytes */
};

/* Only one of the two kinds is kept: the other length is set to zero. */
static struct lz9_match search(struct sc_enc *e, u32 pos)
{
	const u8 *cur = e->src + pos;
	struct lz9_match m = { 0, 0, 0, 0 };
	u32 max = sc_min(e->n - pos, 0x42),
	    min_pos = pos > 0x2000 ? pos - 0x2000 : 0;

	if (max < 3)
		return m;
	for (u32 p = sc_enc_first_candidate(e, pos, min_pos);
	     p != SC_NIL && p < pos; p = e->next[p]) {
		u32 len = sc_match(e->src + p, cur, 2, max);

		if (len > 2 && len > m.near_len && pos - p <= 0x800) {
			m.near_len = sc_min(len, 0x11);
			m.near_src = p;
		}
		if (len > 3 && len > m.far_len) {
			m.far_len = len;
			m.far_src = p;
			if (len == max)
				break;
		}
	}
	if (m.far_len > m.near_len + 1)
		m.near_len = 0;
	else
		m.far_len = 0;
	return m;
}

/* The same search, unless the next position offers better. */
static struct lz9_match search_lazy(struct sc_enc *e)
{
	struct lz9_match m = search(e, e->pos), none = { 0, 0, 0, 0 }, next;

	if ((!m.far_len && !m.near_len) || m.far_len + 1 > 0x42)
		return m;
	next = search(e, e->pos + 1);
	if (m.far_len &&
	    (next.far_len > m.far_len || next.near_len >= m.far_len))
		return none;
	if (m.near_len && next.near_len > m.near_len)
		return none;
	return m;
}

/* Costs in bits. A literal >= 0x80 consumes one more flag. */
static const struct sc_cmd lz9_cmds[] = {
	SC_HOOKED(0, 1, 1, 8),
	SC_HOOKED(0, 1, 1, 9),
	SC_COPIES(1, 3, 0x11, 17, 0x800),
	SC_COPIES(2, 3, 0x42, 25, 0x2000),
};

static void lz9_hook(struct sc_plan *p, u32 i, void *user)
{
	(void)user;
	sc_plan_try(p, i, &lz9_cmds[p->s[i] >> 7], 1, 1, 0);
}

static void lz9_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	struct sc_plan p;
	struct sc_step c;

	(void)arg;
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = lz9_hook;
	sc_plan_add(&p, lz9_cmds, SC_COUNT(lz9_cmds));
	sc_plan_solve(&p);
	sc_enc_put16(e, e->n, 0);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == 0) {
			sc_enc_pend(e, p.s[c.at]);
			if (p.s[c.at] & 0x80)
				put_flag(e, 0);
		} else {
			put_copy(e, c.tag == 2, c.dist, c.len);
		}
	}
	if (e->npend != 0)
		sc_enc_group_flush(e);
}

void sc_lz9_encode(struct sc_enc *e)
{
	if (e->n >= SC_BLOCK_MAX) { /* size on 16 bits */
		e->ok = 0;
		return;
	}
	if (e->smallest && e->n >= 2) {
		sc_smallest(e, lz9_best, 0);
		return;
	}
	if (!sc_enc_index(e, 0))
		return;
	sc_enc_put16(e, e->n, 0);
	while (e->ok && e->pos + 3 <= e->n) {
		struct lz9_match m = search_lazy(e);
		u32 len = m.far_len ? m.far_len : m.near_len,
		    src = m.far_len ? m.far_src : m.near_src;

		if (len == 0) {
			e->pos++;
			continue;
		}
		put_literals(e, e->pos);
		put_copy(e, m.far_len != 0, e->pos - src, len);
		sc_enc_advance(e, len);
	}
	put_literals(e, e->n);
	if (e->npend != 0)
		sc_enc_group_flush(e);
}
