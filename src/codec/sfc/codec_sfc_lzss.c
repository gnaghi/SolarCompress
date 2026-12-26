/*
 * codec_sfc_lzss.c - LZSS family: one flag per item, then a literal byte or a
 * copy on 16 bits (little-endian).
 *
 * These formats differ only by their header, the layout of the 16 bits and the
 * way the origin of the copy is given: everything is in the lzss tables at the
 * end of the file.
 */
#include <string.h>

#include "codec/sfc_formats.h"

/* Coding of the origin of a copy. */
enum {
	/*
	 * (position + base) modulo the window size: ring buffer
	 */
	RING,
	BACK, /* distance - base */
	COMPLEMENT, /* base - distance */
	SLIDE /* position counted from the start of the sliding window */
};

/* Values present in the header. */
enum { ABSENT, WORD, WORD_BE, TRIPLE, LONG };

struct lzss {
	u32 header;
	u32 size_at, size_form; /* decompressed size */
	u32 packed_at, packed_form; /* compressed size - packed_bias */
	u32 packed_bias;
	int bits; /* placement of the flags */
	u32 literal; /* flag of a literal */
	u32 origin, base;
	u32 window; /* window size */
	u32 dist; /* maximum distance used */
	u32 min, max; /* lengths */
	/* place of the low byte, of the high bits and of the length */
	u32 low, high, len;
	u32 pad; /* bytes readable before the start... */
	int fill; /* ... and their value; -1: none */
	int spare; /* a copy cannot end the block */
};

/* ------------------------------ decoder ---------------------------- */

static u32 read_field(struct sc_job *j, u32 at, u32 form)
{
	struct sc_in in = sc_open(j, at, 0);

	switch (form) {
	case WORD:
		return sc_u16(&in);
	case WORD_BE:
		return sc_u16b(&in);
	case TRIPLE:
		return sc_u24(&in);
	default:
		return sc_u32(&in);
	}
}

static u32 distance(const struct sc_job *j, const struct lzss *f, u32 v)
{
	u32 start;

	switch (f->origin) {
	case RING:
		v = (j->size + f->base - v) & (f->window - 1);
		return v ? v : f->window;
	case BACK:
		return v + f->base;
	case COMPLEMENT:
		return f->base - v;
	default:
		start = j->size > f->window ? j->size - f->window : 0;
		return start + v < j->size ? j->size - start - v : 0;
	}
}

/*
 * Reads the items from `at` on. Stops at the expected size or, failing that,
 * when the compressed data is exhausted (end).
 */
static void read_items(struct sc_job *j, const struct lzss *f, u32 at, u32 end)
{
	struct sc_in in = sc_open(j, at, f->bits);

	j->fill = f->fill;
	while (sc_more(j) && in.pos < end) {
		u32 bit = sc_bit(&in);

		if (in.pos >= end) /* the last byte only held flags */
			break;
		if (bit == f->literal) {
			sc_put(j, sc_u8(&in));
		} else {
			if (f->spare && in.pos + 2 >= end) {
				in.pos = end;
				break;
			}
			u32 v = sc_u16(&in);
			u32 ofs = (v >> f->low & 0xff) |
				  (v >> f->high & (f->window - 1) >> 8) << 8;
			sc_copy(j, distance(j, f, ofs),
				(v >> f->len & (f->max - f->min)) + f->min);
		}
	}
	sc_done(&in);
}

void sc_lzss_decode(struct sc_job *j)
{
	const struct lzss *f = j->param;
	u32 end = SC_NIL;

	if (f->size_form)
		sc_expect16(j, read_field(j, f->size_at, f->size_form));
	else if (f->packed_form)
		end = read_field(j, f->packed_at, f->packed_form) +
		      f->packed_bias;
	else
		sc_expect_format2(j);
	read_items(j, f, f->header, end);
}

/* ------------------------------ encoder ---------------------------- */

