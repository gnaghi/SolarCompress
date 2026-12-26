/*
 * codec_lz3.c - LZ3 (Pokémon Gold/Silver) and LZ19.
 *
 * Same command structure as LZ2, with normal (4), bit-reversed (5) or backwards
 * (6) copies. In LZ3 the source can be relative (1 byte, bit 7 set) or absolute
 * (2 bytes, < 0x8000), and type 3 produces zeros. In LZ19 the source is always
 * absolute, type 3 is a ramp as in LZ2, and the length of type 2 counts pairs
 * of bytes.
 */
#include <string.h>

#include "codec/solar/solar.h"

enum { ZEROS = 3 }; /* LZ3: in place of SC_CMD_INC */
enum { FORWARD = 4, BITS, BACKWARD }; /* types of the copies */

static void decode_copy(struct sc_dec *d, struct sc_operands *o, u32 type,
			u32 len, int lz19)
{
	u32 src;

	sc_dec_u8(d, &o->a);
	if (!lz19 && (o->a & 0x80)) {
		src = d->size - (o->a & 0x7f) - 1;
	} else {
		sc_dec_u8(d, &o->b);
		src = (u32)o->a << 8 | o->b;
	}
	/* type 7: never produced, seen in the DLL */
	if (type == BITS)
		sc_dec_copy_reversed_bits(d, src, len);
	else if (type == BACKWARD || (type == 7 && !lz19))
		sc_dec_copy_backward(d, src, len);
	else
		sc_dec_copy(d, src, len);
}

static void decode(struct sc_dec *d, int lz19)
{
	struct sc_operands o = { 0, 0, 0 };

	while (d->run) {
		sc_dec_u8(d, &o.cmd);
		if (o.cmd == SC_CMD_END)
			break;

		u32 type, len = sc_dec_command(d, &o, &type);

		if (type >= FORWARD)
			decode_copy(d, &o, type, len, lz19);
		else if (type == ZEROS && !lz19)
			sc_dec_fill(d, 0, len);
		else if (type == SC_CMD_ALT && lz19)
			sc_dec_basic(d, &o, type, len * 2);
		else
			sc_dec_basic(d, &o, type, len);
	}
}

void sc_lz3_decode(struct sc_dec *d)
{
	decode(d, 0);
}

void sc_lz19_decode(struct sc_dec *d)
{
	decode(d, 1);
}

/* ------------------------------------------------------------------ */

struct match {
	u32 abs_len, abs_src; /* best copy with an absolute address */
	u32 rel_len, rel_src; /* best copy at a distance <= 0x80 */
};

/* Pair of bytes with which the source of a copy starts. */
static u32 source_key(const u8 *cur, u32 kind)
{
	if (kind == FORWARD)
		return sc_pair(cur);
	if (kind == BITS)
		return sc_reverse_bits(cur[0]) | (u32)sc_reverse_bits(cur[1])
							 << 8;
	return cur[1] | (u32)cur[0] << 8;
}

/* Length of the copy made from p; two bytes are already checked. */
static u32 copy_length(const u8 *s, u32 p, const u8 *cur, u32 kind, u32 max)
{
	u32 len = 2;

	if (kind == FORWARD)
		return sc_match(s + p, cur, 2, max);
	if (kind == BITS) {
		while (len < max && sc_reverse_bits(s[p + len]) == cur[len])
			len++;
		return len;
	}
	max = sc_min(max, p + 1);
	while (len < max && s[p - len] == cur[len])
		len++;
	return len;
}

/* Finds the best copy of a given kind; LZ19 only has absolute ones. */
static struct match search(struct sc_enc *e, u32 kind, u32 max, int lz19)
{
	const u8 *s = e->src, *cur = s + e->pos;
	int fresh = e->pos == e->lit; /* no pending literal */
	struct match m = { 0, 0, 0, 0 };
	u32 back = kind == BACKWARD;

