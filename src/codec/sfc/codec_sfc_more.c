/*
 * codec_sfc_more.c - formats described by ProtonNoir's tools: one-byte
 * commands, and a few LZSS. The other games of this collection use formats
 * already present.
 */
#include <string.h>

#include "codec/sfc_formats.h"

enum { BYTES, ONE, RUN, ZEROS, PAIR, UP, DOWN, COPY, COPY_FAR };

/* For each position, number of bytes that repeat the same pair. */
static u32 *repeated_pairs(struct sc_job *j, const u8 *s, u32 n)
{
	u32 *len = sc_alloc(j, (n + 1) * sizeof(*len));

	for (u32 i = n; i-- > 0;)
		len[i] = i + 2 < n && s[i] == s[i + 2] ? len[i + 1] + 1 :
							 sc_min(2, n - i);
	return len;
}

/* ---------------------------- Ardy Lightfoot ------------------------ */

/*
 * A stream is preceded by its compressed size, on 32 bits; it has no end
 * marker. Format2 = 0: a single stream; 1: two streams in a row, even then odd
 * bytes; larger: these two streams without their size, and Format2 is the total
 * decompressed size.
 */
#define ARDY_HEADER 4u
enum { ARDY_ONE, ARDY_TWO }; /* Format2; beyond, a size */

/*
 * Reads commands up to position `end`, or up to `size` decompressed bytes in
 * all.
 */
static void ardy_stream(struct sc_job *j, struct sc_in *in, u32 end, u32 size)
{
	while (in->pos < end && j->size < size) {
		u32 b = sc_u8(in), n = b & 0x7f;

		/* the game's counter is 8 bits wide and starts from 0 */
		if (n == 0)
			n = 0x100;
		if (b < 0x80)
			sc_raw(in, n);
		else
			sc_put_run(j, sc_u8(in), n);
	}
	if (in->pos > end || j->size > size)
		sc_fail(j);
}

static void ardy_block(struct sc_job *j, struct sc_in *in)
{
	u32 size = sc_u32(in);

	if (size > j->n - in->pos)
		sc_fail(j);
	ardy_stream(j, in, in->pos + size, SC_NIL);
}

/* first bytes, then the others -> every other one from each. */
static void interleave(struct sc_job *j, u32 first)
{
	u8 *p = sc_alloc(j, j->size + 1);

	if (first != j->size - j->size / 2)
		sc_fail(j);
	memcpy(p, j->out, j->size);
	for (u32 i = 0; i < j->size; i++)
		j->out[i] = p[(i & 1 ? first : 0) + i / 2];
}

void sc_ardy_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 first;

	if (j->fmt2 > ARDY_TWO) {
		first = j->fmt2 - j->fmt2 / 2;
		ardy_stream(j, &in, SC_NIL, first);
		ardy_stream(j, &in, SC_NIL, j->fmt2);
		interleave(j, first);
	} else {
		ardy_block(j, &in);
		if (j->fmt2 == ARDY_TWO) {
			first = j->size;
			ardy_block(j, &in);
			interleave(j, first);
		}
	}
	sc_done(&in);
}

static void ardy_put(struct sc_out *o, const u8 *s, u32 n)
{
	static const struct sc_cmd cmds[] = {
		SC_BYTES(BYTES, 1, 0x7f, 1, 1),
		SC_RUNS(RUN, 1, 0x7f, 2),
		/* 256 is written 0: see ardy_stream */
		SC_BYTES(BYTES, 0x100, 0x100, 1, 1),
		SC_RUNS(RUN, 0x100, 0x100, 2),
	};
	u32 start = o->n;
	struct sc_plan p;
	struct sc_step c;

	if (o->j->fmt2 <= ARDY_TWO)
		for (u32 k = 0; k < ARDY_HEADER; k++)
			sc_w8(o, 0);
	sc_plan_init(&p, o->j, s, n, 0, 0);
	sc_plan_add(&p, cmds, SC_COUNT(cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		sc_w8(o, (c.tag == RUN ? 0x80 : 0) | (c.len & 0x7f));
		sc_wn(o, p.s + c.at, c.tag == RUN ? 1 : c.len);
	}
	if (o->j->fmt2 <= ARDY_TWO)
		sc_set32(o->p + start, o->n - start - ARDY_HEADER);
}

void sc_ardy_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);

	if (j->fmt2 == ARDY_ONE) {
		ardy_put(&o, j->src, j->n);
	} else {
		u32 first = j->n - j->n / 2;
		u8 *p = sc_alloc(j, j->n);

		if (j->fmt2 > ARDY_TWO && j->fmt2 != j->n)
			sc_fail(j);
		for (u32 i = 0; i < j->n; i++)
			p[(i & 1 ? first : 0) + i / 2] = j->src[i];
		ardy_put(&o, p, first);
		ardy_put(&o, p + first, j->n - first);
	}
	sc_offer(j, &o);
}

