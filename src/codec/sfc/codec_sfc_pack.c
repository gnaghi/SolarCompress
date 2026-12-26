/*
 * codec_sfc_pack.c - compressors that came from the PC: DIET, Rob Northen
 * (method 2), and their cousins. Bits read by words or by bytes, and between
 * them the low byte of the distances.
 */
#include <string.h>

#include "codec/sfc_formats.h"

enum { LITERAL, COPY, COPY_2, COPY_2_FAR, RUN, ZEROS, BYTES };

static const struct sc_cmd one_byte = SC_BYTES(LITERAL, 1, 1, 9, 0);

/* ------------------------------ Tamolympic ------------------------- */

/* Lengths, shared with DIET. The last code is followed by a byte. */
static const struct sc_range diet_len[] = {
	{ 0x03, 0x03, 1, 1, 0, 0, 0 },	      { 0x04, 0x04, 2, 1, 0, 0, 0 },
	{ 0x05, 0x05, 3, 1, 0, 0, 0 },	      { 0x06, 0x06, 4, 1, 0, 0, 0 },
	{ 0x07, 0x08, 6, 1 << 1, 0, 0, 0 },   { 0x09, 0x10, 9, 0, 0, 0, 0 },
	{ 0x11, 0x110, 14, 1 << 8, 0, 8, 0 },
};

#define DIET_LENS SC_COUNT(diet_len)

/*
 * High bits of the distances (distance / 256), after their low byte.
 */
static const struct sc_range tamo_high[] = {
	{ 0x00, 0x00, 1, 0x0000, 0x0000, 0, 0 },
	{ 0x01, 0x02, 3, 0x0004, 0x0002, 0, 0 },
	{ 0x03, 0x06, 5, 0x0014, 0x000a, 0, 0 },
	{ 0x07, 0x0e, 7, 0x0054, 0x002a, 0, 0 },
	{ 0x0f, 0x1e, 9, 0x0154, 0x00aa, 0, 0 },
	{ 0x1f, 0x3e, 11, 0x0554, 0x02aa, 0, 0 },
	{ 0x3f, 0xbe, 13, 0x1554, 0x0aab, 0, 0 },
};

/* the same, with their cost, for the encoder */
static const struct sc_range tamo_dist[] = {
	{ 0x0001, 0x00ff, 9, 0, 0, 0, 0 },  { 0x0100, 0x02ff, 11, 0, 0, 0, 0 },
	{ 0x0300, 0x06ff, 13, 0, 0, 0, 0 }, { 0x0700, 0x0eff, 15, 0, 0, 0, 0 },
	{ 0x0f00, 0x1eff, 17, 0, 0, 0, 0 }, { 0x1f00, 0x3eff, 19, 0, 0, 0, 0 },
	{ 0x3f00, 0xbeff, 21, 0, 0, 0, 0 },
};

/* The byte that ends a length precedes the loading of the next word. */
static u32 tamo_read_len(struct sc_in *in)
{
	u32 zeros = 0;

	while (zeros < 6 && !sc_bit(in))
		zeros++;
	switch (zeros) {
	case 0:
	case 1:
	case 2:
	case 3:
		return zeros + 3;
	case 4:
		return 7 + sc_bit(in);
	case 6:
		return 9 + sc_bits(in, 3);
	default:
		sc_in_trim(in);
		zeros = sc_u8(in);
		sc_in_ready(in);
		return 0x11 + zeros;
	}
}

static void tamo_write_len(struct sc_out *o, u32 len)
{
	if (len < 0x11) {
		sc_wrange(o, o, diet_len, DIET_LENS, len);
	} else {
		sc_wbits(o, 1, 6);
		sc_out_trim(o);
		sc_w8(o, len - 0x11);
		sc_out_ready(o);
	}
}

