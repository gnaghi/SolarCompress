/*
 * codec_lz4.c - LZ4: 0x00-0xef literal, 0xf0-0xff sixteen specialized commands.
 */
#include <stdlib.h>
#include <string.h>

#include "codec/solar/solar.h"

/*
 * Repeats `fixed` given bytes, followed by a byte read each time if `mixed`.
 * *last keeps the last byte read.
 */
static void decode_pattern(struct sc_dec *d, const u8 *p, u32 fixed, int mixed,
			   u32 times, u8 *last)
{
	while (times-- > 0) {
		for (u32 k = 0; k < fixed; k++)
			sc_dec_put(d, p[k]);
		if (mixed) {
			sc_dec_u8(d, last);
			sc_dec_put(d, *last);
		}
	}
}

/* v += step, on 16 bits, signed step. */
static void decode_word_ramp(struct sc_dec *d, u32 v, u8 step, u32 times)
{
	for (; times > 0; times--, v += step < 0x80 ? step : 0xff00u | step) {
		sc_dec_put(d, (u8)v);
		sc_dec_put(d, (u8)(v >> 8));
	}
}

static void decode_command(struct sc_dec *d, u8 cmd, const u8 *p, u8 *last)
{
	u32 n = p[0], a = p[1];

	switch (cmd) {
	case 0x0: /* repeated nibble */
		sc_dec_fill(d, (u8)(n >> 4), (n & 0xf) + 3);
		break;
	case 0x1: /* repeated byte */
		sc_dec_fill(d, (u8)a, n + 4);
		break;
	case 0x2: /* two alternating nibbles */
		sc_dec_alternate(d, a & 0xf, (u8)(a >> 4), (n + 2) * 2);
		break;
	case 0x3: /* two alternating bytes */
	case 0x4: /* three repeated bytes */
		decode_pattern(d, p + 1, cmd - 1u, 0, n + 2, last);
		break;
	case 0x5: /* 1, 2 or 3 fixed bytes + 1 literal */
	case 0x6:
	case 0x7:
		decode_pattern(d, p + 1, cmd - 4u, 1, n + 9 - cmd, last);
		break;
	case 0x8: /* arithmetic sequences */
	case 0x9:
		sc_dec_ramp(d, (u8)a, cmd == 0x8 ? 1 : 0xff, n + 4);
		break;
	case 0xa:
		sc_dec_ramp(d, (u8)a, p[2], n + 5);
		break;
	case 0xb:
		decode_word_ramp(d, sc_pair(p + 1), p[3], n + 3);
		break;
	case 0xc: /* copies */
		sc_dec_copy(d, d->size - ((a & 0xf) << 8 | n) - 1,
			    (a >> 4) + 4);
		break;
	case 0xd:
		sc_dec_copy(d, d->size - n - 1, a + 0x14);
		break;
	default:
		sc_dec_copy(d, d->size - ((n & 0xf0) >> 1) - 8, (n & 0xf) + 3);
		break;
	}
}

void sc_lz4_decode(struct sc_dec *d)
{
	/* operands of each command */
	static const u8 count[] = {
		1, 2, 2, 3, 4, 2, 3, 4, 2, 2, 3, 4, 2, 2, 1
	};
	u8 cmd = 0, p[4] = { 0 }, last = 0;

	while (d->run) {
		sc_dec_u8(d, &cmd);
		if (cmd < 0xf0) {
			sc_dec_literal(d, cmd + 1u);
			continue;
		}
		if (cmd == 0xff)
			break;
		cmd &= 0xf;
		for (u32 k = 0; k < count[cmd]; k++)
			sc_dec_u8(d, &p[k]);
		decode_command(d, cmd, p, &last);
	}
}

/* ------------------------------------------------------------------ */
/* Commands */
/* ------------------------------------------------------------------ */

#define LITERAL_MAX 0xf0u

