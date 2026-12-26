/*
 * codec_sfc_codes.c - formats with variable-length codes: lengths and distances
 * are written with prefixes, described by sc_range tables common to both
 * directions.
 */
#include "codec/sfc_formats.h"

enum { LITERAL, COPY, NOTHING, SHORT, ZERO, DIRECT, FAR };

/* ================================================================== */
/* One-byte literal, or length + distance copy */
/* ================================================================== */

struct coded {
	int bits; /* bit placement of the main stream */
	u32 literal; /* flag of a literal */
	int dist_first; /* distance written before the length */
	const struct sc_range *len, *dist;
	u32 nlen, ndist;
	int woven; /* codes apart, but interleaved with the other streams */
};

/*
 * Three streams, possibly merged: flags, literal bytes, codes. bytes == NULL:
 * the literals are in the bit stream. Stops at the end marker, which is a
 * length or distance code absent from the tables.
 */
static void read_coded(struct sc_job *j, const struct coded *f,
		       struct sc_in *flags, struct sc_in *bytes,
		       struct sc_in *codes)
{
	for (;;) {
		u32 len, dist;

		if (f->woven)
			flags->pos = codes->pos;
		if (sc_bit(flags) == f->literal) {
			sc_put(j, bytes ? sc_u8(bytes) : sc_bits(flags, 8));
			if (f->woven)
				codes->pos = flags->pos;
			continue;
		}
		if (f->woven)
			codes->pos = flags->pos;
		if (f->dist_first &&
		    !sc_range(codes, bytes, f->dist, f->ndist, &dist))
			return;
		if (!sc_range(codes, bytes, f->len, f->nlen, &len))
			return;
		if (!f->dist_first)
			dist = sc_need(codes, f->dist, f->ndist);
		sc_copy(j, dist, len);
	}
}

/*
 * Two interleaved bit streams write to the same buffer: one resumes where the
 * other stands.
 */
static void take_over(struct sc_out *o, const struct sc_out *other)
{
	o->p = other->p;
	o->n = other->n;
	o->cap = other->cap;
}

static void write_coded(struct sc_job *j, const struct coded *f,
			struct sc_out *flags, struct sc_out *bytes,
			struct sc_out *codes)
{
	const struct sc_cmd literal = SC_BYTES(LITERAL, 1, 1, 9, 0);
	const struct sc_cmd copy = { .tag = COPY, .src = SC_COPY, .cost = 1 };
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, &literal, 1);
	sc_plan_ranges(&p, copy, f->dist, f->ndist, f->len, f->nlen);
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == LITERAL) {
			sc_wbit(flags, f->literal);
			if (bytes)
				sc_w8(bytes, p.s[c.at]);
			else
				sc_wbits(flags, p.s[c.at], 8);
			continue;
		}
		sc_wbit(flags, !f->literal);
		if (f->woven)
			take_over(codes, flags);
		if (f->dist_first)
			sc_wrange(codes, bytes, f->dist, f->ndist, c.dist);
		sc_wrange(codes, bytes, f->len, f->nlen, c.len);
		if (!f->dist_first)
			sc_wrange(codes, bytes, f->dist, f->ndist, c.dist);
		if (f->woven)
			take_over(flags, codes);
	}
}

/* ---------------------- Addams Family, Jurassic Park --------------- */

static const struct sc_range addams_len[] = {
	{ 0x002, 0x002, 1, 0x000, 0, 0, 0 },
	{ 0x003, 0x009, 4, 0x009, 0, 0, 0 },
	{ 0x00a, 0x108, 12, 0x801, 0, 0, 0 },
};

static const struct sc_range addams_dist[] = { { 1, 0x400, 10, 0, 0, 0, 0 } };
static const struct coded addams = { SC_MSB8,	  0, 0, addams_len,
				     addams_dist, 3, 1, 0 };

/*
 * Jurassic Park (param != NULL) has the same data, with the bytes swapped in
 * pairs. Replaces the source by a copy swapped from `from` on.
 */
void sc_swapped_source(struct sc_job *j, u32 from)
{
	u8 *p = sc_alloc(j, j->n + 1);

	for (u32 i = 0; i < j->n; i++)
		p[i] = j->src[i];
	if (from < j->n)
		sc_swap_pairs(p + from, j->n - from + (j->n - from) % 2);
	j->src = p;
}

void sc_swap_output(struct sc_out *o, u32 from)
{
	if ((o->n - from) % 2)
		sc_w8(o, 0);
	sc_swap_pairs(o->p + from, o->n - from);
}

void sc_addams_decode(struct sc_job *j)
{
	if (j->param)
		sc_swapped_source(j, 0);
	struct sc_in in = sc_open(j, 0, addams.bits);

	read_coded(j, &addams, &in, NULL, &in);
	if (j->param)
		in.pos += in.pos % 2;
	sc_done(&in);
}

void sc_addams_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, addams.bits);

	write_coded(j, &addams, &o, NULL, &o);
	sc_wbits(&o, 0x1800, 13);
	if (j->param)
		sc_swap_output(&o, 0);
	sc_offer(j, &o);
}

/* ------------------- Sky Mission, Riddick Bowe Boxing -------------- */

static const struct sc_range sky_len[] = {
	{ 0x02, 0x002, 1, 0x0000, 0, 0, 0 },
	{ 0x03, 0x005, 3, 0x0005, 0, 0, 0 },
	{ 0x06, 0x014, 7, 0x0041, 0, 0, 0 },
	{ 0x15, 0x113, 15, 0x4001, 0, 0, 0 },
};

static const struct sc_range sky_dist[] = {
	{ 0x001, 0x020, 7, 0x000, 0, 0, 0 },
	{ 0x021, 0x0a0, 9, 0x080, 0, 0, 0 },
	{ 0x0a1, 0x2a0, 11, 0x400, 0, 0, 0 },
	{ 0x2a1, 0x6a0, 12, 0xc00, 0, 0, 0 },
};

static const struct coded sky = { SC_MSB8, 0, 0, sky_len, sky_dist, 4, 4, 0 };

/*
 * Riddick Bowe Boxing (param != NULL) stores the literals apart, after the
 * bits.
 */
void sc_sky_mission_decode(struct sc_job *j)
{
	if (j->param) {
		struct sc_in in = sc_open(j, 0, sky.bits);
		struct sc_in bytes = sc_open(j, sc_u16(&in), 0);

		read_coded(j, &sky, &in, &bytes, &in);
		sc_done(&in);
		sc_done(&bytes);
	} else {
		struct sc_in in = sc_open(j, 0, sky.bits);

		read_coded(j, &sky, &in, NULL, &in);
		sc_done(&in);
	}
}

void sc_sky_mission_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, j->param ? 2 : 0, sky.bits),
		      bytes = sc_new(j, 0, 0);

	write_coded(j, &sky, &o, j->param ? &bytes : NULL, &o);
	sc_wbits(&o, 1u << 15 | 1u << 14, 16);
	if (j->param) {
		if (o.n >= 0x10000)
			sc_fail(j);
		sc_set16(o.p, o.n);
		sc_append(&o, &bytes);
	}
	sc_offer(j, &o);
}

/* ------------------------- Koei, Battle Cross ---------------------- */

static const struct sc_range koei_len[] = {
	{ 0x02, 0x02, 1, 1, 0, 0, 0 },
	{ 0x03, 0x04, 3, 1 << 1, 0, 0, 0 },
	{ 0x05, 0x08, 5, 1 << 2, 0, 0, 0 },
	{ 0x09, 0x10, 7, 1 << 3, 0, 0, 0 },
	{ 0x11, 0x20, 9, 1 << 4, 0, 0, 0 },
	{ 0x21, 0x40, 11, 1 << 5, 0, 0, 0 },
	{ 0x41, 0x80, 13, 1 << 6, 0, 0, 0 },
	{ 0x81, 0xff, 14, 0, 0, 0, 0 },
};