/* ------------------------------- Bubsy II --------------------------- */

/*
 * The game stops at a size it knows in advance: this is Format2. Without it,
 * 0x80 (copy of a single byte, hence useless) serves as the end marker.
 */
#define BUBSY_END 0x80u

void sc_bubsy_2_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	if (j->fmt2)
		sc_expect_format2(j);
	while (j->fmt2 == 0 || sc_more(j)) {
		u32 b = sc_u8(&in), n = (b & 0x3f) + 1;

		if (b == BUBSY_END && j->fmt2 == 0)
			break;
		switch (b >> 6) {
		case 0:
			sc_put_run(j, sc_u8(&in), n);
			break;
		case 1:
			sc_raw(&in, n);
			break;
		case 2:
			sc_copy(j, sc_u8(&in), n);
			break;
		default:
			sc_copy(j, sc_u16(&in), n);
			break;
		}
	}
	sc_done(&in);
}

static const struct sc_cmd bubsy_2_cmds[] = {
	SC_BYTES(BYTES, 1, 0x40, 1, 1),
	SC_RUNS(RUN, 1, 0x40, 2),
	SC_COPIES(COPY, 2, 0x40, 2, 0xff),
	SC_COPIES(COPY_FAR, 2, 0x40, 3, 0xffff),
};

static void bubsy_2_write(struct sc_out *o, const struct sc_plan *p,
			  const struct sc_step *c)
{
	switch (c->tag) {
	case RUN:
		sc_w8(o, c->len - 1);
		sc_w8(o, p->s[c->at]);
		break;
	case BYTES:
		sc_w8(o, 0x40 | (c->len - 1));
		sc_wn(o, p->s + c->at, c->len);
		break;
	case COPY:
		sc_w8(o, 0x80 | (c->len - 1));
		sc_w8(o, c->dist);
		break;
	default:
		sc_w8(o, 0xc0 | (c->len - 1));
		sc_w16(o, c->dist);
		break;
	}
}

void sc_bubsy_2_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);
	struct sc_plan p;

	sc_plan_simple(&p, j, 0, bubsy_2_cmds, SC_COUNT(bubsy_2_cmds));
	sc_plan_write(&p, &o, bubsy_2_write);
	if (j->fmt2 == 0)
		sc_w8(&o, BUBSY_END);
	sc_offer(j, &o);
}

/* --------------------- Bugs Bunny - Rabbit Rampage ------------------ */

/* The even bytes, 0xc0, the odd bytes, 0xc0. */
#define RABBIT_END 0xc0u

void sc_bugs_bunny_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 first = SC_NIL;

	for (;;) {
		u32 b = sc_u8(&in), n = (b & 0x1f) + 1, v;

		if (b == RABBIT_END) {
			if (first != SC_NIL)
				break;
			first = j->size;
			continue;
		}
		if (b > RABBIT_END) {
			sc_put(j, b & 0x3f);
			continue;
		}
		switch (b >> 5) {
		case 0:
			sc_raw(&in, n);
			break;
		case 1:
			sc_put_run(j, 0, n);
			break;
		case 2:
			sc_put_run(j, sc_u8(&in), n);
			break;
		case 3:
			v = sc_u16(&in);
			while (n-- > 0) {
				sc_put(j, v);
				sc_put(j, v >> 8);
			}
			break;
		default:
			for (v = sc_u8(&in); n-- > 0;
			     v += b >> 5 == 4 ? 1 : 0xff)
				sc_put(j, v);
			break;
		}
	}
	interleave(j, first);
	sc_done(&in);
}

static const struct sc_cmd rabbit_one = SC_HOOKED(ONE, 1, 1, 1);
static const struct sc_cmd rabbit_pair = { .tag = PAIR,
					   .src = SC_BY_HOOK,
					   .min = 2,
					   .max = 0x40,
					   .step = 2,
					   .cost = 3 };