	for (u32 i = e->head[source_key(cur, kind)];
	     i != SC_NIL && i + back < e->pos; i = e->next[i]) {
		u32 p = i + back, len = copy_length(s, p, cur, kind, max);

		if ((lz19 || p < 0x8000) && len > m.abs_len &&
		    (len > 3 || (len > 2 && fresh))) {
			m.abs_len = len;
			m.abs_src = p;
		}
		if (!lz19 && e->pos - p <= 0x80 && len > m.rel_len &&
		    (len > 2 || fresh)) {
			m.rel_len = len;
			m.rel_src = p;
			if (len == max)
				break;
		}
	}
	return m;
}

/*
 * The three kinds, stored from m[0] on; no need to try the next ones when a
 * copy covers everything.
 */
static void search_all(struct sc_enc *e, u32 max, int lz19, struct match *m)
{
	memset(m, 0, 3 * sizeof(*m));
	for (u32 k = 0; k < 3; k++) {
		m[k] = search(e, FORWARD + k, max, lz19);
		if ((lz19 ? m[k].abs_len : m[k].rel_len) == max)
			break;
	}
}

static void put_absolute(struct sc_enc *e, u32 type, u32 len, u32 src)
{
	sc_enc_command(e, type, len);
	sc_enc_put16(e, src, 1);
}

static void put_relative(struct sc_enc *e, u32 type, u32 len, u32 src)
{
	sc_enc_command(e, type, len);
	sc_enc_put(e, (e->pos - src - 1) | 0x80);
}

/* A lone zero fits in one byte (command 3) instead of two. */
static void lz3_flush(struct sc_enc *e, u32 end)
{
	if (end - e->lit == 1 && e->src[e->lit] == 0) {
		sc_enc_command(e, ZEROS, 1);
		e->lit = end;
	} else {
		sc_enc_command_literals(e, end, SC_CMD_LONGEST);
	}
}

/* ------------------------------------------------------------------ */
/* Smallest result (SC_SMALLEST), costs in bytes */
/* ------------------------------------------------------------------ */

/* After the common types; the relative copies follow the absolute ones. */
enum { B_ABS = FORWARD, B_BITS, B_BACK, B_REL, B_BITS_REL, B_BACK_REL, B_ZERO };

/* Commands tried by best_hook: same order in both formats. */
#define B_HOOKED                                                       \
	SC_FORMS(B_BITS, SC_BY_HOOK, 3, .per = 0), /* 0 */             \
		SC_FORMS(B_BACK, SC_BY_HOOK, 3, .per = 0), /* 2 */     \
		SC_FORMS(B_BITS_REL, SC_BY_HOOK, 2, .per = 0), /* 4 */ \
		SC_FORMS(B_BACK_REL, SC_BY_HOOK, 2, .per = 0) /* 6 */

static const struct sc_cmd lz3_cmds[] = {
	B_HOOKED,
	SC_FORMS(SC_CMD_ALT, SC_BY_HOOK, 3, .per = 0), /* 8 */
	SC_FORMS(SC_CMD_RAW, SC_LITERAL, 1, .per = 1),
	SC_FORMS(B_ZERO, SC_RUN, 1, .when = SC_ZERO),
	SC_FORMS(SC_CMD_RUN, SC_RUN, 2, .per = 0),
	SC_FORMS(B_ABS, SC_COPY, 3, .dist = 0xffff),
	SC_FORMS(B_REL, SC_COPY, 2, .dist = 0x80),
};

static const struct sc_cmd lz19_cmds[] = {
	B_HOOKED,
	/* 8: the length counts pairs of bytes */
	{ .tag = SC_CMD_ALT,
	  .src = SC_BY_HOOK,
	  .step = 2,
	  .min = 2,
	  .max = 0x40,
	  .cost = 3 },
	{ .tag = SC_CMD_ALT,
	  .src = SC_BY_HOOK,
	  .step = 2,
	  .min = 0x42,
	  .max = 0x800,
	  .cost = 4 },
	SC_FORMS(SC_CMD_RAW, SC_LITERAL, 1, .per = 1),
	SC_FORMS(SC_CMD_RUN, SC_RUN, 2, .per = 0),
	SC_FORMS(SC_CMD_INC, SC_INC, 2, .per = 0),
	SC_FORMS(B_ABS, SC_COPY, 3, .dist = 0xffff),
};