void sc_tamolympic_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB16 | SC_PRE);

	sc_expect16(j, sc_u16(&in));
	sc_in_ready(&in);
	while (sc_more(j)) {
		u32 b, v;

		if (sc_bit(&in)) {
			sc_in_trim(&in);
			sc_put(j, sc_u8(&in));
			sc_in_ready(&in);
			continue;
		}
		b = sc_u8(&in);
		if (!sc_bit(&in)) { /* two-byte copy, or zeros */
			if (sc_bit(&in))
				sc_copy(j, 0x100 + (sc_bits(&in, 3) << 8 | b),
					2);
			else if (b)
				sc_copy(j, b, 2);
			else
				sc_put_run(j, 0, tamo_read_len(&in));
			continue;
		}
		v = sc_need(&in, tamo_high, SC_COUNT(tamo_high));
		if (v || b) {
			sc_copy(j, v << 8 | b, tamo_read_len(&in));
			continue;
		}
		b = sc_u8(&in);
		if (sc_bit(&in))
			sc_raw(&in, b + 0x14);
		else
			sc_put_run(j, b, tamo_read_len(&in));
	}
	sc_in_trim(&in);
	sc_done(&in);
}

static const struct sc_cmd tamolympic_cmds[] = {
	SC_BYTES(BYTES, 0x14, 0x113, 20, 8),
	SC_COPIES(COPY_2, 2, 2, 11, 0xff),
	SC_COPIES(COPY_2_FAR, 2, 2, 14, 0x8ff),
};

static void tamolympic_write(struct sc_out *o, const struct sc_plan *p,
			     const struct sc_step *c)
{
	u32 b = p->s[c->at];

	sc_wbit(o, c->tag == LITERAL);
	switch (c->tag) {
	case LITERAL:
		sc_out_trim(o);
		sc_w8(o, b);
		sc_out_ready(o);
		break;
	case COPY_2:
	case COPY_2_FAR:
		sc_w8(o, c->dist);
		if (c->dist < 0x100)
			sc_wbits(o, 0, 2);
		else
			sc_wbits(o, 8 | ((c->dist >> 8) - 1), 5);
		break;
	case ZEROS:
		sc_w8(o, 0);
		sc_wbits(o, 0, 2);
		tamo_write_len(o, c->len);
		break;
	case RUN:
	case BYTES:
		sc_w8(o, 0);
		sc_wbits(o, 2, 2);
		sc_w8(o, c->tag == RUN ? b : c->len - 0x14);
		sc_wbit(o, c->tag == BYTES);
		if (c->tag == RUN)
			tamo_write_len(o, c->len);
		else
			sc_wn(o, p->s + c->at, c->len);
		break;
	default:
		sc_w8(o, c->dist);
		sc_wbit(o, 1);
		sc_wrange(o, o, tamo_high, SC_COUNT(tamo_high), c->dist >> 8);
		tamo_write_len(o, c->len);
		break;
	}
}

void sc_tamolympic_encode(struct sc_job *j)
{
	static const struct sc_cmd copy = { .tag = COPY,
					    .src = SC_COPY,
					    .cost = 2 };
	struct sc_out o = sc_new(j, 2, SC_MSB16 | SC_PRE);
	struct sc_plan p;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, &one_byte, 1);
	sc_plan_add(&p, tamolympic_cmds, SC_COUNT(tamolympic_cmds));
	for (u32 k = 0; k < DIET_LENS; k++) {
		struct sc_cmd run = { .tag = RUN,
				      .src = SC_RUN,
				      .when = SC_NOT_ZERO };
		run.min = diet_len[k].min;
		run.max = diet_len[k].max;
		run.cost = 20 + diet_len[k].bits;
		sc_plan_add(&p, &run, 1);
		run.tag = ZEROS;
		run.when = SC_ZERO;
		run.cost -= 9;
		sc_plan_add(&p, &run, 1);
	}
	sc_plan_ranges(&p, copy, tamo_dist, SC_COUNT(tamo_dist), diet_len,
		       DIET_LENS);
	sc_plan_solve(&p);
	sc_out_ready(&o);
	sc_plan_write(&p, &o, tamolympic_write);
	sc_out_trim(&o);
	sc_set16(o.p, j->n);
	sc_offer(j, &o);
}

/* --------------------------- Rob Northen, method 2 ----------------- */