static void write_field(u8 *p, u32 form, u32 v)
{
	switch (form) {
	case ABSENT:
		break;
	case WORD:
		sc_set16(p, v);
		break;
	case WORD_BE:
		sc_set16b(p, v);
		break;
	case TRIPLE:
		sc_set16(p, v);
		p[2] = (u8)(v >> 16);
		break;
	default:
		sc_set32(p, v);
		break;
	}
}

static u32 origin_field(const struct lzss *f, const struct sc_plan *p,
			const struct sc_step *c)
{
	u32 pos = c->at - p->start;

	switch (f->origin) {
	case RING:
		return (c->src - p->start + f->base) & (f->window - 1);
	case BACK:
		return c->dist - f->base;
	case COMPLEMENT:
		return f->base - c->dist;
	default:
		return sc_min(pos, f->window) - c->dist;
	}
}

static struct sc_out write_items(struct sc_job *j, const struct lzss *f,
				 const u8 *before)
{
	enum { LITERAL, COPY };
	const struct sc_cmd cmds[] = {
		SC_BYTES(LITERAL, 1, 1, 9, 0),
		SC_COPIES(COPY, f->min ? f->min : 1, f->max, 17, f->dist),
	};
	struct sc_plan p;
	struct sc_step c;
	struct sc_out o = sc_new(j, f->header, f->bits);
	u32 last = LITERAL;

	sc_plan_init(&p, j, j->src, j->n, f->pad,
		     f->fill < 0 ? 0 : (u32)f->fill);
	if (before)
		memcpy(p.s, before, f->pad);
	sc_plan_add(&p, cmds, SC_COUNT(cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		last = c.tag;
		sc_wbit(&o, c.tag == LITERAL ? f->literal : !f->literal);
		if (c.tag == LITERAL) {
			sc_w8(&o, p.s[c.at]);
		} else {
			u32 ofs = origin_field(f, &p, &c);

			sc_w16(&o, (ofs & 0xff) << f->low |
					   (ofs >> 8) << f->high |
					   (c.len - f->min) << f->len);
		}
	}
	if (f->spare && last == COPY)
		sc_w8(&o, 0);
	if ((f->packed_form == WORD || f->packed_form == WORD_BE) &&
	    o.n - f->packed_bias > 0xffff)
		sc_fail(j); /* the compressed size does not fit in the header */
	write_field(o.p + f->size_at, f->size_form, j->n);
	write_field(o.p + f->packed_at, f->packed_form, o.n - f->packed_bias);
	return o;
}

struct sc_out sc_lzss_pack(struct sc_job *j, const void *format)
{
	return write_items(j, format, NULL);
}

void sc_lzss_encode(struct sc_job *j)
{
	struct sc_out o = sc_lzss_pack(j, j->param);

	sc_offer(j, &o);
}

/* ================================================================== */
/* Formats with a special frame */
/* ================================================================== */

static struct sc_out raw_block(struct sc_job *j, u32 header)
{
	struct sc_out o = sc_new(j, header, 0);

	sc_wn(&o, j->src, j->n);
	return o;
}

static void read_raw(struct sc_job *j, u32 at)
{
	struct sc_in in = sc_open(j, at, 0);

	while (sc_more(j))
		sc_put(j, sc_u8(&in));
	sc_done(&in);
}

/* Love Quest: raw data if the two sizes of the header are equal. */
void sc_love_quest_decode(struct sc_job *j)
{
	u32 size = read_field(j, 0, WORD);

	if (size == read_field(j, 2, WORD)) {
		sc_expect16(j, size);
		read_raw(j, 4);
	} else {
		sc_lzss_decode(j);
	}
}

void sc_love_quest_encode(struct sc_job *j)
{
	struct sc_out o = write_items(j, j->param, NULL);

	if (o.n - 4 >= j->n) {
		o = raw_block(j, 4);
		sc_set16(o.p, j->n);
		sc_set16(o.p + 2, j->n);
	}
	sc_offer(j, &o);
}

/*
 * Trials of Mana ($FD:8825): the compressed size is in the block table, not in
 * the block. The game does not execute a copy whose second byte is the last one
 * of the block.
 */
void sc_trials_lzss_decode(struct sc_job *j)
{
	if (j->fmt2 == 0)
		sc_expect_format2(j);
	read_items(j, j->param, 0, j->fmt2 ? j->fmt2 : SC_NIL);
}

/* Hanjuku Hero: the ring buffer initially contains useful sequences. */
#define HANJUKU_PAD 0xfeeu

static void hanjuku_window(u8 *p)
{
	for (u32 v = 0; v < 0x100; v++, p += 13)
		memset(p, (int)v, 13);
	for (u32 v = 0; v < 0x100; v++)
		*p++ = (u8)v;
	for (u32 v = 0; v < 0x100; v++)
		*p++ = (u8)~v;
	memset(p, 0, 0x80);
	memset(p + 0x80, 0x20, 0x6e);
}

void sc_hanjuku_hero_decode(struct sc_job *j)
{
	u8 window[HANJUKU_PAD];

	hanjuku_window(window);
	j->before = window;
	j->nbefore = HANJUKU_PAD;
	sc_lzss_decode(j);
}

void sc_hanjuku_hero_encode(struct sc_job *j)
{
	u8 window[HANJUKU_PAD];
	struct sc_out o;

	hanjuku_window(window);
	o = write_items(j, j->param, window);
	sc_offer(j, &o);
}

/*
 * Dokapon: free choice of how the 16 bits are shared between distance and
 * length, from 15 + 1 to 8 + 8.
 */
static struct lzss dokapon(u32 type)
{
	return (struct lzss){ .header = 3,
			      .size_form = WORD,
			      .bits = SC_LSB8,
			      .literal = 1,
			      .origin = BACK,
			      .base = 1,
			      .window = 0x8000u >> type,
			      .dist = 0x8000u >> type,
			      .min = 2,
			      .max = 2 + (2u << type) - 1,
			      .low = 8,
			      .high = 0,
			      .len = 7 - type,
			      .pad = 0x101,
			      .fill = 0 };
}

void sc_dokapon_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	struct lzss f;

	sc_expect16(j, sc_u16(&in));
	f = dokapon((sc_u8(&in) - 1) & 7);
	read_items(j, &f, 3, SC_NIL);
}