enum {
	B_RAW,
	B_NIBBLE,
	B_RUN,
	B_NIBBLE2,
	B_PAIR,
	B_TRIPLE,
	B_MIX2,
	B_MIX3,
	B_MIX4,
	B_UP,
	B_DOWN,
	B_STEP,
	B_WSTEP,
	B_COPY,
	B_LONG_COPY,
	B_TILE,
	B_COUNT
};

/*
 * Limits and cost in bytes of each command. sc_lz4_encode depends on the order:
 * at equal gain, the first one wins.
 */
static const struct sc_cmd lz4_cmds[] = {
	[B_RAW] = SC_BYTES(B_RAW, 1, 0xf0, 1, 1),
	[B_NIBBLE] = SC_HOOKED(B_NIBBLE, 3, 0x12, 2),
	[B_RUN] = SC_RUNS(B_RUN, 4, 0x103, 3),
	[B_NIBBLE2] = { .tag = B_NIBBLE2,
			.src = SC_BY_HOOK,
			.step = 2,
			.min = 4,
			.max = 0x202,
			.cost = 3 },
	[B_PAIR] = { .tag = B_PAIR,
		     .src = SC_BY_HOOK,
		     .step = 2,
		     .min = 4,
		     .max = 0x202,
		     .cost = 4 },
	[B_TRIPLE] = { .tag = B_TRIPLE,
		       .src = SC_BY_HOOK,
		       .step = 3,
		       .min = 6,
		       .max = 0x303,
		       .cost = 5 },
	/* F5 a x, F6 a b x, F7 a b c x: one variable byte per repetition */
	[B_MIX2] = { .tag = B_MIX2,
		     .src = SC_EVEN,
		     .step = 2,
		     .per = 1,
		     .min = 8,
		     .max = 0x206,
		     .cost = 3 },
	[B_MIX3] = { .tag = B_MIX3,
		     .src = SC_BY_HOOK,
		     .step = 3,
		     .per = 1,
		     .min = 9,
		     .max = 0x306,
		     .cost = 4 },
	[B_MIX4] = { .tag = B_MIX4,
		     .src = SC_BY_HOOK,
		     .step = 4,
		     .per = 1,
		     .min = 8,
		     .max = 0x404,
		     .cost = 5 },
	[B_UP] = { .tag = B_UP,
		   .src = SC_INC,
		   .min = 4,
		   .max = 0x103,
		   .cost = 3 },
	[B_DOWN] = { .tag = B_DOWN,
		     .src = SC_DEC,
		     .min = 4,
		     .max = 0x103,
		     .cost = 3 },
	[B_STEP] = SC_HOOKED(B_STEP, 5, 0x104, 4),
	[B_WSTEP] = { .tag = B_WSTEP,
		      .src = SC_BY_HOOK,
		      .step = 2,
		      .min = 6,
		      .max = 0x204,
		      .cost = 5 },
	/* distance >= 2: the games copy by words */
	[B_COPY] = SC_COPIES2(B_COPY, 4, 0x13, 3, 0x1000),
	[B_LONG_COPY] = SC_COPIES2(B_LONG_COPY, 0x14, 0x113, 3, 0x100),
	[B_TILE] = SC_HOOKED(B_TILE, 3, 0x12, 2),
};

/* F5, F6 or F7: period - 1 fixed bytes, then a variable one per repetition. */
static void put_mix(struct sc_enc *e, const u8 *s, u32 n, u32 period)
{
	sc_enc_put(e, 0xf3 + period);
	/* repetitions, at least 4, 3 or 2 */
	sc_enc_put(e, n / period - (6 - period));
	sc_enc_block(e, s, period - 1);
	for (u32 k = period - 1; k < n; k += period)
		sc_enc_put(e, s[k]);
}

/* Command code, then number of repetitions, then fixed bytes. */
static void put_fill(struct sc_enc *e, u32 code, u32 count, const u8 *s,
		     u32 fixed)
{
	sc_enc_put(e, code);
	sc_enc_put(e, count);
	sc_enc_block(e, s, fixed);
}