struct rnc2 {
	u32 header;
	u32 ranges; /* number of distance ranges of the game */
};

const struct rnc2 sc_rnc_2 = { 0x12, 5 }, sc_spirou = { 2, 5 },
		  sc_smurfs = { 2, 3 };

#define RNC_SIGNATURE 0x524e4302u /* "RNC", 2 */
#define RNC_BYTES 0x100u /* sequence of raw bytes */
#define RNC_BYTES_MIN 12u
/*
 * The original compressor stops at 255: beyond, the length byte (f8 to ff)
 * depends on the console. The 68000 and PC routines copy 256 to 263 bytes,
 * those of the Super Nintendo and the Game Boy overflow.
 */
#define RNC_LEN_MAX 0xffu
static const struct sc_range rnc_len[] = {
	{ 2, 2, 2, 0x2, 0, 0, 0 }, /* distance of a single byte */
	{ RNC_BYTES, RNC_BYTES, 4, 0x7, 0, 0, 0 },
	{ 3, 3, 3, 0x6, 0, 0, 0 },
	{ 4, 5, 3, 0x0, 0x2, 0, 0 },
	{ 6, 8, 4, 0x2, 0x5, 0, 0 },
	{ 9, RNC_LEN_MAX, 11, 0x701, 0, 8, 0 },
};

static const struct sc_range rnc_dist[] = {
	{ 0x001, 0x100, 9, 0x0000, 0x00ff, 8, 0 },
	{ 0x101, 0x0200, 11, 0x0600, 0x00ff, 8, 0 },
	{ 0x201, 0x400, 12, 0x0800, 0x01ff, 8, 0 },
	{ 0x401, 0x0800, 13, 0x1500, 0x0aff, 8, 0 },
	{ 0x801, 0x1000, 14, 0x2800, 0x15ff, 8, 0 },
};

void sc_rnc_2_decode(struct sc_job *j)
{
	const struct rnc2 *f = j->param;
	struct sc_in in = sc_open(j, 0, SC_MSB8);

	if (f->header == 2) {
		if (sc_u16b(&in) != RNC_SIGNATURE >> 16)
			sc_fail(j);
	} else {
		if (sc_u32b(&in) != RNC_SIGNATURE)
			sc_fail(j);
		sc_expect(j, sc_u32b(&in));
		in = sc_open(j, f->header, SC_MSB8);
	}
	if (sc_bits(&in, 2)) /* protected or encrypted */
		sc_fail(j);
	for (;;) {
		u32 len, dist;

		if (!sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
		} else if (!sc_range(&in, &in, rnc_len, SC_COUNT(rnc_len),
				     &len)) {
			len &= 0xff; /* byte read after 1111 */
			if (len)
				sc_copy(j, sc_need(&in, rnc_dist, f->ranges),
					len + 8);
			else if (!sc_bit(&in)) /* 1: another piece follows */
				break;
		} else if (len == RNC_BYTES) {
			sc_raw(&in, 4 * sc_bits(&in, 4) + RNC_BYTES_MIN);
		} else {
			dist = len == 2 ? sc_u8(&in) + 1 :
					  sc_need(&in, rnc_dist, f->ranges);
			sc_copy(j, dist, len);
		}
	}
	sc_done(&in);
}

static void rnc_2_write(struct sc_out *o, const struct rnc2 *f,
			const struct sc_plan *p, const struct sc_step *c)
{
	sc_wbit(o, c->tag != LITERAL);
	switch (c->tag) {
	case LITERAL:
		sc_w8(o, p->s[c->at]);
		break;
	case BYTES:
		sc_wrange(o, o, rnc_len, SC_COUNT(rnc_len), RNC_BYTES);
		sc_wbits(o, (c->len - RNC_BYTES_MIN) / 4, 4);
		sc_wn(o, p->s + c->at, c->len);
		break;
	default:
		sc_wrange(o, o, rnc_len, SC_COUNT(rnc_len), c->len);
		if (c->len == 2)
			sc_w8(o, c->dist - 1);
		else
			sc_wrange(o, o, rnc_dist, f->ranges, c->dist);
		break;
	}
}

