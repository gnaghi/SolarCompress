/*
 * solar_groups.c - groups of eight items with flags: LZ8, LZ11, LZ14 and LZ21.
 */
#include "codec/solar/solar.h"

#define COPY_MIN 3u

static u32 find_at(struct sc_enc *e, const struct sc_groups *g, u32 pos,
		   u32 *src)
{
	return sc_enc_find(e, pos, sc_min(e->n - pos, g->longest),
			   pos > g->window ? pos - g->window : 0, COPY_MIN,
			   src);
}

u32 sc_groups_find(struct sc_enc *e, const struct sc_groups *g, u32 *dist)
{
	u32 src = 0, len = find_at(e, g, e->pos, &src);

	*dist = e->pos - src;
	return len;
}

u32 sc_groups_find_lazy(struct sc_enc *e, const struct sc_groups *g, u32 *dist)
{
	u32 len = sc_groups_find(e, g, dist), next = e->pos + 1, unused;

	if (len == 0 || len + 1 > g->longest)
		return len;
	if (sc_min(e->n - next, g->longest) >= COPY_MIN &&
	    find_at(e, g, next, &unused) > len)
		return 0;
	return len;
}

static void put_copy(struct sc_enc *e, u32 code)
{
	sc_enc_flag_lsb(e, 0);
	sc_enc_pend(e, code);
	sc_enc_pend(e, code >> 8);
}

void sc_groups_encode(struct sc_enc *e, const struct sc_groups *g)
{
	while (e->ok && e->pos + COPY_MIN <= e->n) {
		u32 dist = 0, len = g->find(e, g, &dist);

		if (len == 0) {
			e->pos++;
			continue;
		}
		sc_enc_flagged_literals(e, e->pos, 1);
		put_copy(e, g->code(e->pos, dist, len));
		sc_enc_advance(e, len);
	}
	sc_enc_flagged_literals(e, e->n, 1);
}

void sc_groups_best(struct sc_job *j, struct sc_enc *e,
		    const struct sc_groups *g)
{
	struct sc_plan p;
	struct sc_step c;

	sc_plan_lzss(&p, j, g->pad, COPY_MIN, g->longest, g->window, 17);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == 0) {
			sc_enc_flag_lsb(e, 1);
			sc_enc_pend(e, p.s[c.at]);
		} else {
			put_copy(e, g->code(c.at - p.start, c.dist, c.len));
		}
	}
}

void sc_groups_encode16(struct sc_enc *e, const struct sc_groups *g, u32 header,
			sc_smallest_fn *best)
{
	if (e->n >= SC_BLOCK_MAX) {
		e->ok = 0;
		return;
	}
	if (e->smallest && e->n >= 2) {
		sc_smallest(e, best, 0);
		return;
	}
	if (!sc_enc_index(e, 0))
		return;
	sc_enc_put16(e, e->n, 0);
	while (e->size < header)
		sc_enc_put(e, 0);
	sc_groups_encode(e, g);
	sc_enc_group_finish(e);
}