/* Command `tag` producing the n bytes s; dist is used by copies. */
static void put_command(struct sc_enc *e, u32 tag, const u8 *s, u32 n, u32 dist)
{
	switch (tag) {
	case B_RAW:
		sc_enc_put(e, n - 1);
		sc_enc_block(e, s, n);
		break;
	case B_NIBBLE:
		sc_enc_put(e, 0xf0);
		sc_enc_put(e, (u32)s[0] << 4 | (n - 3));
		break;
	case B_RUN:
		put_fill(e, 0xf1, n - 4, s, 1);
		break;
	case B_NIBBLE2:
		put_fill(e, 0xf2, n / 2 - 2, s, 0);
		sc_enc_put(e, (u32)s[1] << 4 | s[0]);
		break;
	case B_PAIR:
		put_fill(e, 0xf3, n / 2 - 2, s, 2);
		break;
	case B_TRIPLE:
		put_fill(e, 0xf4, n / 3 - 2, s, 3);
		break;
	case B_MIX2:
	case B_MIX3:
	case B_MIX4:
		put_mix(e, s, n, tag - B_MIX2 + 2);
		break;
	case B_UP:
	case B_DOWN:
		put_fill(e, tag == B_UP ? 0xf8 : 0xf9, n - 4, s, 1);
		break;
	case B_STEP:
		put_fill(e, 0xfa, n - 5, s, 1);
		sc_enc_put(e, (u8)(s[1] - s[0]));
		break;
	case B_WSTEP:
		put_fill(e, 0xfb, n / 2 - 3, s, 2);
		sc_enc_put(e, sc_pair(s + 2) - sc_pair(s));
		break;
	case B_COPY:
		sc_enc_put(e, 0xfc);
		sc_enc_put(e, dist - 1);
		sc_enc_put(e, (n - 4) << 4 | (dist - 1) >> 8);
		break;
	case B_LONG_COPY:
		sc_enc_put(e, 0xfd);
		sc_enc_put(e, dist - 1);
		sc_enc_put(e, n - 0x14);
		break;
	default:
		sc_enc_put(e, 0xfe);
		sc_enc_put(e, (dist - 8) * 2 | (n - 3));
		break;
	}
}

/* ------------------------------------------------------------------ */
/* Second pass */
/* ------------------------------------------------------------------ */

/*
 * Length (multiple of period) of a pattern in which the first `fixed` bytes of
 * each period are constant.
 */
static u32 pattern_length(const u8 *p, u32 max, u32 period, u32 fixed)
{
	u32 n = period;

	while (n + period <= max && memcmp(p + n, p, fixed) == 0)
		n += period;
	return n;
}

/*
 * Size in bytes of the command in[0] >= 0xf0; *made receives the space
 * produced.
 */
static u32 command_size(const u8 *in, u32 *made)
{
	u32 n = in[1];

	switch (in[0] & 0xf) {
	case 0x0:
		*made = (n & 0xf) + 3;
		return 2;
	case 0x1:
		*made = n + 4;
		return 3;
	case 0x2:
		*made = n * 2 + 4;
		return 3;
	case 0x3:
		*made = n * 2 + 4;
		return 4;
	case 0x4:
		*made = n * 3 + 6;
		return 5;
	case 0x8:
	case 0x9:
		*made = n + 4;
		return 3;
	case 0xa:
		*made = n + 5;
		return 4;
	case 0xb:
		*made = n * 2 + 6;
		return 5;
	case 0xc:
		*made = (in[2] >> 4) + 4u;
		return 3;
	case 0xd:
		*made = in[2] + 0x14u;
		return 3;
	case 0xe:
		*made = (n & 0xf) + 3;
		return 2;
	default:
		*made = 0;
		return 1; /* 0xff */
	}
}