void sc_dokapon_encode(struct sc_job *j)
{
	for (u32 type = 0; type < 8; type++) {
		struct lzss f = dokapon(type);
		struct sc_out o = write_items(j, &f, NULL);

		o.p[2] = (u8)(type + 1);
		sc_offer(j, &o);
	}
}

/*
 * Super Soukoban: same principle, with a ring buffer; type 4 = raw data.
 */
static struct lzss soukoban(u32 type)
{
	u32 max = 3 + (0x10u << type) - 1;

	return (struct lzss){ .header = 1,
			      .bits = SC_LSB8,
			      .literal = 1,
			      .origin = RING,
			      .base = 0u - max,
			      .window = 0x1000u >> type,
			      .dist = 0x1000u >> type,
			      .min = 3,
			      .max = max,
			      .low = 0,
			      .high = 12 + type,
			      .len = 8,
			      .pad = max,
			      .fill = 0 };
}

void sc_super_soukoban_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 type = sc_u8(&in);

	sc_expect_format2(j);
	if (type < 4) {
		struct lzss f = soukoban(type);

		read_items(j, &f, 1, SC_NIL);
	} else {
		read_raw(j, 1);
	}
}

void sc_super_soukoban_encode(struct sc_job *j)
{
	struct sc_out raw = raw_block(j, 1);

	for (u32 type = 0; type < 4; type++) {
		struct lzss f = soukoban(type);
		struct sc_out o = write_items(j, &f, NULL);

		o.p[0] = (u8)type;
		sc_offer(j, &o);
	}
	raw.p[0] = 4;
	sc_offer(j, &raw);
}