static void rnc_2_header(struct sc_job *j, struct sc_out *o, u32 header,
			 int ahead)
{
	const u32 packed = o->n - header;

	if (header == 2) {
		sc_set16b(o->p, RNC_SIGNATURE >> 16);
		return;
	}
	sc_set32b(o->p, RNC_SIGNATURE);
	sc_set32b(o->p + 4, j->n);
	sc_set32b(o->p + 8, packed);
	sc_set16b(o->p + 12, sc_crc16(j->src, j->n));
	sc_set16b(o->p + 14, sc_crc16(o->p + header, packed));
	/* margin to decompress in place, number of pieces */
	o->p[16] = sc_rnc_margin(ahead, j->n, packed);
	o->p[17] = 1;
}

void sc_rnc_2_encode(struct sc_job *j)
{
	static const struct sc_cmd cmds[] = {
		{ .tag = BYTES,
		  .src = SC_LITERAL,
		  .step = 4,
		  .min = RNC_BYTES_MIN,
		  .max = 72,
		  .cost = 9,
		  .per = 32 },
		SC_COPIES(COPY, 2, 2, 11, 0x100),
	};
	static const struct sc_cmd copy = { .tag = COPY,
					    .src = SC_COPY,
					    .cost = 1 };
	const struct rnc2 *f = j->param;
	struct sc_out o = sc_new(j, f->header, SC_MSB8);
	struct sc_plan p;
	struct sc_step c;
	int ahead = 0; /* largest lead of the writing over the reading */

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, &one_byte, 1);
	sc_plan_add(&p, cmds, SC_COUNT(cmds));
	sc_plan_ranges(&p, copy, rnc_dist, f->ranges, rnc_len + 2,
		       SC_COUNT(rnc_len) - 2);
	sc_plan_solve(&p);
	sc_wbits(&o, 0, 2);
	while (sc_plan_next(&p, &c)) {
		int now;

		rnc_2_write(&o, f, &p, &c);
		now = (int)(c.at + c.len - (o.n - f->header));
		if (now > ahead)
			ahead = now;
	}
	sc_wbits(&o, 0xf, 4);
	sc_w8(&o, 0);
	sc_wbit(&o, 0);
	rnc_2_header(j, &o, f->header, ahead);
	sc_offer(j, &o);
}

/* ------------------------------- DIET ------------------------------ */

#define DIET_BITS (SC_LSB16 | SC_PRE)

/*
 * The distance is counted from the end of its range. Its low byte comes first,
 * then these high bits; range k goes up to 0x200 << k.
 */
static const struct sc_range diet_high[] = {
	{ 0x00, 0x01, 2, 0x01, 0x02, 0, 0 },
	{ 0x02, 0x03, 3, 0x01, 0x04, 0, 0 },
	{ 0x04, 0x07, 5, 0x01, 0x12, 0, 0 },
	{ 0x08, 0x0f, 7, 0x01, 0x4a, 0, 0 },
	{ 0x10, 0x1f, 8, 0x00, 0x95, 0, 0 },
};

/* the same, with their cost, for the encoder */
static const struct sc_range diet_dist[] = {
	{ 0x0001, 0x0200, 10, 0, 0, 0, 0 }, { 0x0201, 0x0400, 11, 0, 0, 0, 0 },
	{ 0x0401, 0x0800, 13, 0, 0, 0, 0 }, { 0x0801, 0x1000, 15, 0, 0, 0, 0 },
	{ 0x1001, 0x2000, 16, 0, 0, 0, 0 },
};

#define DIET_NEAR 0x100u
#define DIET_FAR 0x900u

static void diet_read(struct sc_job *j, struct sc_in *in)
{
	sc_in_ready(in);
	for (;;) {
		u32 b, k;

		if (sc_bit(in)) {
			sc_put(j, sc_u8(in));
		} else if (!sc_bit(in)) {
			b = sc_u8(in);
			if (sc_bit(in))
				sc_copy(j, DIET_FAR - (sc_bits(in, 3) << 8 | b),
					2);
			else if (b == 0xff)
				break;
			else
				sc_copy(j, DIET_NEAR - b, 2);
		} else {
			b = sc_u8(in);
			k = sc_need(in, diet_high, SC_COUNT(diet_high));
			b |= (k < 2 ? k : k - (1u << sc_log2(k))) << 8;
			b = (0x200u << sc_log2(k)) - b;
			sc_copy(j, b, sc_need(in, diet_len, DIET_LENS));
		}
	}
	sc_in_trim(in);
	sc_done(in);
}