static const struct sc_range koei_dist[] = {
	{ 0x001, 0x004, 6, 0, 0, 0, 0 },
	{ 0x005, 0x008, 7, 2 << 2, 0, 0, 0 },
	{ 0x009, 0x020, 8, 3 << 3, 0, 0, 0 },
	{ 0x021, 0x080, 9, 3 << 5, 0, 0, 0 },
	{ 0x081, 0x100, 10, 3 << 7, 0, 0, 0 },
	{ 0x101, 0x200, 11, 4 << 8, 0, 0, 0 },
	{ 0x201, 0x400, 12, 5 << 9, 0, 0, 0 },
	{ 0x401, 0x800, 13, 6 << 10, 0, 0, 0 },
	{ 0x801, 0x1000, 14, 7 << 11, 0, 0, 0 },
};

static const struct coded koei = { SC_MSB16 | SC_AHEAD, 1, 0, koei_len,
				   koei_dist,		8, 9, 1 };
static const struct coded battle_cross = { SC_MSB16,  1, 0, koei_len,
					   koei_dist, 8, 9, 0 };

/*
 * Three interleaved streams: flags by bytes, literals, and codes by words
 * (always read one word ahead).
 */
void sc_koei_decode(struct sc_job *j)
{
	struct sc_in codes = sc_open(j, 0, koei.bits),
		     flags = sc_open(j, 0, SC_MSB8);

	read_coded(j, &koei, &flags, &flags, &codes);
	sc_done(&codes);
}

void sc_koei_encode(struct sc_job *j)
{
	struct sc_out codes = sc_new(j, 0, koei.bits),
		      flags = sc_new(j, 0, SC_MSB8);

	take_over(&flags, &codes);
	write_coded(j, &koei, &flags, &flags, &codes);
	sc_wbit(&flags, 0);
	take_over(&codes, &flags);
	sc_wbits(&codes, 0x7f, 14);
	sc_out_trim(&codes);
	sc_offer(j, &codes);
}

/* Battle Cross: the three streams are separate. */
void sc_battle_cross_decode(struct sc_job *j)
{
	struct sc_in flags = sc_open(j, 0, SC_MSB8), bytes, codes;

	bytes = sc_open(j, sc_u16(&flags), 0);
	codes = sc_open(j, sc_u16(&flags) + 2, SC_MSB16);
	read_coded(j, &battle_cross, &flags, &bytes, &codes);
	sc_done(&flags);
	sc_done(&bytes);
	sc_done(&codes);
}

void sc_battle_cross_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 4, SC_MSB8), bytes = sc_new(j, 0, 0),
		      codes = sc_new(j, 0, SC_MSB16);

	write_coded(j, &battle_cross, &o, &bytes, &codes);
	sc_wbit(&o, 0);
	sc_wbits(&codes, 0x7f, 14);
	sc_set16(o.p, o.n);
	sc_append(&o, &bytes);
	sc_set16(o.p + 2, o.n - 2);
	sc_append(&o, &codes);
	if (o.n >= 0x10000)
		sc_fail(j);
	sc_offer(j, &o);
}

/* -------------------------- Derby Stallion II ---------------------- */

static const struct sc_range derby_dist[] = {
	{ 0x001, 0x0ff, 9, 0x001, 0, 8, 0 },
	{ 0x100, 0x8ff, 12, 0x800, 0, 8, 0 },
};

static const struct sc_range derby_len[] = {
	{ 0x02, 0x02, 1, 1, 0, 0, 0 },	    { 0x03, 0x03, 2, 1, 0, 0, 0 },
	{ 0x04, 0x07, 5, 1 << 2, 0, 0, 0 }, { 0x08, 0x0f, 7, 1 << 3, 0, 0, 0 },
	{ 0x10, 0x2f, 9, 0, 0, 0, 0 },
};

static const struct coded derby = { SC_LSB8,	1, 1, derby_len,
				    derby_dist, 5, 2, 0 };

void sc_derby_stallion_decode(struct sc_job *j)
{
	struct sc_in bytes = sc_open(j, 0, 0);
	struct sc_in flags = sc_open(j, sc_u16(&bytes) + 2, derby.bits);

	read_coded(j, &derby, &flags, &bytes, &flags);
	sc_done(&bytes);
	sc_done(&flags);
}

void sc_derby_stallion_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 2, 0), flags = sc_new(j, 0, derby.bits);

	write_coded(j, &derby, &flags, &o, &flags);
	sc_wbits(&flags, 0, 2);
	sc_w8(&o, 0);
	sc_set_size16(j, o.p, o.n - 2);
	sc_append(&o, &flags);
	sc_offer(j, &o);
}

/* ------------------------------- Legend ---------------------------- */

static const struct sc_range legend_len[] = {
	{ 0x02, 0x002, 1, 1, 0, 0, 0 },
	{ 0x03, 0x00a, 5, 1 << 3, 0, 0, 0 },
	{ 0x0b, 0x012, 6, 1 << 3, 0, 0, 0 },
	{ 0x13, 0x100, 11, 0, 0, 8, 0 },
};

static const struct sc_range legend_dist[] = { { 1, 0x1000, 12, 0, 0, 0, 0 } };

/*
 * Distance - 1: eight high bits as a byte, the other four among the flags.
 */
void sc_legend_decode(struct sc_job *j)
{
	struct sc_in bytes = sc_open(j, 0, 0), flags;

	sc_expect(j, sc_u32b(&bytes));
	flags = sc_open(j, sc_u32b(&bytes) + 8, SC_MSB8);
	while (sc_more(j)) {
		u32 len, dist;

		if (!sc_bit(&flags)) {
			sc_put(j, sc_u8(&bytes));
			continue;
		}
		if (!sc_range(&flags, &bytes, legend_len, 4, &len))
			sc_fail(j);
		dist = sc_u8(&bytes) << 4;
		sc_copy(j, (dist | sc_bits(&flags, 4)) + 1, len);
	}
	sc_done(&bytes);
	sc_done(&flags);
}

void sc_legend_encode(struct sc_job *j)
{
	const struct sc_cmd literal = SC_BYTES(LITERAL, 1, 1, 9, 0);
	const struct sc_cmd copy = { .tag = COPY, .src = SC_COPY, .cost = 1 };
	struct sc_out o = sc_new(j, 8, 0), flags = sc_new(j, 0, SC_MSB8);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, &literal, 1);
	sc_plan_ranges(&p, copy, legend_dist, 1, legend_len, 4);
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		sc_wbit(&flags, c.tag == COPY);
		if (c.tag == LITERAL) {
			sc_w8(&o, p.s[c.at]);
		} else {
			sc_wrange(&flags, &o, legend_len, 4, c.len);
			sc_w8(&o, (c.dist - 1) >> 4);
			sc_wbits(&flags, c.dist - 1, 4);
		}
	}
	sc_set32b(o.p, j->n);
	sc_set32b(o.p + 4, o.n - 8);
	sc_append(&o, &flags);
	sc_offer(j, &o);
}

/* ------------------------------ Asuka Kenzan 2 --------------------- */

/*
 * Inverted prefixes, then low bits first. A two-byte copy has its own distance
 * table.
 */
static const struct sc_range asuka_len[] = {
	{ 0x003, 0x003, 2, 0x0000, 0, 0, 0 },
	{ 0x002, 0x002, 3, 0x0002, 0, 0, 0 },
	{ 0x004, 0x005, 3, 0x0003, 0, 0, 0 },
	{ 0x006, 0x008, 4, 0x000a, 0, 0, 0 },
	{ 0x009, 0x009, 5, 0x001a, 0, 0, 0 },
	{ 0x00a, 0x00b, 6, 0x0036, 0, 0, 1 },
	{ 0x00c, 0x00f, 7, 0x0070, 0, 0, 2 },
	{ 0x010, 0x017, 8, 0x00e8, 0, 0, 3 },
	{ 0x018, 0x027, 10, 0x03c0, 0, 0, 4 },
	{ 0x028, 0x047, 11, 0x07a0, 0, 0, 5 },
	{ 0x048, 0x087, 12, 0x0f80, 0, 0, 6 },
	{ 0x088, 0x107, 14, 0x3f00, 0, 0, 7 },
	{ 0x108, 0x206, 15, 0x7f00, 0, 0, 8 },
};