/* Dragon Knight 4: a negative size announces raw data. */
static const struct lzss dragon_knight = { .header = 2,
					   .size_form = WORD,
					   .bits = SC_MSB8,
					   .literal = 0,
					   .origin = COMPLEMENT,
					   .base = 0x800,
					   .window = 0x800,
					   .dist = 0x800,
					   .min = 2,
					   .max = 0x21,
					   .low = 8,
					   .high = 0,
					   .len = 3,
					   .fill = -1 };

void sc_dragon_knight_decode(struct sc_job *j)
{
	u32 size = read_field(j, 0, WORD);

	if (size > 0x8000) {
		sc_expect(j, 0x10001 - size);
		read_raw(j, 2);
	} else {
		sc_expect(j, size);
		read_items(j, &dragon_knight, 2, SC_NIL);
	}
	if (j->param) /* 4bpp variant */
		sc_tiles_unpack(j->out, j->size, SC_TILE_COLUMNS);
}

void sc_dragon_knight_encode(struct sc_job *j)
{
	u8 *tiles;
	struct sc_out o;

	if (j->param) {
		tiles = sc_alloc(j, j->n);
		sc_tiles_pack(j->src, tiles, j->n, SC_TILE_COLUMNS);
		j->src = tiles;
	}
	o = write_items(j, &dragon_knight, NULL);
	if (j->n >= 2 && o.n >= j->n + 2) {
		o = raw_block(j, 2);
		sc_set16(o.p, 0x10001 - j->n);
	}
	sc_offer(j, &o);
}

/*
 * Kiki Kaikai and Wild Guns: a type byte before the size. Kiki Kaikai only
 * knows types 0 and 1; type 2 is an RLE by 16-bit words.
 */
static const struct lzss kiki_kaikai = { .header = 3,
					 .size_at = 1,
					 .size_form = WORD,
					 .bits = SC_LSB16,
					 .literal = 0,
					 .origin = BACK,
					 .base = 1,
					 .window = 0x800,
					 .dist = 0x800,
					 .min = 3,
					 .max = 0x22,
					 .low = 0,
					 .high = 8,
					 .len = 11,
					 .fill = -1 };

static void words_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 3, 0);
	u32 last = 0, odd = j->limit & 1;

	if (odd)
		last = sc_u8(&in);
	while (j->size + odd < j->limit) {
		u32 b = sc_u8(&in), type = b >> 6, n = b & 0x3f, v;

		if (type == 0) {
			sc_raw(&in, 2 * n + 2);
			continue;
		}
		v = sc_u16(&in);
		for (n += 2; n > 0; n--) {
			sc_put(j, v);
			sc_put(j, v >> 8);
			v += type == 2 ? 1 : type == 3 ? 0xffff : 0;
		}
	}
	if (odd)
		sc_put(j, last);
	sc_done(&in);
}

void sc_kiki_kaikai_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 type = sc_u8(&in);

	sc_expect16(j, sc_u16(&in));
	if (type == 0)
		read_raw(j, 3);
	else if (type == 1)
		read_items(j, &kiki_kaikai, 3, SC_NIL);
	else if (type == 2)
		words_decode(j);
	else
		sc_fail(j);
}

/*
 * Repeated words are found by comparison with their neighbor: length[] counts
 * the bytes that follow the same progression.
 */
struct words {
	u32 length, delta;
};

enum { WORDS_RAW, WORDS_SAME, WORDS_UP, WORDS_DOWN };

static const struct sc_cmd words_cmds[] = {
	{ .tag = WORDS_RAW,
	  .src = SC_LITERAL,
	  .min = 2,
	  .max = 0x80,
	  .step = 2,
	  .per = 2,
	  .cost = 1 },
	{ .tag = WORDS_SAME,
	  .src = SC_BY_HOOK,
	  .min = 4,
	  .max = 0x82,
	  .step = 2,
	  .cost = 3 },
	{ .tag = WORDS_UP,
	  .src = SC_BY_HOOK,
	  .min = 4,
	  .max = 0x82,
	  .step = 2,
	  .cost = 3 },
	{ .tag = WORDS_DOWN,
	  .src = SC_BY_HOOK,
	  .min = 4,
	  .max = 0x82,
	  .step = 2,
	  .cost = 3 },
};