/*
 * Copies without overlap (Pac-in-Time): among the closest origins.
 */
#define CHAIN_MAX 512u
static const struct sc_cmd diet_apart[] = {
	SC_HOOKED(COPY_2, 2, 2, 11),
	SC_HOOKED(COPY_2_FAR, 2, 2, 14),
};

struct apart {
	struct sc_cmd cmd[SC_COUNT(diet_dist)][DIET_LENS];
	/* for each position, previous one where the same pair starts */
	u32 *last;
};

static void apart_hook(struct sc_plan *p, u32 i, void *user)
{
	const struct apart *a = user;
	u32 best = 2, steps = 0, k = i;

	while (k != SC_NIL && i - k < 2)
		k = a->last[k];
	if (k != SC_NIL && i - k <= DIET_FAR)
		sc_plan_try(p, i, &diet_apart[i - k > DIET_NEAR], 2, 2, k);
	for (k = sc_plan_previous(p, i); k != SC_NIL;
	     k = sc_plan_previous(p, k)) {
		u32 dist = i - k, len = sc_min(sc_plan_common(p, i, k), dist),
		    d = 0;

		if (dist > 0x2000 || best >= 0x110 || ++steps > CHAIN_MAX)
			break;
		if (len <= best)
			continue;
		while (diet_dist[d].max < dist)
			d++;
		/*
		 * Lengths up to best were tried from closer, hence at a
		 * lower cost.
		 */
		for (u32 n = 0; n < DIET_LENS; n++) {
			const struct sc_cmd *c = &a->cmd[d][n];
			u32 from = sc_max(best + 1, c->min),
			    to = sc_min(len, c->max);
			if (from == to)
				sc_plan_relax(p, i, c, from, c->cost, k);
			else if (from < to)
				sc_plan_try(p, i, c, from, to, k);
		}
		best = len;
	}
}

static void plan_apart(struct sc_plan *p)
{
	struct apart *a = sc_alloc(p->j, sizeof(*a));

	a->last = sc_plan_pairs(p);
	sc_plan_add(p, diet_apart, 2);
	for (u32 d = 0; d < SC_COUNT(diet_dist); d++)
		for (u32 n = 0; n < DIET_LENS; n++) {
			struct sc_cmd c = { .tag = COPY, .src = SC_BY_HOOK };

			c.min = diet_len[n].min;
			c.max = diet_len[n].max;
			c.cost = 2 + diet_dist[d].bits + diet_len[n].bits;
			a->cmd[d][n] = c;
			sc_plan_add(p, &c, 1);
		}
	p->hook = apart_hook;
	p->user = a;
}

static void diet_put(struct sc_out *o, const struct sc_plan *p,
		     const struct sc_step *c)
{
	const struct sc_range *d;
	u32 v;

	switch (c->tag) {
	case LITERAL:
		sc_wbit(o, 1);
		sc_w8(o, p->s[c->at]);
		break;
	case COPY_2:
	case COPY_2_FAR:
		v = DIET_FAR - c->dist;
		sc_wbits(o, 0, 2);
		sc_w8(o, v);
		if (c->dist <= DIET_NEAR)
			sc_wbit(o, 0);
		else
			sc_wbits(o, 8 | v >> 8, 4);
		break;
	default:
		d = sc_range_of(diet_dist, SC_COUNT(diet_dist), c->dist);
		v = d->max - c->dist;
		sc_wbits(o, 1, 2);
		sc_w8(o, v);
		sc_wrange(o, o, diet_high, SC_COUNT(diet_high),
			  diet_high[d - diet_dist].min + (v >> 8));
		sc_wrange(o, o, diet_len, DIET_LENS, c->len);
		break;
	}
}