static const struct sc_range asuka_dist[] = {
	{ 0x001, 0x0040, 8, 0x0000, 0, 0, 6 },
	{ 0x041, 0x00c0, 10, 0x0100, 0, 0, 6 },
	{ 0x0c1, 0x01c0, 11, 0x0300, 0, 0, 6 },
	{ 0x1c1, 0x0580, 12, 0x0800, 0, 0, 6 },
	{ 0x581, 0x0c00, 13, 0x1780, 0, 0, 6 },
	{ 0xc01, 0x1000, 14, 0x3c00, 0, 0, 6 },
};

static const struct sc_range asuka_dist2[] = {
	{ 0x01, 0x04, 4, 0x000, 0, 0, 2 }, { 0x05, 0x0c, 6, 0x010, 0, 0, 2 },
	{ 0x0d, 0x1c, 7, 0x030, 0, 0, 2 }, { 0x1d, 0x58, 8, 0x080, 0, 0, 2 },
	{ 0x59, 0xc0, 9, 0x178, 0, 0, 2 }, { 0xc1, 0x100, 10, 0x3c0, 0, 0, 2 },
};

void sc_asuka_2_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_LSB8 | SC_FLIP);
	u32 len;

	if (sc_bits_low(&in, 16) != 0x0600)
		sc_fail(j);
	for (;;) {
		if (!sc_bit(&in)) {
			sc_put(j, sc_bits_low(&in, 8));
			continue;
		}
		if (!sc_range(&in, &in, asuka_len, SC_COUNT(asuka_len), &len))
			break;
		sc_copy(j,
			len == 2 ? sc_need(&in, asuka_dist2, 6) :
				   sc_need(&in, asuka_dist, 6),
			len);
	}
	sc_done(&in);
}

void sc_asuka_2_encode(struct sc_job *j)
{
	const struct sc_cmd literal = SC_BYTES(LITERAL, 1, 1, 9, 0);
	const struct sc_cmd copy = { .tag = COPY, .src = SC_COPY, .cost = 1 };
	struct sc_out o = sc_new(j, 0, SC_LSB8 | SC_FLIP);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, &literal, 1);
	sc_plan_ranges(&p, copy, asuka_dist2, 6, asuka_len + 1, 1);
	sc_plan_ranges(&p, copy, asuka_dist, 6, asuka_len, 1);
	sc_plan_ranges(&p, copy, asuka_dist, 6, asuka_len + 2,
		       SC_COUNT(asuka_len) - 2);
	sc_plan_solve(&p);
	sc_wbits_low(&o, 0x0600, 16);
	while (sc_plan_next(&p, &c)) {
		sc_wbit(&o, c.tag == COPY);
		if (c.tag == LITERAL) {
			sc_wbits_low(&o, p.s[c.at], 8);
		} else {
			sc_wrange(&o, &o, asuka_len, SC_COUNT(asuka_len),
				  c.len);
			sc_wrange(&o, &o, c.len == 2 ? asuka_dist2 : asuka_dist,
				  6, c.dist);
		}
	}
	sc_wbit(&o, 1);
	sc_wbits(&o, 0, 7);
	sc_wbits(&o, 0xff, 8);
	sc_offer(j, &o);
}

/* --------------------------- Der Langrisser ------------------------ */

/* Lengths followed by a distance on 4 bits, then (+ 0x100) on 8 bits. */
#define LONG_DIST 0x100u
static const struct sc_range langrisser_len[] = {
	{ 1, 1, 1, 0x0, 0, 0, 0 },
	{ 2, 2, 2, 0x2, 0, 0, 0 },
	{ 3, 3, 3, 0x6, 0, 0, 0 },
	{ LONG_DIST + 2, LONG_DIST + 2, 4, 0x00e, 0, 0, 0 },
	{ LONG_DIST + 3, LONG_DIST + 3, 5, 0x01e, 0, 0, 0 },
	{ LONG_DIST + 4, LONG_DIST + 4, 6, 0x03e, 0, 0, 0 },
	{ LONG_DIST + 5, LONG_DIST + 20, 11, 0x7e0, 0, 0, 0 },
	{ 0, 0, 7, 0x7f, 0, 0, 0 }, /* end */
};

static const u8 langrisser_common[4] = { 0x10, 0x30, 0x80, 0xff };

enum { LITERAL_5, LITERAL_7, LITERAL_10, COPY_4, COPY_8 };

static const struct sc_cmd langrisser_cmds[] = {
	SC_HOOKED(LITERAL_5, 1, 1, 5),	    SC_HOOKED(LITERAL_7, 1, 1, 7),
	SC_HOOKED(LITERAL_10, 1, 1, 10),    SC_COPIES(COPY_4, 1, 1, 6, 0x10),
	SC_COPIES(COPY_4, 2, 2, 7, 0x10),   SC_COPIES(COPY_4, 3, 3, 8, 0x10),
	SC_COPIES(COPY_8, 2, 2, 13, 0x100), SC_COPIES(COPY_8, 3, 3, 14, 0x100),
	SC_COPIES(COPY_8, 4, 4, 15, 0x100), SC_COPIES(COPY_8, 5, 20, 20, 0x100),
};

static u32 langrisser_literal(u8 b, u32 *index)
{
	if (b < 0x10)
		return LITERAL_7;
	for (*index = 0; *index < 4; ++*index)
		if (b == langrisser_common[*index])
			return LITERAL_5;
	return LITERAL_10;
}

static void langrisser_hook(struct sc_plan *p, u32 i, void *user)
{
	u32 index;
	(void)user;
	sc_plan_try(p, i, &langrisser_cmds[langrisser_literal(p->s[i], &index)],
		    1, 1, 0);
}

void sc_der_langrisser_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);

	for (;;) {
		u32 len, bits;

		if (sc_bit(&in)) {
			if (sc_bit(&in))
				sc_put(j, sc_bits(&in, 8));
			else if (sc_bit(&in))
				sc_put(j, langrisser_common[sc_bits(&in, 2)]);
			else
				sc_put(j, sc_bits(&in, 4));
			continue;
		}
		len = sc_need(&in, langrisser_len, SC_COUNT(langrisser_len));
		if (len == 0)
			break;
		bits = len > LONG_DIST ? 8 : 4;
		u32 dist = sc_bits(&in, bits);

		sc_copy(j, dist ? dist : 1u << bits, len & (LONG_DIST - 1));
	}
	sc_done(&in);
}

void sc_der_langrisser_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, SC_MSB8);
	struct sc_plan p;
	struct sc_step c;
	u32 index = 0;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = langrisser_hook;
	sc_plan_add(&p, langrisser_cmds, SC_COUNT(langrisser_cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		u32 b = p.s[c.at];

		switch (c.tag) {
		case LITERAL_5:
			langrisser_literal((u8)b, &index);
			sc_wbits(&o, 0x14 | index, 5);
			break;
		case LITERAL_7:
			sc_wbits(&o, 0x40 | b, 7);
			break;
		case LITERAL_10:
			sc_wbits(&o, 0x300 | b, 10);
			break;
		default:
			sc_wbit(&o, 0);
			sc_wrange(&o, &o, langrisser_len,
				  SC_COUNT(langrisser_len),
				  c.len + (c.tag == COPY_8 ? LONG_DIST : 0));
			sc_wbits(&o, c.dist, c.tag == COPY_8 ? 8 : 4);
			break;
		}
	}
	sc_wbits(&o, 0x7f, 8);
	sc_offer(j, &o);
}

/* ------------------------ Power Piggs, Wizardry V ------------------ */