static void words_hook(struct sc_plan *p, u32 i, void *user)
{
	struct words *w = user;
	u32 delta;

	if (i & 1 || i + 4 > p->n)
		return;
	delta = (sc_pair(p->s + i + 2) - sc_pair(p->s + i)) & 0xffff;
	w->length = w->length && delta == w->delta ? w->length + 2 : 4;
	w->delta = delta;
	for (u32 k = WORDS_SAME; k <= WORDS_DOWN; k++)
		if (delta == (k == WORDS_SAME ? 0 : k == WORDS_UP ? 1 : 0xffff))
			sc_plan_try(p, i, &words_cmds[k], 4,
				    sc_min(0x82, w->length), 0);
}

static struct sc_out words_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 3, 0);
	struct words w = { 0, 0 };
	struct sc_plan p;
	struct sc_step c;

	if (j->n & 1)
		sc_w8(&o, j->src[j->n - 1]);
	if (j->n >= 2) {
		sc_plan_init(&p, j, j->src, j->n & ~1u, 0, 0);
		p.hook = words_hook;
		p.user = &w;
		sc_plan_add(&p, words_cmds, SC_COUNT(words_cmds));
		sc_plan_solve(&p);
		while (sc_plan_next(&p, &c)) {
			if (c.tag == WORDS_RAW) {
				sc_w8(&o, c.len / 2 - 1);
				sc_wn(&o, p.s + c.at, c.len);
			} else {
				sc_w8(&o, (u32)c.tag << 6 | (c.len / 2 - 2));
				sc_wn(&o, p.s + c.at, 2);
			}
		}
	}
	o.p[0] = 2;
	sc_set16(o.p + 1, j->n);
	return o;
}

void sc_kiki_kaikai_encode(struct sc_job *j)
{
	struct sc_out o = write_items(j, &kiki_kaikai, NULL),
		      raw = raw_block(j, 3);

	o.p[0] = 1;
	sc_offer(j, &o);
	sc_set16(raw.p + 1, j->n);
	sc_offer(j, &raw);
	if (j->param) { /* Wild Guns */
		o = words_encode(j);
		sc_offer(j, &o);
	}
}

/* ================================================================== */
/* Tables */
/* ================================================================== */

/*
 * Length on 4 bits, distance on 12, stored as "dddddddd DDDDllll": the LZSS of
 * Haruhiko Okumura, whose ring buffer starts being filled 18 bytes before its
 * end.
 */
#define OKUMURA                                                           \
	.bits = SC_LSB8, .literal = 1, .origin = RING, .base = 0u - 0x12, \
	.window = 0x1000, .min = 3, .max = 0x12, .low = 0, .high = 12,    \
	.len = 8

/*
 * Buffer full of spaces; the games differ by the part of it that is usable.
 */
#define PACHIO(space)          \
	{ .header = 4,         \
	  .size_form = WORD,   \
	  .packed_at = 2,      \
	  .packed_form = WORD, \
	  .packed_bias = 4,    \
	  OKUMURA,             \
	  .dist = 0x1000,      \
	  .pad = space,        \
	  .fill = 0x20 }
/* Buffer full of zeros. */
#define ZEROS .pad = 0x12, .fill = 0

const struct lzss sc_super_dunk_star = PACHIO(0x01),
		  sc_action_pachio = PACHIO(0x04),
		  sc_keiba_eight = PACHIO(0x06), sc_dekitate_1 = PACHIO(0x0c),
		  sc_keirin_ou = PACHIO(0x10), sc_dekitate_2 = PACHIO(0x12);