static void rabbit_hook(struct sc_plan *p, u32 i, void *user)
{
	const u32 *pairs = user;

	if (p->s[i] >= 1 && p->s[i] < 0x40)
		sc_plan_try(p, i, &rabbit_one, 1, 1, 0);
	sc_plan_try(p, i, &rabbit_pair, 2, sc_min(pairs[i], rabbit_pair.max),
		    0);
}

static void rabbit_plane(struct sc_job *j, struct sc_out *o, const u8 *s, u32 n)
{
	static const struct sc_cmd cmds[] = {
		SC_BYTES(BYTES, 1, 0x20, 1, 1),
		SC_RUNS_OF(SC_ZERO, ZEROS, 1, 0x20, 1),
		SC_RUNS(RUN, 1, 0x20, 2),
		{ .tag = UP, .src = SC_INC, .min = 1, .max = 0x20, .cost = 2 },
		{ .tag = DOWN, .src = SC_DEC, .min = 1, .max = 0x20, .cost = 2 },
	};
	static const u8 code[] = {
		[BYTES] = 0x00, [ZEROS] = 0x20, [RUN] = 0x40,
		[PAIR] = 0x60,	[UP] = 0x80,	[DOWN] = 0xa0
	};
	struct sc_plan p;
	struct sc_step c;

	if (n > 0) {
		sc_plan_init(&p, j, s, n, 0, 0);
		sc_plan_add(&p, cmds, SC_COUNT(cmds));
		sc_plan_add(&p, &rabbit_one, 1);
		sc_plan_add(&p, &rabbit_pair, 1);
		p.hook = rabbit_hook;
		p.user = repeated_pairs(j, s, n);
		sc_plan_solve(&p);
		while (sc_plan_next(&p, &c)) {
			if (c.tag == ONE) {
				sc_w8(o, 0xc0 | s[c.at]);
				continue;
			}
			sc_w8(o, code[c.tag] |
					 ((c.tag == PAIR ? c.len / 2 : c.len) -
					  1));
			sc_wn(o, s + c.at,
			      c.tag == BYTES ? c.len :
			      c.tag == ZEROS ? 0 :
			      c.tag == PAIR  ? 2 :
					       1);
		}
	}
	sc_w8(o, RABBIT_END);
}

void sc_bugs_bunny_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);
	u32 first = j->n - j->n / 2;
	u8 *planes = sc_alloc(j, j->n);

	for (u32 i = 0; i < j->n; i++)
		planes[(i & 1 ? first : 0) + i / 2] = j->src[i];
	rabbit_plane(j, &o, planes, first);
	rabbit_plane(j, &o, planes + first, j->n - first);
	sc_offer(j, &o);
}

/* ------------------------- Claymates, Weapon Lord ------------------- */

void sc_claymates_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	for (;;) {
		u32 b = sc_u8(&in);

		if (b == 0x80)
			break;
		if (b < 0x80)
			sc_raw(&in, b + 1);
		else
			sc_copy(j, (b & 7) << 8 | sc_u8(&in),
				(b >> 3 & 15) + 1);
	}
	sc_done(&in);
}

/* Sequences of bytes and one form of copy. */
static void two_commands(struct sc_job *j, struct sc_plan *p, const u8 *s,
			 u32 bytes_max, u32 copy_min, u32 copy_max, u32 dist)
{
	const struct sc_cmd cmds[] = {
		SC_BYTES(BYTES, 1, bytes_max, 1, 1),
		SC_COPIES(COPY, copy_min, copy_max, 2, dist),
	};

	sc_plan_init(p, j, s, j->n, 0, 0);
	sc_plan_add(p, cmds, SC_COUNT(cmds));
	sc_plan_solve(p);
}

void sc_claymates_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);
	struct sc_plan p;
	struct sc_step c;

	two_commands(j, &p, j->src, 0x80, 2, 0x10, 0x7ff);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == BYTES) {
			sc_w8(&o, c.len - 1);
			sc_wn(&o, p.s + c.at, c.len);
		} else {
			sc_w8(&o, 0x80 | (c.len - 1) << 3 | c.dist >> 8);
			sc_w8(&o, c.dist);
		}
	}
	sc_w8(&o, 0x80);
	sc_offer(j, &o);
}

/* ------------------------------ Doom Troopers ----------------------- */

/* LZSS without a size: a copy whose two bytes are zero marks the end. */
void sc_doom_troopers_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_LSB8);

	for (;;) {
		u32 v;

		if (sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
			continue;
		}
		v = sc_u16(&in);
		if (v == 0)
			break;
		sc_copy(j, (v >> 12) << 8 | (v & 0xff), (v >> 8 & 15) + 3);
	}
	sc_done(&in);
}