static struct sc_out diet_write(struct sc_job *j, u32 header, int apart)
{
	static const struct sc_cmd cmds[] = {
		SC_COPIES2(COPY_2, 2, 2, 11, DIET_NEAR),
		SC_COPIES2(COPY_2_FAR, 2, 2, 14, DIET_FAR),
	};
	static const struct sc_cmd copy = { .tag = COPY,
					    .src = SC_COPY,
					    .cost = 2 };
	struct sc_out o = sc_new(j, header, DIET_BITS);
	struct sc_plan p;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, &one_byte, 1);
	if (apart) {
		plan_apart(&p);
	} else {
		sc_plan_add(&p, cmds, SC_COUNT(cmds));
		sc_plan_ranges(&p, copy, diet_dist, SC_COUNT(diet_dist),
			       diet_len, DIET_LENS);
	}
	sc_plan_solve(&p);
	sc_out_ready(&o);
	sc_plan_write(&p, &o, diet_put);
	sc_wbits(&o, 0, 2);
	sc_w8(&o, 0xff);
	sc_wbit(&o, 0);
	sc_out_trim(&o);
	return o;
}

#define DIET_HEADER 0x11u
static const u8 diet_signature[9] = { 0xb4, 0x4c, 0xcd, 0x21, 0x9d,
				      0x89, 'd',  'l',	'z' };

void sc_diet_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, DIET_HEADER, DIET_BITS);

	if (j->n < DIET_HEADER ||
	    memcmp(j->src + 6, diet_signature + 6, 3) != 0)
		sc_fail(j);
	sc_expect(j, (u32)(j->src[14] >> 2) << 16 | sc_pair(j->src + 15));
	diet_read(j, &in);
}

void sc_diet_encode(struct sc_job *j)
{
	struct sc_out o = diet_write(j, DIET_HEADER, 0);
	u32 packed = o.n - DIET_HEADER;

	memcpy(o.p, diet_signature, sizeof(diet_signature));
	o.p[9] = packed >> 16 & 15;
	sc_set16(o.p + 10, packed);
	sc_set16(o.p + 12, sc_crc16(o.p + DIET_HEADER, packed));
	o.p[14] = (u8)(j->n >> 16 << 2);
	sc_set16(o.p + 15, j->n);
	sc_offer(j, &o);
}

/* ------------------------------ Pac-in-Time ------------------------ */

/* Three methods, each with its signature: 0x3439 is that of DIET. */

/*
 * 0xa44a: copies at even distances only. "Half-distances" counted from the end
 * of their range; when they have 8 bits or more, the first 8 form a byte.
 */
static const struct sc_range pac_a_len[] = {
	{ 0x02, 0x02, 3, 0x004, 0, 0, 0 },
	{ 0x03, 0x03, 3, 0x005, 0, 0, 0 },
	{ 0x04, 0x07, 4, 0x000, 0, 0, 0 },
	{ 0x08, 0x0f, 6, 0x010, 0, 0, 0 },
	{ 0x10, 0x1f, 8, 0x070, 0, 0, 0 },
	{ 0x20, 0x3f, 10, 0x180, 0, 0, 0 },
	{ 0x40, 0x7f, 11, 0x340, 0, 0, 0 },
	{ 0, 0, 2, 0x3, 0, 0, 0 }, /* literal byte */
};

/* sorted by cost; raw: bits after the prefix */
static const struct sc_range pac_a_dist[] = {
	{ 0x0001, 0x0010, 6, 0x04, 0, 3, 0 },
	{ 0x0011, 0x0020, 8, 0x1f, 0, 3, 0 },
	{ 0x0021, 0x0040, 8, 0x0a, 0, 4, 0 },
	{ 0x0041, 0x0080, 9, 0x0b, 0, 5, 0 },
	{ 0x0081, 0x0100, 8, 0x00, 0, 6, 0 },
	{ 0x0101, 0x0200, 10, 0x06, 0, 7, 0 },
	{ 0x0201, 0x0400, 12, 0x0e, 0, 8, 0 },
	{ 0x0401, 0x0800, 12, 0x03, 0, 9, 0 },
	{ 0x0801, 0x1000, 13, 0x02, 0, 10, 0 },
	{ 0x1001, 0x1ffe, 16, 0x1e, 0, 11, 0 },
};