struct lz3_best {
	const struct sc_cmd *cmds;
	int lz19;
	struct sc_matcher *bits; /* on reversed_bits(source) + source */
	struct sc_matcher *back; /* on reversed_source + source */
	u32 n, alt;
};

static void best_hook(struct sc_plan *p, u32 i, void *user)
{
	struct lz3_best *u = user;
	u32 src = 0, len, n = u->n;

	u->alt = sc_plan_alternate(p, i, u->alt);
	sc_plan_forms(p, i, u->cmds + 8, 2, u->lz19 ? u->alt & ~1u : u->alt, 0);

	sc_matcher_key(u->bits, i, -1);
	len = sc_matcher_find(u->bits, n + i, 0, &src);
	sc_plan_forms(p, i, u->cmds + 0, 2, len, src);
	if (!u->lz19) {
		len = sc_matcher_find(u->bits, n + i, (int32_t)i - 0x80, &src);
		sc_plan_forms(p, i, u->cmds + 4, 2, len, src);
	}

	/* Backwards: position q of the source is stored at n - 1 - q. */
	sc_matcher_key(u->back, n - 1 - i, -1);
	len = sc_matcher_find(u->back, n + i, 0, &src);
	src = n - 1 - src;
	sc_plan_forms(p, i, u->cmds + 2, 2, sc_min(len, src + 1), src);
	if (!u->lz19) {
		len = sc_matcher_find(u->back, n + i, (int32_t)i - 0x80, &src);
		src = n - 1 - src;
		sc_plan_forms(p, i, u->cmds + 6, 2, sc_min(len, src + 1), src);
	}
}

/* Prepares the searches for bit-reversed and backwards copies. */
static void best_matchers(struct sc_job *j, struct lz3_best *u)
{
	u32 n = j->n;
	u8 *x = sc_alloc(j, 2 * (size_t)n + 1),
	   *y = sc_alloc(j, 2 * (size_t)n + 1);

	for (u32 i = 0; i < n; i++) {
		x[i] = sc_reverse_bits(j->src[i]);
		y[i] = j->src[n - 1 - i];
		x[n + i] = j->src[i];
		y[n + i] = j->src[i];
	}
	u->bits = sc_matcher_new(j, x, 2 * n);
	u->back = sc_matcher_new(j, y, 2 * n);
	for (u32 i = 0; i < n; i++) {
		sc_matcher_key(u->bits, n + i, -1);
		sc_matcher_key(u->back, n + i, -1);
		sc_matcher_key(u->back, i, (int32_t)(n - 1 - i));
	}
}