void sc_doom_troopers_encode(struct sc_job *j)
{
	struct sc_out o = sc_lzss_pack(j, &sc_doom_troopers);

	sc_wbit(&o, 0);
	sc_w16(&o, 0);
	sc_offer(j, &o);
}

/* -------------- Metal Marines, 90 Minutes: European Prime Goal ------ */

/*
 * The highest bit set of each byte of flags is a marker: 7 commands at most.
 */
#define MARINES_GROUP 7u

void sc_metal_marines_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	for (;;) {
		u32 flags = sc_u8(&in);

		if (flags == 0)
			break;
		for (; flags > 1; flags >>= 1) {
			if (flags & 1) {
				sc_put(j, sc_u8(&in));
			} else {
				u32 n = sc_u8(&in);

				sc_copy(j, 0x100 - sc_u8(&in), n ? n : 0x100);
			}
		}
	}
	sc_done(&in);
}

void sc_metal_marines_encode(struct sc_job *j)
{
	/*
	 * Costs in sevenths of a byte. Length 256 (zero byte) is not used:
	 * it is not known whether 90 Minutes recognizes it.
	 */
	static const struct sc_cmd cmds[] = {
		SC_BYTES(ONE, 1, 1, 8, 0),
		SC_COPIES(COPY, 2, 0xff, 15, 0x100),
	};
	struct sc_out o = sc_new(j, 0, 0);
	struct sc_plan p;
	struct sc_step c;
	u32 used = MARINES_GROUP, flags = 0;

	sc_plan_simple(&p, j, 0, cmds, SC_COUNT(cmds));
	while (sc_plan_next(&p, &c)) {
		if (used == MARINES_GROUP) {
			flags = o.n;
			sc_w8(&o, 1);
			used = 0;
		}
		if (c.tag == ONE) {
			sc_w8(&o, p.s[c.at]);
		} else {
			sc_w8(&o, c.len);
			sc_w8(&o, 0x100 - c.dist);
		}
		/*
		 * The marker moves up one place to make room for the
		 * flag.
		 */
		o.p[flags] = (u8)(o.p[flags] + (1u << used) +
				  (c.tag == ONE ? 1u << used : 0));
		used++;
	}
	sc_w8(&o, 0);
	sc_offer(j, &o);
}

/* ------------- Separation Anxiety, Smart Ball: repeated pairs ------- */

/*
 * The first two bytes, chosen to be absent from the data, announce a repeated
 * pair; everything else is copied. Smart Ball puts the count before the pair;
 * 0 marks the end.
 */
void sc_pairs_decode(struct sc_job *j)
{
	int count_first = j->param != NULL;
	struct sc_in in = sc_open(j, 0, 0);
	u32 mark = sc_u16(&in);

	for (;;) {
		u32 n = 0, v = 0;

		if (in.end - in.pos < 2 || sc_pair(in.p + in.pos) != mark) {
			sc_put(j, sc_u8(&in));
			continue;
		}
		in.pos += 2;
		if (count_first)
			n = sc_u8(&in);
		if (!count_first || n)
			v = sc_u16(&in);
		if (!count_first)
			n = sc_u8(&in);
		if (n == 0)
			break;
		while (n-- > 0) {
			sc_put(j, v);
			sc_put(j, v >> 8);
		}
	}
	sc_done(&in);
}

static const struct sc_cmd pairs_run = { .tag = PAIR,
					 .src = SC_BY_HOOK,
					 .min = 2,
					 .max = 0x1fe,
					 .step = 2,
					 .cost = 5 };

static void pairs_hook(struct sc_plan *p, u32 i, void *user)
{
	const u32 *pairs = user;

	sc_plan_try(p, i, &pairs_run, 2, sc_min(pairs[i], pairs_run.max), 0);
}

/*
 * Two different bytes (otherwise a copied byte could be mistaken for the first
 * one) that do not follow each other anywhere in the source.
 */
static u32 absent_pair(struct sc_job *j)
{
	u8 *seen = sc_alloc(j, 0x10000);

	for (u32 i = 0; i + 1 < j->n; i++)
		seen[sc_pair(j->src + i)] = 1;
	for (u32 v = 0x10000; v-- > 0;)
		if (!seen[v] && v >> 8 != (v & 0xff))
			return v;
	sc_fail(j);
	return 0;
}