/*
 * Reads the prefix: its codes have 2 to 5 bits, and none is the beginning of
 * another.
 */
static const struct sc_range *pac_a_prefix(struct sc_in *in)
{
	for (u32 code = 0, bits = 1; bits <= 5; bits++) {
		code = code << 1 | sc_bit(in);
		for (u32 k = 0; k < SC_COUNT(pac_a_dist); k++)
			if (pac_a_dist[k].bits - pac_a_dist[k].raw == bits &&
			    pac_a_dist[k].code == code)
				return &pac_a_dist[k];
	}
	sc_fail(in->j);
}

static void pac_a_read(struct sc_job *j, struct sc_in *in)
{
	sc_in_ready(in);
	for (;;) {
		u32 len = sc_need(in, pac_a_len, SC_COUNT(pac_a_len)), v;
		const struct sc_range *d;

		if (len == 0) {
			sc_put(j, sc_u8(in));
			continue;
		}
		d = pac_a_prefix(in);
		if (d->raw < 8) {
			v = sc_bits(in, d->raw);
		} else {
			v = sc_u8(in) << (d->raw - 8);
			v |= sc_bits(in, d->raw - 8);
		}
		if (v == 0 && d->raw == 11)
			break;
		sc_copy(j, (d->raw == 11 ? 0x2000 : d->max) - 2 * v, len);
	}
	sc_in_trim(in);
	sc_done(in);
}

static void pac_a_write_dist(struct sc_out *o, const struct sc_range *d, u32 v)
{
	sc_wbits(o, d->code, d->bits - d->raw);
	if (d->raw < 8) {
		sc_wbits(o, v, d->raw);
	} else {
		sc_w8(o, v >> (d->raw - 8));
		sc_wbits(o, v, d->raw - 8);
	}
}

static struct sc_out pac_a_write(struct sc_job *j)
{
	static const struct sc_cmd raw = SC_BYTES(LITERAL, 1, 1, 10, 0);
	static const struct sc_cmd copy = { .tag = COPY, .src = SC_COPY };
	struct sc_out o = sc_new(j, 2, DIET_BITS);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.same_parity = 1;
	sc_plan_add(&p, &raw, 1);
	sc_plan_ranges(&p, copy, pac_a_dist, SC_COUNT(pac_a_dist), pac_a_len,
		       SC_COUNT(pac_a_len) - 1);
	sc_plan_solve(&p);
	sc_out_ready(&o);
	while (sc_plan_next(&p, &c)) {
		const struct sc_range *d;

		sc_wrange(&o, &o, pac_a_len, SC_COUNT(pac_a_len),
			  c.tag == LITERAL ? 0 : c.len);
		if (c.tag == LITERAL) {
			sc_w8(&o, p.s[c.at]);
		} else {
			d = sc_range_of(pac_a_dist, SC_COUNT(pac_a_dist),
					c.dist);
			pac_a_write_dist(&o, d, (1u << d->raw) - c.dist / 2);
		}
	}
	sc_wrange(&o, &o, pac_a_len, SC_COUNT(pac_a_len), 2);
	pac_a_write_dist(&o, &pac_a_dist[SC_COUNT(pac_a_dist) - 1], 0);
	sc_out_trim(&o);
	sc_set16(o.p, 0xa44a);
	return o;
}

/*
 * 0xa55a: distance on 7 bits in a byte whose bit 0 announces a continuation.
 */
static const struct sc_range pac_b_len[] = {
	{ 0x02, 0x02, 1, 0x00, 0, 0, 0 },   { 0x03, 0x03, 4, 0x00f, 0, 0, 0 },
	{ 0x04, 0x07, 5, 0x10, 0, 0, 0 },   { 0x08, 0x0f, 6, 0x028, 0, 0, 0 },
	{ 0x10, 0x1f, 7, 0x60, 0, 0, 0 },   { 0x20, 0x3f, 10, 0x380, 0, 0, 0 },
	{ 0x40, 0x7f, 11, 0x740, 0, 0, 0 },
};