static void best_encode(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	struct lz3_best u = {
		arg ? lz19_cmds : lz3_cmds, arg != 0, NULL, NULL, j->n, 0
	};
	struct sc_plan p;
	struct sc_step c;

	best_matchers(j, &u);
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = best_hook;
	p.user = &u;
	sc_plan_add(&p, u.cmds,
		    u.lz19 ? SC_COUNT(lz19_cmds) : SC_COUNT(lz3_cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		e->pos = c.at;
		if (c.tag == B_ZERO)
			sc_enc_command(e, ZEROS, c.len);
		else if (c.tag >= B_REL)
			put_relative(e, c.tag - B_REL + FORWARD, c.len, c.src);
		else if (c.tag >= B_ABS)
			put_absolute(e, c.tag, c.len, c.src);
		else if (c.tag == SC_CMD_ALT && u.lz19)
			sc_enc_basic(e, c.tag, c.len / 2, p.s + c.at);
		else
			sc_enc_basic(e, c.tag, c.len, p.s + c.at);
	}
	sc_enc_put(e, SC_CMD_END);
}

/* ------------------------------------------------------------------ */
/* Same choices as the DLL */
/* ------------------------------------------------------------------ */

/* Chosen copy; type 0: a fill is better. */
struct copy {
	u32 type, len, src;
	int relative;
};

static struct copy copy_of(const struct match *m, u32 kind, int relative)
{
	struct copy c = { kind, relative ? m->rel_len : m->abs_len,
			  relative ? m->rel_src : m->abs_src, relative };
	return c;
}

/*
 * Order and thresholds imposed by binary compatibility. `abs_floor` and
 * `rel_floor` are the lengths to exceed to be better than a fill; >= or > tells
 * which copy wins if equal.
 */
static struct copy lz3_choose(const struct match *m, u32 abs_floor,
			      u32 rel_floor)
{
	const struct match *f = m, *b = m + 1, *r = m + 2;
	struct copy none = { 0, 0, 0, 0 };

	if (f->abs_len > f->rel_len && f->abs_len >= b->abs_len &&
	    f->abs_len > b->rel_len && f->abs_len >= r->abs_len &&
	    f->abs_len > r->rel_len && f->abs_len > abs_floor)
		return copy_of(f, FORWARD, 0);
	if (f->rel_len >= b->abs_len && f->rel_len >= b->rel_len &&
	    f->rel_len >= r->abs_len && f->rel_len >= r->rel_len &&
	    f->rel_len > rel_floor)
		return copy_of(f, FORWARD, 1);
	if (b->abs_len > b->rel_len && b->abs_len > r->abs_len &&
	    b->abs_len > r->rel_len + 1 && b->abs_len > abs_floor)
		return copy_of(b, BITS, 0);
	if (b->rel_len > r->abs_len && b->rel_len > r->rel_len &&
	    b->rel_len > rel_floor)
		return copy_of(b, BITS, 1);
	if (r->abs_len > r->rel_len && r->abs_len > abs_floor)
		return copy_of(r, BACKWARD, 0);
	return r->rel_len > rel_floor ? copy_of(r, BACKWARD, 1) : none;
}

/* LZ3 fills: here `inc` counts the zeros. */
static struct sc_fills lz3_fills(const u8 *cur, u32 max, int fresh)
{
	struct sc_fills f = { 0, 0, 0 };
	u32 len;

	if (cur[0] != cur[1]) {
		len = sc_alternate_length(cur, max);
		if (len > 3 || (len > 2 && fresh))
			f.alt = len;
		return f;
	}
	len = sc_run_length(cur, max);
	if (cur[0] == 0)
		f.inc = len;
	else if (len > 2 || fresh)
		f.run = len;
	return f;
}

static int nothing_found(const struct match *m, const struct sc_fills *f)
{
	for (u32 k = 0; k < 3; k++)
		if (m[k].abs_len || m[k].rel_len)
			return 0;
	return !f->run && !f->alt && !f->inc;
}

static void lz3_step(struct sc_enc *e)
{
	const u8 *cur = e->src + e->pos;
	u32 max = sc_min(e->n - e->pos, SC_CMD_LONGEST), len;
	struct sc_fills f = lz3_fills(cur, max, e->pos == e->lit);
	struct match m[3];
	struct copy c;

	search_all(e, max, 0, m);
	if (nothing_found(m, &f)) {
		e->pos++;
		if (e->pos - e->lit == SC_CMD_LONGEST)
			lz3_flush(e, e->pos);
		return;
	}

	/*
	 * Cost in bytes: zeros 1, run and relative copy 2, alternation and
	 * absolute copy 3.
	 */
	lz3_flush(e, e->pos);
	c = lz3_choose(m, sc_max(sc_max(f.run + 1, f.alt), f.inc + 2),
		       sc_max(sc_max(f.run, f.alt ? f.alt - 1 : 0), f.inc + 1));
	len = c.len;
	if (c.type && c.relative)
		put_relative(e, c.type, len, c.src);
	else if (c.type)
		put_absolute(e, c.type, len, c.src);
	else if (f.run || f.alt)
		len = sc_enc_fill(e, &f, cur);
	else
		sc_enc_command(e, ZEROS, len = f.inc);
	sc_enc_advance(e, len);
}

void sc_lz3_encode(struct sc_enc *e)
{
	/*
	 * Past 0x8000 bytes, the address of the absolute copies would have to
	 * be bounded.
	 */
	if (e->smallest && e->n >= 2 && e->n <= 0x8000) {
		sc_smallest(e, best_encode, 0);
		return;
	}
	if (!sc_enc_index(e, 0))
		return;
	while (e->ok && e->pos + 2 <= e->n)
		lz3_step(e);
	if (!e->ok)
		return;
	lz3_flush(e, e->n);
	sc_enc_put(e, SC_CMD_END);
}

static struct sc_fills lz19_fills(const u8 *cur, u32 left, int fresh)
{
	u32 max = sc_min(left, SC_CMD_LONGEST), len;
	struct sc_fills f = { 0, 0, 0 };

	if (cur[1] == (u8)(cur[0] + 1)) {
		len = sc_ramp_length(cur, max, 1);
		if (len > 2 || fresh)
			f.inc = len;
	}
	if (cur[0] == cur[1]) {
		len = sc_run_length(cur, max);
		if (len > 2 || fresh)
			f.run = len;
	} else {
		/* counted in pairs of bytes */
		len = sc_alternate_length(cur, sc_min(left, 0x800)) & ~1u;
		if (len > 3)
			f.alt = len;
	}
	return f;
}

/* Longest copy if it exceeds `least`, at a cost of 3 bytes. */
static struct copy lz19_choose(const struct match *m, u32 least)
{
	const struct match *f = m, *b = m + 1, *r = m + 2;
	struct copy none = { 0, 0, 0, 0 };

	if (f->abs_len > least && f->abs_len >= b->abs_len &&
	    f->abs_len >= r->abs_len)
		return copy_of(f, FORWARD, 0);
	if (b->abs_len > least && b->abs_len > r->abs_len)
		return copy_of(b, BITS, 0);
	return r->abs_len > least ? copy_of(r, BACKWARD, 0) : none;
}

static void lz19_step(struct sc_enc *e)
{
	const u8 *cur = e->src + e->pos;
	u32 left = e->n - e->pos, len;
	struct sc_fills f = lz19_fills(cur, left, e->pos == e->lit);
	struct match m[3];
	struct copy c;

	search_all(e, sc_min(left, SC_CMD_LONGEST), 1, m);
	if (nothing_found(m, &f)) {
		sc_enc_command_skip(e, SC_CMD_LONGEST);
		return;
	}

	sc_enc_command_literals(e, e->pos, SC_CMD_LONGEST);
	c = lz19_choose(m, sc_max(sc_max(f.run, f.inc) + 1, f.alt));
	len = c.len;
	if (c.type)
		put_absolute(e, c.type, len, c.src);
	else if (!f.run && f.alt)
		sc_enc_basic(e, SC_CMD_ALT, (len = f.alt) / 2, cur);
	else
		len = sc_enc_fill(e, &f, cur);
	sc_enc_advance(e, len);
}

void sc_lz19_encode(struct sc_enc *e)
{
	if (e->smallest && e->n >= 2) {
		sc_smallest(e, best_encode, 1);
		return;
	}
	if (!sc_enc_index(e, 0))
		return;
	while (e->ok && e->pos + 2 <= e->n)
		lz19_step(e);
	sc_enc_command_literals(e, e->n, SC_CMD_LONGEST);
	sc_enc_put(e, SC_CMD_END);
}