/* Copies given by their address + 1; address 0 ends the block. */
void sc_power_piggs_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);
	u32 at;

	for (;;) {
		if (sc_bit(&in)) {
			sc_put(j, sc_bits(&in, 8));
			continue;
		}
		at = sc_bits(&in, 15);
		if (at == 0)
			break;
		sc_copy(j, j->size + 1 - at, sc_bits(&in, 4) + 3);
	}
	sc_done(&in);
}

void sc_power_piggs_encode(struct sc_job *j)
{
	static const struct sc_cmd cmds[] = {
		SC_BYTES(LITERAL, 1, 1, 9, 0),
		SC_COPIES(COPY, 3, 18, 20, 0x8000),
	};
	struct sc_out o = sc_new(j, 0, SC_MSB8);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_simple(&p, j, 0, cmds, SC_COUNT(cmds));
	while (sc_plan_next(&p, &c)) {
		sc_wbit(&o, c.tag == LITERAL);
		if (c.tag == LITERAL) {
			sc_wbits(&o, p.s[c.at], 8);
		} else {
			sc_wbits(&o, c.src + 1, 15);
			sc_wbits(&o, c.len - 3, 4);
		}
	}
	sc_wbits(&o, 0, 16);
	sc_offer(j, &o);
}

/*
 * 0 + nonzero byte | 10000 = zero byte | 1 + length (4 bits) + distance (9
 * bits).
 */
static const u16 wizardry_len[16] = { 0, 2,  3,	 4,  5,	 6,  7,	  8,
				      9, 10, 11, 16, 32, 64, 128, 256 };

void sc_wizardry5_1_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);
	u32 v;

	for (;;) {
		if (sc_bit(&in)) {
			v = sc_bits(&in, 4);
			if (v)
				sc_copy(j, sc_bits(&in, 9) + 1,
					wizardry_len[v]);
			else
				sc_put(j, 0);
		} else {
			v = sc_bits(&in, 8);
			if (v == 0)
				break;
			sc_put(j, v);
		}
	}
	sc_done(&in);
}

static const struct sc_cmd wizardry5_1_cmds[] = {
	SC_RUNS_OF(SC_NOT_ZERO, LITERAL, 1, 1, 9),
	SC_RUNS_OF(SC_ZERO, ZERO, 1, 1, 5),
};

static void wizardry5_1_write(struct sc_out *o, const struct sc_plan *p,
			      const struct sc_step *c)
{
	u32 k = 1;

	if (c->tag == LITERAL) {
		sc_wbits(o, p->s[c->at], 9);
	} else if (c->tag == ZERO) {
		sc_wbits(o, 0x10, 5);
	} else {
		while (wizardry_len[k] != c->len)
			k++;
		sc_wbits(o, 0x10 | k, 5);
		sc_wbits(o, c->dist - 1, 9);
	}
}

void sc_wizardry5_1_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, SC_MSB8);
	struct sc_plan p;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, wizardry5_1_cmds, SC_COUNT(wizardry5_1_cmds));
	for (u32 k = 1; k < 16; k++) {
		struct sc_cmd copy = {
			.tag = COPY, .src = SC_COPY, .cost = 14, .dist = 0x200
		};
		copy.min = wizardry_len[k];
		copy.max = wizardry_len[k];
		sc_plan_add(&p, &copy, 1);
	}
	sc_plan_solve(&p);
	sc_plan_write(&p, &o, wizardry5_1_write);
	sc_wbits(&o, 0, 9);
	sc_offer(j, &o);
}

/* ================================================================== */
/* Sequences of literals and copies */
/* ================================================================== */

/* -------------------------------- Oscar ---------------------------- */

#define OSCAR_DIST 15u
#define OSCAR_LEN 8u

/*
 * Distance: "k + 1" on 4 bits, then k bits; 0 announces literals. Lengths: k on
 * 3 bits, then k - 1 bits.
 */
static void oscar_tables(struct sc_range *dist, struct sc_range *len,
			 struct sc_range *literal)
{
	dist[0] = (struct sc_range){ 0, 0, 4, 0, 0, 0, 0 };
	for (u32 k = 0; k < OSCAR_DIST; k++)
		dist[k + 1] = (struct sc_range){
			1u << k, (2u << k) - 1, 4 + k, (k + 1) << k, 0, 0, 0
		};
	literal[0] = (struct sc_range){ 1, 1, 3, 0, 0, 0, 0 };
	for (u32 k = 1; k < OSCAR_LEN; k++)
		literal[k] = (struct sc_range){ (1u << (k - 1)) + 1,
						1u << k,
						2 + k,
						k << (k - 1),
						0,
						0,
						0 };
	for (u32 k = 0; k < OSCAR_LEN; k++) {
		len[k] = literal[k];
		len[k].min += 2;
		len[k].max += 2;
	}
}

void sc_oscar_decode(struct sc_job *j)
{
	struct sc_range dist[OSCAR_DIST + 1], len[OSCAR_LEN],
		literal[OSCAR_LEN];
	struct sc_in in = sc_open(j, 0, SC_MSB8), bytes;

	oscar_tables(dist, len, literal);
	bytes = sc_open(j, sc_u16b(&in) + 4, 0);
	for (u32 count = sc_u16b(&in); count > 0; count--) {
		u32 d = sc_need(&in, dist, OSCAR_DIST + 1);

		if (d == 0)
			sc_raw(&bytes, sc_need(&in, literal, OSCAR_LEN));
		else
			sc_copy(j, d, sc_need(&in, len, OSCAR_LEN));
	}
	sc_done(&in);
	sc_done(&bytes);
}

void sc_oscar_encode(struct sc_job *j)
{
	struct sc_range dist[OSCAR_DIST + 1], len[OSCAR_LEN],
		literal[OSCAR_LEN];
	const struct sc_cmd copy = { .tag = COPY, .src = SC_COPY };
	struct sc_out o = sc_new(j, 4, SC_MSB8), bytes = sc_new(j, 0, 0);
	struct sc_plan p;
	struct sc_step c;
	u32 count = 0;

	oscar_tables(dist, len, literal);
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_literals(&p, LITERAL, 4, literal, OSCAR_LEN);
	sc_plan_ranges(&p, copy, dist + 1, OSCAR_DIST, len, OSCAR_LEN);
	sc_plan_solve(&p);
	for (; sc_plan_next(&p, &c); count++) {
		sc_wrange(&o, &o, dist, OSCAR_DIST + 1,
			  c.tag == LITERAL ? 0 : c.dist);
		sc_wrange(&o, &o, c.tag == LITERAL ? literal : len, OSCAR_LEN,
			  c.len);
		if (c.tag == LITERAL)
			sc_wn(&bytes, p.s + c.at, c.len);
	}
	if (o.n - 4 >= 0x10000 || count >= 0x10000)
		sc_fail(j);
	sc_set16b(o.p, o.n - 4);
	sc_set16b(o.p + 2, count);
	sc_append(&o, &bytes);
	sc_offer(j, &o);
}

/* ---------------------------- Soul & Sword ------------------------- */

/* Without the leading bit: 0 for literals, 1 for a copy. */
static const struct sc_range soul_literal[] = {
	{ 0x01, 0x003, 2, 0x00000, 0, 0, 0 },
	{ 0x04, 0x004, 3, 0x00006, 0, 0, 0 },
	{ 0x05, 0x005, 5, 0x0001d, 0, 0, 0 },
	{ 0x06, 0x007, 7, 0x0007a, 0, 0, 0 },
	{ 0x08, 0x00b, 9, 0x001f4, 0, 0, 0 },
	{ 0x0c, 0x013, 11, 0x007e8, 0, 0, 0 },
	{ 0x14, 0x023, 13, 0x01fd0, 0, 0, 0 },
	{ 0x24, 0x043, 15, 0x07fa0, 0, 0, 0 },
	{ 0x44, 0x083, 17, 0x1ff40, 0, 0, 0 },
	{ 0x84, 0x100, 19, 0x7fe80, 0, 0, 0 },
};