const struct lzss sc_lemmings = { .header = 2,
				  .packed_form = WORD,
				  .packed_bias = 2,
				  OKUMURA,
				  .dist = 0x1000,
				  ZEROS };
const struct lzss sc_maka_maka = { .header = 2,
				   .packed_form = WORD,
				   .packed_bias = 2,
				   OKUMURA,
				   .dist = 0xfff,
				   ZEROS };
const struct lzss sc_gionbana = { .header = 3,
				  .packed_form = TRIPLE,
				  .packed_bias = 3,
				  OKUMURA,
				  .dist = 0x1000,
				  ZEROS };
const struct lzss sc_final_stretch = { .header = 4,
				       .size_form = WORD,
				       .packed_at = 2,
				       .packed_form = WORD,
				       .packed_bias = 4,
				       OKUMURA,
				       .dist = 0x1000,
				       ZEROS };
const struct lzss sc_dq12 = { .header = 2,
			      .size_form = WORD_BE,
			      OKUMURA,
			      .dist = 0x1000,
			      ZEROS };
const struct lzss sc_dq5_2 = { .header = 2,
			       .size_form = WORD,
			       OKUMURA,
			       .dist = 0x1000,
			       ZEROS };
const struct lzss sc_odekake_lester = { .header = 2,
					.size_form = WORD,
					OKUMURA,
					.dist = 0xfff,
					ZEROS };
const struct lzss sc_ihatovo = { .header = 4,
				 .size_form = LONG,
				 OKUMURA,
				 .dist = 0x1000,
				 ZEROS };
const struct lzss sc_super_jinsei = { .header = 0,
				      OKUMURA,
				      .dist = 0x1000,
				      ZEROS };
const struct lzss sc_hanjuku_hero = { .header = 8,
				      .size_at = 4,
				      .size_form = LONG,
				      .packed_form = LONG,
				      .packed_bias = 8,
				      OKUMURA,
				      .dist = 0x1000,
				      .pad = HANJUKU_PAD,
				      .fill = -1 };

const struct lzss sc_ff5 = { .header = 2,
			     .size_form = WORD,
			     .bits = SC_LSB8,
			     .literal = 1,
			     .origin = RING,
			     .base = 0u - 0x22,
			     .window = 0x800,
			     .dist = 0x7ff,
			     .min = 3,
			     .max = 0x22,
			     .low = 0,
			     .high = 13,
			     .len = 8,
			     .pad = 0x22,
			     .fill = 0 };
const struct lzss sc_ff6 = { .header = 2,
			     .packed_form = WORD,
			     .bits = SC_LSB8,
			     .literal = 1,
			     .origin = RING,
			     .base = 0u - 0x22,
			     .window = 0x800,
			     .dist = 0x800,
			     .min = 3,
			     .max = 0x22,
			     .low = 0,
			     .high = 8,
			     .len = 11,
			     .pad = 0x22,
			     .fill = 0 };
const struct lzss sc_trials_lzss = { .header = 0,
				     .bits = SC_LSB8,
				     .literal = 1,
				     .origin = RING,
				     .base = 0u - 0x12,
				     .window = 0x800,
				     .dist = 0x800,
				     .min = 3,
				     .max = 0x12,
				     .low = 0,
				     .high = 12,
				     .len = 8,
				     .pad = 0x12,
				     .fill = 0,
				     .spare = 1 };
const struct lzss sc_super_picross = { .header = 2,
				       .size_form = WORD,
				       .bits = SC_LSB8,
				       .literal = 1,
				       .origin = RING,
				       .base = 0u - 0x12,
				       .window = 0x1000,
				       .dist = 0x1000,
				       .min = 3,
				       .max = 0x12,
				       .low = 4,
				       .high = 12,
				       .len = 0,
				       .pad = 0x12,
				       .fill = 0 };