void sc_pairs_encode(struct sc_job *j)
{
	static const struct sc_cmd one = SC_BYTES(ONE, 1, 1, 1, 0);
	int count_first = j->param != NULL;
	struct sc_out o = sc_new(j, 0, 0);
	u32 mark = absent_pair(j);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, &one, 1);
	sc_plan_add(&p, &pairs_run, 1);
	p.hook = pairs_hook;
	p.user = repeated_pairs(j, j->src, j->n);
	sc_plan_solve(&p);
	sc_w16(&o, mark);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == ONE) {
			sc_w8(&o, p.s[c.at]);
			continue;
		}
		sc_w16(&o, mark);
		if (count_first)
			sc_w8(&o, c.len / 2);
		sc_wn(&o, p.s + c.at, 2);
		if (!count_first)
			sc_w8(&o, c.len / 2);
	}
	sc_w16(&o, mark);
	if (!count_first)
		sc_w16(&o, 0);
	sc_w8(&o, 0);
	sc_offer(j, &o);
}

/* ------------------------- Sky Blazer, Spawn ------------------------ */

/*
 * Three frequent bytes, then two bits per byte: 0 = other value, taken after
 * these codes; 1 to 3 = frequent byte. The size is not written: it is Format2.
 */
#define BLAZER_COMMON 3u

void sc_sky_blazer_decode(struct sc_job *j)
{
	struct sc_in codes = sc_open(j, BLAZER_COMMON, SC_MSB8), others;

	sc_expect_format2(j);
	others = sc_open(j, BLAZER_COMMON + (j->limit + 3) / 4, 0);
	while (sc_more(j)) {
		u32 code = sc_bits(&codes, 2);

		sc_put(j, code ? j->src[code - 1] : sc_u8(&others));
	}
	sc_done(&codes);
	sc_done(&others);
}

void sc_sky_blazer_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, BLAZER_COMMON, SC_MSB8),
		      others = sc_new(j, 0, 0);
	u32 count[0x100];

	memset(count, 0, sizeof(count));
	for (u32 i = 0; i < j->n; i++)
		count[j->src[i]]++;
	for (u32 k = 0; k < BLAZER_COMMON; k++) {
		u32 best = 0;

		for (u32 v = 1; v < 0x100; v++)
			if (count[v] > count[best])
				best = v;
		o.p[k] = (u8)best;
		count[best] = 0;
	}
	for (u32 i = 0; i < j->n; i++) {
		u32 code = 0;

		for (u32 k = BLAZER_COMMON; k-- > 0;)
			if (o.p[k] == j->src[i])
				code = k + 1;
		sc_wbits(&o, code, 2);
		if (code == 0)
			sc_w8(&others, j->src[i]);
	}
	sc_append(&o, &others);
	sc_offer(j, &o);
}

/* ----------------------------- Space Megaforce ---------------------- */

/* Each row of 16 bytes is separated into even bytes, then odd ones. */
static void megaforce_rows(const u8 *src, u8 *dst, u32 n, int split)
{
	memcpy(dst, src, n);
	for (u32 i = 0; i + 16 <= n; i += 16)
		for (u32 k = 0; k < 16; k++) {
			u32 apart = k / 2 + k % 2 * 8;

			if (split)
				dst[i + apart] = src[i + k];
			else
				dst[i + k] = src[i + apart];
		}
}

void sc_megaforce_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u8 *copy;

	for (;;) {
		u32 b = sc_u8(&in);

		if (b == 0)
			break;
		if (b < 0x80)
			sc_raw(&in, b);
		else
			sc_copy(j, sc_u8(&in) + 1, (b & 0x7f) + 3);
	}
	copy = sc_alloc(j, j->size + 1);
	memcpy(copy, j->out, j->size);
	megaforce_rows(copy, j->out, j->size, 0);
	sc_done(&in);
}

void sc_megaforce_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);
	u8 *rows = sc_alloc(j, j->n);
	struct sc_plan p;
	struct sc_step c;

	megaforce_rows(j->src, rows, j->n, 1);
	two_commands(j, &p, rows, 0x7f, 3, 0x82, 0x100);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == BYTES) {
			sc_w8(&o, c.len);
			sc_wn(&o, p.s + c.at, c.len);
		} else {
			sc_w8(&o, 0x80 | (c.len - 3));
			sc_w8(&o, c.dist - 1);
		}
	}
	sc_w8(&o, 0);
	sc_offer(j, &o);
}