static const struct sc_range soul_len[] = {
	{ 0x02, 0x08, 3, 0x00000, 0, 0, 0 },
	{ 0x09, 0x09, 4, 0x0000e, 0, 0, 0 },
	{ 0x0a, 0x0a, 6, 0x0003d, 0, 0, 0 },
	{ 0x0b, 0x0c, 8, 0x000fa, 0, 0, 0 },
	{ 0x0d, 0x10, 10, 0x003f4, 0, 0, 0 },
	{ 0x11, 0x18, 12, 0x00fe8, 0, 0, 0 },
	{ 0x19, 0x28, 14, 0x03fd0, 0, 0, 0 },
	{ 0x29, 0x48, 16, 0x0ffa0, 0, 0, 0 },
	{ 0x49, 0x88, 18, 0x3ff40, 0, 0, 0 },
	{ 0x89, 0xff, 20, 0xffe80, 0, 0, 0 },
};

static u32 soul_dist_bits(u32 pos)
{
	return sc_min(12, sc_width(pos));
}

void sc_soul_and_sword_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8), bytes;

	sc_expect16(j, sc_u16(&in));
	bytes = sc_open(j, sc_u16(&in) + 4, 0);
	sc_raw(&bytes, 2);
	while (sc_more(j)) {
		if (sc_bit(&in)) {
			u32 dist = sc_bits(&in, soul_dist_bits(j->size));

			sc_copy(j, dist,
				sc_need(&in, soul_len, SC_COUNT(soul_len)));
		} else {
			sc_raw(&bytes, sc_need(&in, soul_literal,
					       SC_COUNT(soul_literal)));
		}
	}
	sc_done(&in);
	sc_done(&bytes);
}

void sc_soul_and_sword_encode(struct sc_job *j)
{
	static const struct sc_range dist = { 1, 0xfff, 0, 0, 0, 0, 0 };
	const struct sc_cmd copy = { .tag = COPY, .src = SC_COPY, .cost = 1 };
	struct sc_out o = sc_new(j, 4, SC_MSB8), bytes = sc_new(j, 0, 0);
	struct sc_plan p;
	struct sc_step c;

	if (j->n < 2)
		sc_fail(j);
	/* the first two bytes are always raw */
	sc_wn(&bytes, j->src, 2);
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.start = 2;
	p.copy_cost = soul_dist_bits;
	sc_plan_literals(&p, LITERAL, 1, soul_literal, SC_COUNT(soul_literal));
	sc_plan_ranges(&p, copy, &dist, 1, soul_len, SC_COUNT(soul_len));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		sc_wbit(&o, c.tag == COPY);
		if (c.tag == LITERAL) {
			sc_wrange(&o, &o, soul_literal, SC_COUNT(soul_literal),
				  c.len);
			sc_wn(&bytes, p.s + c.at, c.len);
		} else {
			sc_wbits(&o, c.dist, soul_dist_bits(c.at));
			sc_wrange(&o, &o, soul_len, SC_COUNT(soul_len), c.len);
		}
	}
	sc_set16(o.p, j->n);
	sc_set16(o.p + 2, o.n - 4);
	sc_append(&o, &bytes);
	sc_offer(j, &o);
}

/* ------------------------------- Danzarb --------------------------- */

/*
 * Copies given by their address, on just enough bits for the current position.
 */
static u32 danzarb_address_bits(u32 pos)
{
	return pos ? sc_width(pos - 1) : 0;
}

void sc_danzarb_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);
	u32 n, at;

	sc_expect16(j, sc_u16(&in));
	while (sc_more(j)) {
		if (sc_bit(&in)) {
			at = sc_bits(&in, danzarb_address_bits(j->size));
			n = sc_bits(&in, 5);
			if (at >= j->size)
				sc_fail(j);
			sc_copy(j, j->size - at, n ? n : 32);
		} else {
			n = sc_bits(&in, 3);
			for (n = n ? n : 8; n > 0; n--)
				sc_put(j, sc_bits(&in, 8));
		}
	}
	sc_done(&in);
}

void sc_danzarb_encode(struct sc_job *j)
{
	static const struct sc_cmd cmds[] = {
		SC_BYTES(LITERAL, 1, 8, 4, 8),
		SC_COPIES(COPY, 1, 32, 6, 0x10000),
	};
	struct sc_out o = sc_new(j, 2, SC_MSB8);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.copy_cost = danzarb_address_bits;
	sc_plan_add(&p, cmds, SC_COUNT(cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		sc_wbit(&o, c.tag == COPY);
		if (c.tag == LITERAL) {
			sc_wbits(&o, c.len, 3);
			for (u32 k = 0; k < c.len; k++)
				sc_wbits(&o, p.s[c.at + k], 8);
		} else {
			sc_wbits(&o, c.src, danzarb_address_bits(c.at));
			sc_wbits(&o, c.len, 5);
		}
	}
	sc_set16(o.p, j->n);
	sc_offer(j, &o);
}

/* ------------------ Smash T.V., BattleTech, Stargate, Shadowrun ---- */

/*
 * Number written bit by bit after its first 1: each bit is preceded by !stop,
 * and `stop` ends it.
 */
static u32 read_gamma(struct sc_in *in, u32 stop)
{
	u32 v = 1;

	while (sc_bit(in) != stop) {
		v = v << 1 | sc_bit(in);
		if (v > 0xffff)
			sc_fail(in->j);
	}
	return v;
}

static void write_gamma(struct sc_out *o, u32 stop, u32 v)
{
	for (u32 k = sc_log2(v); k-- > 0;) {
		sc_wbit(o, !stop);
		sc_wbit(o, v >> k);
	}
	sc_wbit(o, stop);
}

/* Cost table of these numbers, starting from `first`. */
static void gamma_table(struct sc_range *t, u32 first)
{
	for (u32 k = 0; k < 16; k++)
		t[k] = (struct sc_range){ (1u << k) + first - 1,
					  (2u << k) + first - 2,
					  2 * k + 1,
					  0,
					  0,
					  0,
					  0 };
}

static const struct sc_range any_address = { 1, 0xffff, 0, 0, 0, 0, 0 };

static void read_address_copy(struct sc_job *j, struct sc_in *in, u32 stop)
{
	u32 at = sc_bits(in, sc_width(j->size));

	if (at >= j->size)
		sc_fail(j);
	sc_copy(j, j->size - at, read_gamma(in, stop) + 2);
}

/*
 * BattleTech (param != NULL) has one more word in the header: compressed
 * size - 4.
 */
void sc_smash_tv_decode(struct sc_job *j)
{
	u32 start;
	struct sc_in bytes = sc_open(j, 0, 0), flags;

	sc_expect16(j, sc_u16(&bytes));
	if (j->param)
		sc_u16(&bytes);
	start = bytes.pos;
	flags = sc_open(j, start + sc_u16(&bytes), SC_MSB8);
	while (sc_more(j)) {
		if (sc_bit(&flags))
			read_address_copy(j, &flags, 1);
		else
			sc_raw(&bytes, read_gamma(&flags, 1));
	}
	sc_done(&bytes);
	sc_done(&flags);
}

void sc_smash_tv_encode(struct sc_job *j)
{
	const struct sc_cmd copy = { .tag = COPY, .src = SC_COPY, .cost = 1 };
	u32 header = j->param ? 6 : 4;
	struct sc_out o = sc_new(j, header, 0), flags = sc_new(j, 0, SC_MSB8);
	struct sc_range len[16], literal[16];
	struct sc_plan p;
	struct sc_step c;

	gamma_table(len, 3);
	gamma_table(literal, 1);
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.copy_cost = sc_width;
	sc_plan_literals(&p, LITERAL, 1, literal, 16);
	sc_plan_ranges(&p, copy, &any_address, 1, len, 16);
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		sc_wbit(&flags, c.tag == COPY);
		if (c.tag == LITERAL) {
			write_gamma(&flags, 1, c.len);
			sc_wn(&o, p.s + c.at, c.len);
		} else {
			sc_wbits(&flags, c.src, sc_width(c.at));
			write_gamma(&flags, 1, c.len - 2);
		}
	}
	if (o.n >= 0x10000)
		sc_fail(j);
	sc_set16(o.p, j->n);
	sc_set16(o.p + header - 2, o.n - (header - 2));
	sc_append(&o, &flags);
	if (j->param)
		sc_set16(o.p + 2, o.n - 4);
	sc_offer(j, &o);
}