/*
 * Period (2 to 4) of the interleaved pattern that saves the most, or 0; *n
 * receives its length. A pattern of period k takes k - 1 fixed bytes, then one
 * variable byte per repetition, after 2 of header.
 */
static u32 best_period(const u8 *p, u32 left, u32 *n)
{
	u32 best = 0, period = 0;

	for (u32 k = 2; k <= 4; k++) {
		const struct sc_cmd *c = &lz4_cmds[B_MIX2 + k - 2];
		u32 len = pattern_length(p, sc_min(left, c->max), k, k - 1);
		u32 gain = len >= c->min ? len - (k + 1) - len / k : 0;

		if (gain > best) {
			best = gain;
			period = k;
			*n = len;
		}
	}
	return period;
}

/* Looks for interleaved patterns in the literals up to `end`. */
static void interleave_literals(struct sc_enc *e, u32 end)
{
	while (end - e->pos > 7) {
		u32 n = 0,
		    period = best_period(e->src + e->pos, end - e->pos, &n);

		if (period == 0) {
			e->pos++;
			continue;
		}
		sc_enc_short_literals(e, e->pos, LITERAL_MAX);
		put_mix(e, e->src + e->pos, n, period);
		sc_enc_advance(e, n);
	}
	e->pos = end;
	sc_enc_short_literals(e, end, LITERAL_MAX);
}

/* Copies the block, looking for the patterns F5, F6 and F7 in its literals. */
static void interleave_pass(struct sc_enc *e)
{
	u32 in_size = e->size, i = 0;
	/* command_size reads two bytes ahead */
	u8 *in = calloc(1, in_size + 4);

	if (!in) {
		e->ok = 0;
		return;
	}
	memcpy(in, e->out, in_size);
	e->size = 0;
	e->pos = 0;
	e->lit = 0;
	while (i < in_size && e->ok) {
		if (in[i] >= 0xf0) {
			u32 made, n = command_size(in + i, &made);

			sc_enc_block(e, in + i, n);
			i += n;
			sc_enc_advance(e, made);
		} else {
			interleave_literals(e, e->pos + in[i] + 1);
			i += in[i] + 2u;
		}
	}
	free(in);
}

/* Arithmetic sequence of 16-bit words, with a signed 8-bit step. */
static u32 word_ramp_length(const u8 *p, u32 left)
{
	u32 max = sc_min(left, 0x204), n = 4, v, delta;

	if (left < 4)
		return 0;
	v = sc_pair(p + 2);
	delta = (v - sc_pair(p)) & 0xffff;
	if (delta == 0 || (delta > 0x7f && delta < 0xff80))
		return 0;
	for (; n + 2 <= max; n += 2) {
		v = (v + delta) & 0xffff;
		if (sc_pair(p + n) != v)
			break;
	}
	return n;
}

/* ------------------------------------------------------------------ */
/* Smallest result (SC_SMALLEST), costs in bytes */
/* ------------------------------------------------------------------ */

struct lz4_best {
	u32 run, alt, per3, ramp, tile[16];
	u32 *mix3, *mix4, *words; /* repetitions from each position on */
};

static void lz4_try(struct sc_plan *p, u32 i, u32 tag, u32 len, u32 src)
{
	sc_plan_forms(p, i, &lz4_cmds[tag], 1, len, src);
}

/* Patterns of period 1 to 3 whose bytes are all fixed, and constant step. */
static void try_fills(struct sc_plan *p, u32 i, struct lz4_best *u)
{
	const u8 *s = p->s + i;
	u32 left = p->n - i;

	u->run = left > 1 && s[0] == s[1] ? u->run + 1 : 1;
	if (s[0] < 0x10)
		lz4_try(p, i, B_NIBBLE, u->run, 0);

	u->alt = sc_plan_alternate(p, i, u->alt);
	if (left > 1)
		lz4_try(p, i, s[0] < 0x10 && s[1] < 0x10 ? B_NIBBLE2 : B_PAIR,
			u->alt & ~1u, 0);

	u->per3 = left > 3 && s[0] == s[3] ? u->per3 + 1 : 0;
	if (left > 2)
		lz4_try(p, i, B_TRIPLE, (3 + u->per3) / 3 * 3, 0);

	if (left > 2 && (u8)(s[1] - s[0]) == (u8)(s[2] - s[1]))
		u->ramp++;
	else
		u->ramp = sc_min(left, 2);
	lz4_try(p, i, B_STEP, u->ramp, 0);
}