/* code and raw: prefix, and bits after it, of the continuation. */
static const struct sc_range pac_b_dist[] = {
	{ 0x0002, 0x0080, 8, 0, 0, 0, 0 },  { 0x0081, 0x0100, 10, 0, 0, 0, 0 },
	{ 0x0101, 0x0200, 11, 1, 0, 1, 0 }, { 0x0201, 0x0400, 13, 4, 0, 2, 0 },
	{ 0x0401, 0x0800, 14, 5, 0, 3, 0 }, { 0x0801, 0x1000, 15, 6, 0, 4, 0 },
	{ 0x1001, 0x2000, 16, 7, 0, 5, 0 },
};

static void pac_b_read(struct sc_job *j, struct sc_in *in)
{
	sc_in_ready(in);
	for (;;) {
		u32 len, b, k, more;

		if (sc_bit(in)) {
			sc_put(j, sc_u8(in));
			continue;
		}
		len = sc_need(in, pac_b_len, SC_COUNT(pac_b_len));
		b = sc_u8(in);
		if (b == 0xfe)
			break;
		if (!(b & 1)) {
			sc_copy(j, 0x80 - (b >> 1), len);
			continue;
		}
		/* ranges 1 and 2, or first bits of the others */
		k = sc_bits(in, 2);
		k = k < 2 ? k + 1 : 3 + ((k & 1) << 1 | sc_bit(in));
		more = pac_b_dist[k].raw;
		sc_copy(j,
			pac_b_dist[k].max -
				((b >> 1) << more | sc_bits(in, more)),
			len);
	}
	sc_in_trim(in);
	sc_done(in);
}

static struct sc_out pac_b_write(struct sc_job *j)
{
	static const struct sc_cmd copy = { .tag = COPY,
					    .src = SC_COPY2,
					    .cost = 1 };
	struct sc_out o = sc_new(j, 2, DIET_BITS);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, &one_byte, 1);
	sc_plan_ranges(&p, copy, pac_b_dist, SC_COUNT(pac_b_dist), pac_b_len,
		       SC_COUNT(pac_b_len));
	sc_plan_solve(&p);
	sc_out_ready(&o);
	while (sc_plan_next(&p, &c)) {
		const struct sc_range *d;
		u32 v;

		sc_wbit(&o, c.tag == LITERAL);
		if (c.tag == LITERAL) {
			sc_w8(&o, p.s[c.at]);
			continue;
		}
		sc_wrange(&o, &o, pac_b_len, SC_COUNT(pac_b_len), c.len);
		d = sc_range_of(pac_b_dist, SC_COUNT(pac_b_dist), c.dist);
		v = d->max - c.dist;
		sc_w8(&o, v >> d->raw << 1 | (d != pac_b_dist));
		if (d != pac_b_dist) {
			sc_wbits(&o, d->code, d->bits - 8 - d->raw);
			sc_wbits(&o, v, d->raw);
		}
	}
	sc_wbits(&o, 0, 2); /* 2-byte copy, at the forbidden distance 1 */
	sc_w8(&o, 0xfe);
	sc_out_trim(&o);
	sc_set16(o.p, 0xa55a);
	return o;
}

void sc_pac_in_time_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, DIET_BITS);

	switch (sc_u16(&in)) {
	case 0x3439:
		diet_read(j, &in);
		break;
	case 0xa44a:
		pac_a_read(j, &in);
		break;
	case 0xa55a:
		pac_b_read(j, &in);
		break;
	default:
		sc_fail(j);
	}
}

void sc_pac_in_time_encode(struct sc_job *j)
{
	struct sc_out o = pac_b_write(j);

	sc_offer(j, &o);
	o = pac_a_write(j);
	sc_offer(j, &o);
	o = diet_write(j, 2, 1);
	sc_set16(o.p, 0x3439);
	sc_offer(j, &o);
}