/*
 * After literals always comes a copy: only the start of a group has a flag.
 * Shadowrun (param != NULL) and Stargate differ only by the value of the bits.
 */
void sc_stargate_decode(struct sc_job *j)
{
	u32 stop = j->param ? 1 : 0, literal = !stop, start;
	struct sc_in bytes = sc_open(j, 0, 0), flags;

	sc_expect16(j, sc_u16(&bytes));
	start = bytes.pos;
	flags = sc_open(j, start + sc_u16(&bytes), SC_MSB8);
	while (sc_more(j)) {
		if (j->size == 0 || sc_bit(&flags) == literal)
			sc_raw(&bytes, read_gamma(&flags, stop));
		if (sc_more(j))
			read_address_copy(j, &flags, stop);
	}
	sc_done(&bytes);
	sc_done(&flags);
}

/*
 * Sequences of literals: 8 bits per byte, and the length coded according to one
 * of the 16 ranges of t. `base` gives the rest of the command.
 */
static void add_literals(struct sc_plan *p, struct sc_cmd base,
			 const struct sc_range *t)
{
	const u32 cost = base.cost;

	base.src = SC_LITERAL;
	base.per = 8;
	for (u32 k = 0; k < 16; k++) {
		base.min = t[k].min;
		base.max = t[k].max;
		base.cost = cost + t[k].bits;
		sc_plan_add(p, &base, 1);
	}
}

static void stargate_solve(struct sc_job *j, struct sc_plan *p)
{
	enum { ANYTHING, COPY_ONLY };
	const struct sc_cmd none = { .tag = NOTHING,
				     .src = SC_NOTHING,
				     .from = ANYTHING,
				     .to = COPY_ONLY,
				     .cost = 1 };
	const struct sc_cmd raw = {
		.tag = LITERAL, .from = ANYTHING, .to = COPY_ONLY, .cost = 1
	};
	const struct sc_cmd copy = {
		.tag = COPY, .src = SC_COPY, .from = COPY_ONLY, .to = ANYTHING
	};
	struct sc_range len[16], literal[16];

	gamma_table(len, 3);
	gamma_table(literal, 1);
	sc_plan_init(p, j, j->src, j->n, 0, 0);
	p->states = 2;
	p->copy_cost = sc_width;
	sc_plan_add(p, &none, 1);
	add_literals(p, raw, literal);
	sc_plan_ranges(p, copy, &any_address, 1, len, 16);
	sc_plan_solve(p);
}

void sc_stargate_encode(struct sc_job *j)
{
	u32 stop = j->param ? 1 : 0;
	struct sc_out o = sc_new(j, 4, 0), flags = sc_new(j, 0, SC_MSB8);
	struct sc_plan p;
	struct sc_step c;

	stargate_solve(j, &p);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == NOTHING) {
			sc_wbit(&flags, stop);
		} else if (c.tag == LITERAL) {
			if (c.at > 0)
				sc_wbit(&flags, !stop);
			write_gamma(&flags, stop, c.len);
			sc_wn(&o, p.s + c.at, c.len);
		} else {
			sc_wbits(&flags, c.src, sc_width(c.at));
			write_gamma(&flags, stop, c.len - 2);
		}
	}
	if (o.n >= 0x10000)
		sc_fail(j);
	sc_set16(o.p, j->n);
	sc_set16(o.p + 2, o.n - 2);
	sc_append(&o, &flags);
	sc_offer(j, &o);
}

/* -------------------------- Asameshimae Nyanko --------------------- */

/*
 * Literals and groups of copies alternate: number of bytes, then number of
 * copies. All the numbers are written "k ones, a zero, k bits".
 */
static void nyanko_table(struct sc_range *t)
{
	for (u32 k = 0; k < 16; k++)
		t[k] = (struct sc_range){ 1u << k,   (2u << k) - 1,
					  2 * k + 1, ((1u << k) - 1) << (k + 1),
					  0,	     0,
					  0 };
}

void sc_nyanko_decode(struct sc_job *j)
{
	struct sc_in bytes = sc_open(j, 0, 0), flags;
	struct sc_range number[16];
	u32 tiles;

	nyanko_table(number);
	sc_expect16(j, sc_u16(&bytes));
	flags = sc_open(j, sc_u16(&bytes) + 5, SC_MSB8);
	tiles = sc_u8(&bytes);
	while (sc_more(j)) {
		sc_raw(&bytes, sc_need(&flags, number, 16));
		if (!sc_more(j))
			break;
		for (u32 count = sc_need(&flags, number, 16);
		     count > 0 && sc_more(j); count--) {
			u32 dist = sc_need(&flags, number, 16);

			sc_copy(j, dist, sc_need(&flags, number, 16));
		}
	}
	if (tiles)
		sc_tiles_unpack(j->out, j->size, SC_TILE_ROWS);
	sc_done(&bytes);
	sc_done(&flags);
}

/*
 * The number of copies of a group precedes the group, but the computation
 * starts from the end: one state per possible size of this number (its power of
 * two) tells what it already costs. The last one gathers all the following
 * ones. AFTER + v: arrival of a copy; IN + v: before a copy.
 */
#define NYANKO_LEVELS 6u
enum {
	NYANKO_LITERAL,
	NYANKO_START,
	NYANKO_IN,
	NYANKO_AFTER = NYANKO_IN + NYANKO_LEVELS,
	NYANKO_STATES = NYANKO_AFTER + NYANKO_LEVELS
};

/*
 * user: number of copies up to the end of the group, arrival included, by level
 * and position.
 */
static void nyanko_settle(struct sc_plan *p, u32 i, void *user)
{
	struct sc_cmd go = { .tag = NOTHING,
			     .from = NYANKO_AFTER,
			     .to = NYANKO_LITERAL };
	u16 *count = user;
	u32 row = p->n + 1, len;

	sc_plan_relax(p, i, &go, 0, 1, 0); /* group of one copy */
	count[i] = 1;
	if (i == p->n)
		return;
	for (u32 v = 0; v < NYANKO_LEVELS; v++) {
		u32 cost = sc_plan_cost_at(p, NYANKO_IN + v, i, &len), n, w,
		    before;

		if (len == 0)
			continue;
		go.to = (u8)(NYANKO_IN + v);
		go.from = NYANKO_START;
		sc_plan_relax(p, i, &go, 0, 0, 0);
		n = count[v * row + i + len] + 1u;
		w = sc_min(sc_log2(n), NYANKO_LEVELS - 1);
		go.from = (u8)(NYANKO_AFTER + w);
		before = sc_plan_cost_at(p, go.from, i, NULL);
		sc_plan_relax(p, i, &go, 0, (n & (n - 1)) == 0 ? 2 : 0, 0);
		if (cost < before &&
		    sc_plan_cost_at(p, go.from, i, NULL) < before)
			count[w * row + i] = (u16)n;
	}
}