/* Patterns of period 3 and 4 whose last byte varies. */
static void try_mixes(struct sc_plan *p, u32 i, struct lz4_best *u)
{
	const u8 *s = p->s + i;
	u32 left = p->n - i;

	if (left > 2) {
		u->mix3[i] = 1;
		if (left > 5 && memcmp(s, s + 3, 2) == 0)
			u->mix3[i] = u->mix3[i + 3] + 1;
		lz4_try(p, i, B_MIX3, u->mix3[i] * 3, 0);
	}
	if (left > 3) {
		u->mix4[i] = 1;
		if (left > 7 && memcmp(s, s + 4, 3) == 0)
			u->mix4[i] = u->mix4[i + 4] + 1;
		lz4_try(p, i, B_MIX4, u->mix4[i] * 4, 0);
	}
}

static void try_word_ramp(struct sc_plan *p, u32 i, struct lz4_best *u)
{
	const u8 *s = p->s + i;
	u32 left = p->n - i, delta;

	if (left <= 3)
		return;
	delta = (sc_pair(s + 2) - sc_pair(s)) & 0xffff;
	if (delta > 0x7f && delta < 0xff80)
		return;
	u->words[i] = 2;
	if (left > 5 && ((sc_pair(s + 4) - sc_pair(s + 2)) & 0xffff) == delta)
		u->words[i] = u->words[i + 2] + 1;
	lz4_try(p, i, B_WSTEP, u->words[i] * 2, 0);
}

static void lz4_hook(struct sc_plan *p, u32 i, void *user)
{
	struct lz4_best *u = user;

	try_fills(p, i, u);
	try_mixes(p, i, u);
	try_word_ramp(p, i, u);
	for (u32 k = 0; k < 16; k++) {
		u32 dist = (k + 1) * 8;

		if (i >= dist && p->s[i] == p->s[i - dist])
			u->tile[k]++;
		else
			u->tile[k] = 0;
		if (u->tile[k] >= 3)
			lz4_try(p, i, B_TILE, u->tile[k], i - dist);
	}
}

static void lz4_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	struct lz4_best u;
	struct sc_plan p;
	struct sc_step c;

	(void)arg;
	memset(&u, 0, sizeof(u));
	u.mix3 = sc_alloc(j, ((size_t)j->n + 8) * sizeof(*u.mix3));
	u.mix4 = sc_alloc(j, ((size_t)j->n + 8) * sizeof(*u.mix4));
	u.words = sc_alloc(j, ((size_t)j->n + 8) * sizeof(*u.words));
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = lz4_hook;
	p.user = &u;
	sc_plan_add(&p, lz4_cmds, SC_COUNT(lz4_cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c))
		put_command(e, c.tag, p.s + c.at, c.len, c.dist);
	sc_enc_put(e, 0xff);
}

/* ------------------------------------------------------------------ */
/* Same choices as the DLL */
/* ------------------------------------------------------------------ */

/* What each command can produce at a position; length 0: nothing. */
struct found {
	u32 len, dist;
};

/*
 * B_COPY: distance <= 0x1000 but at most 0x13 bytes; B_LONG_COPY: distance <=
 * 0x100, from 0x14 to 0x113 bytes; B_TILE: distance multiple of 8, up to 0x80.
 */
