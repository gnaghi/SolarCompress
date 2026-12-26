/*
 * solar_tools.c - plan of minimum cost and multiple trials of the formats of
 * this directory.
 */
#include <stdlib.h>
#include <string.h>

#include "codec/solar/solar.h"

void sc_plan_lzss(struct sc_plan *p, struct sc_job *j, u32 pad, u32 min,
		  u32 max, u32 dist, u32 copy_cost)
{
	struct sc_cmd cmds[2] = {
		SC_BYTES(0, 1, 1, 9, 0),
		SC_COPIES(1, min, max, copy_cost, dist),
	};

	sc_plan_init(p, j, j->src, j->n, pad, 0);
	sc_plan_add(p, cmds, 2);
	sc_plan_solve(p);
}

void sc_plan_forms(struct sc_plan *p, u32 i, const struct sc_cmd *c, u32 n,
		   u32 len, u32 src)
{
	for (; n > 0; n--, c++)
		sc_plan_try(p, i, c, c->min, sc_min(c->max, len), src);
}

u32 sc_plan_alternate(const struct sc_plan *p, u32 i, u32 next)
{
	u32 left = p->n - i;

	return left > 2 && p->s[i] == p->s[i + 2] ? next + 1 : sc_min(left, 2);
}

int sc_trials_start(struct sc_trials *t)
{
	t->size = SC_NIL;
	t->mode = 0;
	t->out = malloc(SC_BLOCK_MAX);
	return t->out != NULL;
}

void sc_trials_offer(struct sc_trials *t, const struct sc_enc *e, u32 mode)
{
	if (!e->ok || e->size >= t->size)
		return;
	t->size = e->size;
	t->mode = mode;
	memcpy(t->out, e->out, e->size);
}

int sc_trials_finish(struct sc_trials *t, struct sc_enc *e)
{
	e->ok = t->out && t->size != SC_NIL;
	if (e->ok) {
		e->size = t->size;
		memcpy(e->out, t->out, t->size);
	}
	free(t->out);
	return e->ok;
}

void sc_enc_restart(struct sc_enc *e, u32 header)
{
	e->ok = 1;
	e->pos = 0;
	e->lit = 0;
	e->size = header;
	e->npend = 0;
	e->nbits = 0;
	e->flag = 0;
}