static void nyanko_solve(struct sc_job *j, struct sc_plan *p,
			 const struct sc_range *number)
{
	const struct sc_cmd raw = { .tag = LITERAL, .to = NYANKO_START };

	sc_plan_init(p, j, j->src, j->n, 0, 0);
	p->states = NYANKO_STATES;
	p->ends = NYANKO_START + 1;
	p->settle = nyanko_settle;
	p->user = sc_alloc(j, NYANKO_LEVELS * (j->n + 1) * sizeof(u16));
	add_literals(p, raw, number);
	for (u32 v = 0; v < NYANKO_LEVELS; v++) {
		struct sc_cmd copy = { .tag = COPY, .src = SC_COPY };

		copy.from = (u8)(NYANKO_IN + v);
		copy.to = (u8)(NYANKO_AFTER + v);
		sc_plan_ranges(p, copy, number, 16, number, 16);
	}
	sc_plan_solve(p);
}

/* Sequence of copies: their number, then distance and length of each. */
static void nyanko_copies(struct sc_out *flags, const struct sc_range *number,
			  const struct sc_step *group, u32 count)
{
	if (count == 0)
		return;
	sc_wrange(flags, flags, number, 16, count);
	for (u32 k = 0; k < count; k++) {
		sc_wrange(flags, flags, number, 16, group[k].dist);
		sc_wrange(flags, flags, number, 16, group[k].len);
	}
}

void sc_nyanko_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 5, 0), flags = sc_new(j, 0, SC_MSB8);
	struct sc_step c, *group = sc_alloc(j, (j->n + 1) * sizeof(*group));
	struct sc_range number[16];
	struct sc_plan p;
	u32 count = 0;

	if (j->param) {
		u8 *tiles = sc_alloc(j, j->n);

		sc_tiles_pack(j->src, tiles, j->n, SC_TILE_ROWS);
		j->src = tiles;
		o.p[4] = 1;
	}
	nyanko_table(number);
	nyanko_solve(j, &p, number);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == COPY) {
			group[count++] = c;
		} else if (c.tag == LITERAL) {
			nyanko_copies(&flags, number, group, count);
			count = 0;
			sc_wrange(&flags, &flags, number, 16, c.len);
			sc_wn(&o, p.s + c.at, c.len);
		}
	}
	nyanko_copies(&flags, number, group, count);
	sc_set16(o.p, j->n);
	sc_set_size16(j, o.p + 2, o.n - 5);
	sc_append(&o, &flags);
	sc_offer(j, &o);
}

/* -------------------------- Mahoujin Guru Guru --------------------- */

/*
 * 0 = next byte | 10 = zero byte | 110 = run of zeros | 111 = byte repeated at
 * a distance of two. The length - 1 of a run is written "k ones, a zero, k
 * bits".
 */
void sc_guru_guru_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8), bytes;

	if (sc_u32b(&in) != 0x4e4d5030) /* "NMP0" */
		sc_fail(j);
	sc_u16(&in);
	bytes = sc_open(j, sc_u16(&in) + 10, 0);
	sc_expect16(j, sc_u16(&in));
	while (sc_more(j)) {
		if (!sc_bit(&in)) {
			sc_put(j, sc_u8(&bytes));
		} else if (!sc_bit(&in)) {
			sc_put(j, 0);
		} else if (sc_bit(&in)) {
			sc_copy(j, 2, 1);
		} else {
			u32 k = 0;

			while (sc_bit(&in))
				if (++k > 15)
					sc_fail(j);
			sc_put_run(j, 0, (1u << k | sc_bits(&in, k)) + 1);
		}
	}
	sc_done(&in);
	sc_done(&bytes);
}

enum { GURU_BYTE, GURU_ZERO, GURU_ZEROS, GURU_AGAIN };
static const struct sc_cmd guru_cmds[] = {
	SC_RUNS_OF(SC_NOT_ZERO, GURU_BYTE, 1, 1, 9),
	SC_RUNS_OF(SC_ZERO, GURU_ZERO, 1, 1, 2),
	SC_HOOKED(GURU_AGAIN, 1, 1, 3),
};

static void guru_hook(struct sc_plan *p, u32 i, void *user)
{
	(void)user;
	if (i >= 2 && p->s[i] == p->s[i - 2])
		sc_plan_try(p, i, &guru_cmds[2], 1, 1, i - 2);
}

void sc_guru_guru_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 10, SC_MSB8), bytes = sc_new(j, 0, 0);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = guru_hook;
	sc_plan_add(&p, guru_cmds, SC_COUNT(guru_cmds));
	for (u32 k = 0; k < 8; k++) {
		struct sc_cmd zeros = { .tag = GURU_ZEROS,
					.src = SC_RUN,
					.when = SC_ZERO,
					.cost = 4 + 2 * k };
		zeros.min = (1u << k) + 1;
		zeros.max = sc_min(0xff, 2u << k);
		sc_plan_add(&p, &zeros, 1);
	}
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		u32 k = sc_log2(c.len - 1);

		switch (c.tag) {
		case GURU_BYTE:
			sc_wbit(&o, 0);
			sc_w8(&bytes, p.s[c.at]);
			break;
		case GURU_ZERO:
			sc_wbits(&o, 2, 2);
			break;
		case GURU_AGAIN:
			sc_wbits(&o, 7, 3);
			break;
		default:
			sc_wbits(&o, 6, 3);
			sc_wbits(&o, (2u << k) - 2, k + 1);
			sc_wbits(&o, c.len - 1, k);
			break;
		}
	}
	sc_set32b(o.p, 0x4e4d5030);
	sc_set16(o.p + 4, bytes.n);
	sc_set_size16(j, o.p + 6, o.n - 10);
	sc_set16(o.p + 8, j->n);
	sc_append(&o, &bytes);
	sc_offer(j, &o);
}

/* ================================================================== */
/* Field sizes that adapt along the way */
/* ================================================================== */

/* Longest copy and largest distance present in the source. */
struct survey {
	u32 len, dist;
};

static void survey_hook(struct sc_plan *p, u32 i, void *user)
{
	struct survey *v = user;
	u32 src = 0, len = sc_plan_longest(p, i, 0x10000, &src);

	if (len > v->len)
		v->len = len;
	if (len && i - src > v->dist)
		v->dist = i - src;
}

static struct survey survey(struct sc_plan *p)
{
	static const struct sc_cmd any = { .src = SC_LITERAL,
					   .min = 1,
					   .max = 0x10000 };
	struct survey v = { 0, 0 };

	p->hook = survey_hook;
	p->user = &v;
	sc_plan_add(p, &any, 1);
	sc_plan_solve(p);
	sc_plan_clear(p);
	p->hook = NULL;
	return v;
}

/*
 * The length field grows by one bit after a length whose two leading bits are
 * 1, and shrinks when they are 0.
 */
static u32 next_width(u32 width, u32 v, u32 smallest, u32 largest)
{
	u32 top = v >> (width - 2) & 3;

	if (top == 3)
		return sc_min(width + 1, largest);
	return top == 0 && width > smallest ? width - 1 : width;
}

/* ------------------------------ Syndicate -------------------------- */

#define SYNDICATE_LEN_MIN 2u
#define SYNDICATE_BITS_MAX 16u

/* Minimum worthwhile length, depending on the number of bits of a copy. */
static u32 syndicate_shortest(u32 bits)
{
	return bits < 9 ? 1 : bits < 17 ? 2 : 3;
}

void sc_syndicate_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_LSB8);
	u32 width = sc_u8(&in), dist_bits = sc_u8(&in), largest, dist, v;

	sc_u8(&in); /* initial minimum length, can be deduced */
	largest = sc_u8(&in);
	if (width < SYNDICATE_LEN_MIN || width > SYNDICATE_BITS_MAX ||
	    dist_bits == 0 || dist_bits > SYNDICATE_BITS_MAX ||
	    largest < SYNDICATE_LEN_MIN || largest > SYNDICATE_BITS_MAX)
		sc_fail(j);
	for (;;) {
		if (sc_bit(&in)) {
			sc_put(j, sc_bits_low(&in, 8));
			continue;
		}
		dist = sc_bits_low(&in, dist_bits);
		if (dist == 0)
			break;
		v = sc_bits_low(&in, width);
		sc_copy(j, dist, v + syndicate_shortest(width + dist_bits));
		width = next_width(width, v, SYNDICATE_LEN_MIN, largest);
	}
	sc_done(&in);
}