static void find_copies(struct sc_enc *e, struct found *found)
{
	u32 max = sc_min(e->n - e->pos, lz4_cmds[B_LONG_COPY].max);
	u32 min_pos = e->pos > 0x1000 ? e->pos - 0x1000 : 0;

	for (u32 p = sc_enc_first_candidate(e, e->pos, min_pos);
	     p != SC_NIL && p < e->pos; p = e->next[p]) {
		u32 dist = e->pos - p, n;

		/* unreadable by the games, which copy by words */
		if (dist < 2)
			continue;
		n = sc_match(e->src + p, e->src + e->pos, 2, max);
		if (dist >= 8 && dist <= 0x80 && dist % 8 == 0 && n > 2 &&
		    n > found[B_TILE].len)
			found[B_TILE] = (struct found){ sc_min(n, 0x12), dist };
		if (dist <= 0x100 && n > 0x13 && n > found[B_LONG_COPY].len)
			found[B_LONG_COPY] = (struct found){ n, dist };
		if (n > 3 && n > found[B_COPY].len)
			found[B_COPY] = (struct found){ sc_min(n, 0x13), dist };
	}
}

/* Length n offered for a command, if it reaches its minimum. */
static void propose(struct found *found, u32 tag, u32 n)
{
	if (n >= lz4_cmds[tag].min)
		found[tag].len = n;
}

static void find_fills(const u8 *cur, u32 left, struct found *found)
{
	u32 n;

	if (cur[0] == cur[1]) {
		n = sc_run_length(cur, sc_min(left, 0x103));
		if (cur[0] < 0x10)
			propose(found, B_NIBBLE, sc_min(n, 0x10));
		propose(found, B_RUN, n);
	}
	propose(found, cur[0] < 0x10 && cur[1] < 0x10 ? B_NIBBLE2 : B_PAIR,
		pattern_length(cur, sc_min(left, 0x202), 2, 2));
	propose(found, B_TRIPLE,
		pattern_length(cur, sc_min(left, 0x303), 3, 3));
	if (cur[1] == (u8)(cur[0] + 1))
		propose(found, B_UP,
			sc_ramp_length(cur, sc_min(left, 0x103), 1));
	if (cur[1] == (u8)(cur[0] - 1))
		propose(found, B_DOWN,
			sc_ramp_length(cur, sc_min(left, 0x103), 0xff));
	propose(found, B_STEP,
		sc_ramp_length(cur, sc_min(left, 0x104),
			       (u8)(cur[1] - cur[0])));
	propose(found, B_WSTEP, word_ramp_length(cur, left));
}

/* Command with the largest gain (length - cost), or B_RAW. */
static u32 choose(const struct found *found)
{
	u32 best = B_RAW, gain = 0;

	for (u32 k = 0; k < B_COUNT; k++) {
		u32 cost = lz4_cmds[k].cost;

		if (found[k].len > cost && found[k].len - cost > gain) {
			gain = found[k].len - cost;
			best = k;
		}
	}
	return best;
}

void sc_lz4_encode(struct sc_enc *e)
{
	if (e->smallest && e->n >= 2) {
		sc_smallest(e, lz4_best, 0);
		return;
	}
	if (!sc_enc_index(e, 0))
		return;

	while (e->ok && e->pos + 3 <= e->n) {
		const u8 *cur = e->src + e->pos;
		struct found found[B_COUNT] = { { 0, 0 } };
		u32 best;

		find_copies(e, found);
		find_fills(cur, e->n - e->pos, found);
		best = choose(found);
		if (best == B_RAW) {
			e->pos++;
			if (e->pos - e->lit == LITERAL_MAX)
				sc_enc_short_literals(e, e->pos, LITERAL_MAX);
			continue;
		}
		sc_enc_short_literals(e, e->pos, LITERAL_MAX);
		put_command(e, best, cur, found[best].len, found[best].dist);
		sc_enc_advance(e, found[best].len);
	}
	sc_enc_short_literals(e, e->n, LITERAL_MAX);
	sc_enc_put(e, 0xff);
	if (e->ok)
		interleave_pass(e);
}