const struct lzss sc_picross_np = { .header = 2,
				    .size_form = WORD,
				    .bits = SC_LSB8,
				    .literal = 1,
				    .origin = RING,
				    .window = 0x1000,
				    .dist = 0x1000,
				    .min = 3,
				    .max = 0x12,
				    .low = 4,
				    .high = 12,
				    .len = 0,
				    .fill = 0 };
const struct lzss sc_rs3 = { .header = 2,
			     .packed_form = WORD,
			     .packed_bias = 2,
			     .bits = SC_LSB8,
			     .literal = 1,
			     .origin = BACK,
			     .window = 0x1000,
			     .dist = 0xfff,
			     .min = 3,
			     .max = 0x12,
			     .low = 0,
			     .high = 12,
			     .len = 8,
			     .fill = -1 };
const struct lzss sc_tenchi_wo_kurau = { .header = 2,
					 .size_form = WORD,
					 .bits = SC_LSB8,
					 .literal = 1,
					 .origin = BACK,
					 .window = 0x1000,
					 .dist = 0xfff,
					 .min = 3,
					 .max = 0x12,
					 .low = 0,
					 .high = 8,
					 .len = 12,
					 .fill = -1 };
const struct lzss sc_wizardry5_2 = { .header = 0,
				     .bits = SC_LSB8,
				     .literal = 0,
				     .origin = SLIDE,
				     .window = 0x400,
				     .dist = 0x400,
				     .min = 3,
				     .max = 0x42,
				     .low = 0,
				     .high = 8,
				     .len = 10,
				     .fill = -1 };
const struct lzss sc_wizardry6 = { .header = 2,
				   .packed_form = WORD,
				   .packed_bias = 2,
				   .bits = SC_LSB8,
				   .literal = 0,
				   .origin = SLIDE,
				   .window = 0x800,
				   .dist = 0x800,
				   .min = 3,
				   .max = 0x22,
				   .low = 0,
				   .high = 8,
				   .len = 11,
				   .fill = -1 };
/* Method 3 of Gun Hazard (see codec_sfc_tiles.c). */
const struct lzss sc_gun_hazard_3 = { .header = 3,
				      .size_at = 1,
				      .size_form = WORD,
				      .bits = SC_LSB8,
				      .literal = 1,
				      .origin = BACK,
				      .window = 0x1000,
				      .dist = 0xfff,
				      .min = 3,
				      .max = 0x12,
				      .low = 0,
				      .high = 12,
				      .len = 8,
				      .fill = -1 };

/* ProtonNoir's formats. */
const struct lzss sc_ghoul_patrol = { .header = 2,
				      .packed_form = WORD,
				      .packed_bias = 2,
				      OKUMURA,
				      .dist = 0x1000,
				      .pad = 0x12,
				      .fill = 0x20 };
const struct lzss sc_pitfall = { .header = 2,
				 .size_form = WORD,
				 .bits = SC_LSB8,
				 .literal = 1,
				 .origin = RING,
				 .window = 0x1000,
				 .dist = 0x1000,
				 .min = 3,
				 .max = 0x12,
				 .low = 0,
				 .high = 8,
				 .len = 12,
				 .fill = 0 };
/* Distance 0 is the end marker (see codec_sfc_more.c). */
/* Mega Man X2 ($80:B25E): size in the block table */
const struct lzss sc_mega_man_x2 = { .header = 0,
				     .bits = SC_MSB8,
				     .literal = 0,
				     .origin = BACK,
				     .window = 0x400,
				     .dist = 0x3ff,
				     .min = 0,
				     .max = 0x3f,
				     .low = 8,
				     .high = 0,
				     .len = 2,
				     .fill = -1 };
const struct lzss sc_doom_troopers = { .header = 0,
				       .bits = SC_LSB8,
				       .literal = 1,
				       .origin = BACK,
				       .window = 0x1000,
				       .dist = 0xfff,
				       .min = 3,
				       .max = 0x12,
				       .low = 0,
				       .high = 12,
				       .len = 8,
				       .fill = -1 };