/* Maximum useful width of the length field for copies of `longest`. */
static u32 syndicate_largest(u32 longest, u32 dist_bits)
{
	u32 largest = SYNDICATE_LEN_MIN;

	for (u32 w = SYNDICATE_LEN_MIN; w < SYNDICATE_BITS_MAX; w++)
		if (longest > syndicate_shortest(w + dist_bits) + (1u << w) - 1)
			largest = w + 1;
	return largest;
}

/* One state per width of the length field. */
static void syndicate_commands(struct sc_plan *p, u32 dist_bits, u32 largest)
{
	p->states = largest - SYNDICATE_LEN_MIN + 1;
	sc_plan_clear(p);
	for (u32 w = SYNDICATE_LEN_MIN; w <= largest; w++) {
		const u32 low = syndicate_shortest(w + dist_bits),
			  quarter = 1u << (w - 2);
		const u32 bound[4] = { 0, quarter, 3 * quarter, 4 * quarter };
		struct sc_cmd raw = SC_BYTES(LITERAL, 1, 1, 9, 0);

		raw.from = (u8)(w - SYNDICATE_LEN_MIN);
		raw.to = raw.from;
		sc_plan_add(p, &raw, 1);
		for (u32 k = 0; k < 3; k++) {
			u32 next = next_width(w, bound[k], SYNDICATE_LEN_MIN,
					      largest);
			struct sc_cmd copy = SC_COPIES(COPY, low + bound[k],
						       low + bound[k + 1] - 1,
						       1 + w + dist_bits,
						       (1u << dist_bits) - 1);

			copy.from = raw.from;
			copy.to = (u8)(next - SYNDICATE_LEN_MIN);
			sc_plan_add(p, &copy, 1);
		}
	}
}

/* Selects the cheapest initial state and returns it. */
static u32 cheapest_start(struct sc_plan *p)
{
	u32 best = SC_NIL, first = 0;

	for (u32 s = 0; s < p->states; s++) {
		p->first = s;
		if (sc_plan_cost(p) < best) {
			best = sc_plan_cost(p);
			first = s;
		}
	}
	p->first = first;
	sc_plan_rewind(p);
	return first;
}

static void syndicate_try(struct sc_job *j, struct sc_plan *p, u32 dist_bits,
			  u32 largest)
{
	struct sc_out o = sc_new(j, 4, SC_LSB8);
	struct sc_step c;
	u32 first;

	syndicate_commands(p, dist_bits, largest);
	p->first = 0;
	sc_plan_solve(p);
	first = cheapest_start(p) + SYNDICATE_LEN_MIN;
	while (sc_plan_next(p, &c)) {
		u32 width = c.from + SYNDICATE_LEN_MIN,
		    least = syndicate_shortest(width + dist_bits);

		sc_wbit(&o, c.tag == LITERAL);
		if (c.tag == LITERAL) {
			sc_wbits_low(&o, p->s[c.at], 8);
		} else {
			sc_wbits_low(&o, c.dist, dist_bits);
			sc_wbits_low(&o, c.len - least, width);
		}
	}
	sc_wbits(&o, 0, 1 + dist_bits);
	o.p[0] = (u8)first;
	o.p[1] = (u8)dist_bits;
	o.p[2] = (u8)(syndicate_shortest(first + dist_bits) - 1);
	o.p[3] = (u8)largest;
	sc_offer(j, &o);
}

void sc_syndicate_encode(struct sc_job *j)
{
	struct sc_plan p;
	struct survey limits;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	limits = survey(&p);
	for (u32 bits = 1; bits <= SYNDICATE_BITS_MAX; bits++) {
		syndicate_try(j, &p, bits, syndicate_largest(limits.len, bits));
		if ((1u << bits) - 1 >= limits.dist)
			break;
	}
}

/* ---------------------------- Cannon Fodder ------------------------ */

/*
 * The length adapts as above. The distance field gains one bit each time a
 * command ends at a position whose corresponding bit is 1.
 */
#define CANNON_LEN_MIN 4u
#define CANNON_BITS_MAX 14u

void sc_cannon_fodder_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);
	u32 width = CANNON_LEN_MIN, dist_bits = 1;

	sc_expect(j, sc_u32b(&in));
	while (sc_more(j)) {
		if (sc_bit(&in)) {
			u32 v = sc_bits(&in, width);

			sc_copy(j, sc_bits(&in, dist_bits) + 1, v + 1);
			width = next_width(width, v, CANNON_LEN_MIN,
					   CANNON_BITS_MAX);
		} else {
			sc_put(j, sc_bits(&in, 8));
		}
		if (dist_bits < CANNON_BITS_MAX && j->size >> dist_bits & 1)
			dist_bits++;
	}
	sc_done(&in);
}

/*
 * Size of the distance field at i, as long as no command jumps over all the
 * positions between two powers of two. The encoder imposes this rule on itself,
 * which avoids tracking this size as one more state.
 */
static u32 cannon_dist_bits(u32 i)
{
	u32 w = sc_width(i);

	return w < 1 ? 1 : sc_min(w, CANNON_BITS_MAX);
}

static void cannon_hook(struct sc_plan *p, u32 i, void *user)
{
	const u32 dist_bits = cannon_dist_bits(i);
	const u32 octave = dist_bits < CANNON_BITS_MAX ? (2u << dist_bits) - 1 :
							 p->n;
	u32 src = 0, len = sc_plan_longest(p, i, 1u << dist_bits, &src),
	    last = 0;

	(void)user;
	if (i + len == p->n)
		last = len; /* no matter where the last command lands */
	len = sc_min(len, octave - i);
	for (u32 s = 0; s < p->states; s++) {
		const u32 width = s + CANNON_LEN_MIN,
			  quarter = 1u << (width - 2);
		const u32 bound[4] = { 0, quarter, 3 * quarter, 4 * quarter };

		for (u32 k = 0; k < 3; k++) {
			struct sc_cmd copy = { .tag = COPY,
					       .from = (u8)s,
					       .cost = 1 + width + dist_bits };
			copy.to = (u8)(next_width(
					       width, bound[k], CANNON_LEN_MIN,
					       p->states - 1 + CANNON_LEN_MIN) -
				       CANNON_LEN_MIN);
			sc_plan_try(p, i, &copy, bound[k] + 1,
				    sc_min(len, bound[k + 1]), src);
			if (last > bound[k] && last <= bound[k + 1])
				sc_plan_try(p, i, &copy, last, last, src);
		}
	}
}

static void cannon_fodder_write(struct sc_out *o, const struct sc_plan *p,
				const struct sc_step *c)
{
	sc_wbit(o, c->tag == COPY);
	if (c->tag == LITERAL) {
		sc_wbits(o, p->s[c->at], 8);
	} else {
		sc_wbits(o, c->len - 1, c->from + CANNON_LEN_MIN);
		sc_wbits(o, c->dist - 1, cannon_dist_bits(c->at));
	}
}

void sc_cannon_fodder_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 4, SC_MSB8);
	u32 largest = CANNON_LEN_MIN;
	struct survey limits;
	struct sc_plan p;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	limits = survey(&p);
	/*
	 * Beyond this width, no copy can make it grow any more.
	 */
	while (largest < CANNON_BITS_MAX && limits.len > 3u << (largest - 2))
		largest++;
	p.states = largest - CANNON_LEN_MIN + 1;
	p.hook = cannon_hook;
	for (u32 s = 0; s < p.states; s++) {
		struct sc_cmd raw = SC_BYTES(LITERAL, 1, 1, 9, 0);
		raw.from = (u8)s;
		raw.to = (u8)s;
		sc_plan_add(&p, &raw, 1);
	}
	sc_plan_solve(&p);
	sc_plan_write(&p, &o, cannon_fodder_write);
	sc_set32b(o.p, j->n);
	sc_offer(j, &o);
}
