/*
 * codec_sfc_back.c - formats read backwards: the block is compressed and
 * decompressed starting from its last byte, so that it can be decompressed in
 * place.
 *
 * The encoder works on the reversed source, then reverses the result; the
 * decoder reads the compressed data from its end, then reverses the block it
 * obtained.
 */
#include <string.h>

#include "codec/sfc_formats.h"

enum { LITERAL, BYTES, COPY, COPY_2, COPY_PLANE, RUN, SLOPE, NOTHING };

static const u8 *reversed_source(struct sc_job *j)
{
	u8 *p = sc_alloc(j, j->n);

	memcpy(p, j->src, j->n);
	sc_reverse(p, j->n);
	return p;
}

static void finish(struct sc_job *j, u32 end)
{
	if (j->size != j->limit || end > j->n)
		sc_fail(j);
	sc_reverse(j->out, j->size);
	j->end = end;
}

/* --------- Super 4WD The Baja, Soccer Kid, Doom (method 1) --------- */

/*
 * Same prefixes for all three; all the data goes through the bit stream.
 */
struct amiga {
	int bits;
	u32 first; /* bytes of the first unit read, which holds the marker */
	u32 len_base; /* value 0 of the length field of long copies */
	u32 max;
	u32 dist_bits; /* of long copies */
	int raw_bytes; /* bytes written the Super 4WD way */
};

static const struct amiga baja = { SC_LSB16, 2, 5, 5 + 0xff, 8, 1 };
static const struct amiga soccer = { SC_LSB8, 4, 1, 0x100, 12, 0 };
static const struct amiga doom = { SC_LSB16, 2, 5, 5 + 0xff, 12, 0 };

/*
 * A byte that fits in the current unit is stored as is; otherwise, high bits
 * first.
 */
static u32 amiga_u8(struct sc_in *in, const struct amiga *f)
{
	return f->raw_bytes && (in->left == 0 || in->left >= 8) ?
		       sc_bits_low(in, 8) :
		       sc_bits(in, 8);
}

static void amiga_w8(struct sc_out *o, const struct amiga *f, u32 v)
{
	if (f->raw_bytes && (o->left == 0 || o->left >= 8))
		sc_wbits_low(o, v, 8);
	else
		sc_wbits(o, v, 8);
}

/*
 * Compressed data: [from, to). In the first unit read, the highest bit set is a
 * marker: only the bits below it count.
 */
static struct sc_in amiga_open(struct sc_job *j, const struct amiga *f,
			       u32 from, u32 to)
{
	struct sc_in in = sc_open_reversed(j, from, to, f->bits);
	u32 size = to - from, word = 0;

	if (f->bits & SC_WORD) {
		u8 *p = sc_alloc(j, size);

		memcpy(p, in.p, size);
		/* little-endian words remain so once reversed */
		sc_swap_pairs(p, size);
		in.p = p;
	}
	for (u32 k = 0; k < f->first && k < size; k++)
		word |= sc_u8(&in) << 8 * k;
	if (word == 0)
		sc_fail(j);
	in.left = sc_log2(word);
	in.word = word;
	return in;
}

static void amiga_read(struct sc_job *j, const struct amiga *f, u32 from,
		       u32 to)
{
	struct sc_in in = amiga_open(j, f, from, to);

	while (sc_more(j)) {
		u32 n, k = sc_bit(&in);

		if (k == 0 && sc_bit(&in)) {
			sc_copy(j, amiga_u8(&in, f), 2);
			continue;
		}
		if (k == 0) {
			n = sc_bits(&in, 3) + 1;
		} else {
			k = sc_bits(&in, 2);
			if (k < 2) {
				sc_copy(j, sc_bits(&in, 9 + k), 3 + k);
				continue;
			}
			n = amiga_u8(&in, f);
			if (k == 2) {
				u32 dist = f->dist_bits == 8 ?
						   amiga_u8(&in, f) :
						   sc_bits(&in, f->dist_bits);

				sc_copy(j, dist, n + f->len_base);
				continue;
			}
			n += 9;
		}
		while (n-- > 0)
			sc_put(j, amiga_u8(&in, f));
	}
}

static void amiga_put(struct sc_out *o, const struct amiga *f,
		      const struct sc_plan *p, const struct sc_step *c)
{
	if (c->tag != COPY) {
		sc_wbits(o, c->tag == LITERAL ? 0 : 7,
			 c->tag == LITERAL ? 2 : 3);
		if (c->tag == LITERAL)
			sc_wbits(o, c->len - 1, 3);
		else
			amiga_w8(o, f, c->len - 9);
		for (u32 k = 0; k < c->len; k++)
			amiga_w8(o, f, p->s[c->at + k]);
	} else if (c->len == 2) {
		sc_wbits(o, 1, 2);
		amiga_w8(o, f, c->dist);
	} else if (c->len < 5) {
		sc_wbits(o, c->len + 1, 3);
		sc_wbits(o, c->dist, c->len + 6);
	} else {
		sc_wbits(o, 6, 3);
		amiga_w8(o, f, c->len - f->len_base);
		if (f->dist_bits == 8)
			amiga_w8(o, f, c->dist);
		else
			sc_wbits(o, c->dist, f->dist_bits);
	}
}

static struct sc_out amiga_write(struct sc_job *j, const struct amiga *f,
				 u32 header)
{
	const struct sc_cmd cmds[] = {
		SC_BYTES(LITERAL, 1, 8, 5, 8),
		SC_BYTES(BYTES, 9, 0x108, 11, 8),
		SC_COPIES(COPY, 2, 2, 10, 0xff),
		SC_COPIES(COPY, 3, 3, 12, 0x1ff),
		SC_COPIES(COPY, 4, 4, 13, 0x3ff),
		SC_COPIES(COPY, 5, f->max, 11 + f->dist_bits,
			  (1u << f->dist_bits) - 1),
	};
	struct sc_out o = sc_new(j, header, f->bits);
	struct sc_plan p;
	struct sc_step c;
	u32 first;

	sc_plan_init(&p, j, reversed_source(j), j->n, 0, 0);
	sc_plan_add(&p, cmds, SC_COUNT(cmds));
	sc_plan_solve(&p);
	sc_wbit(&o, 0); /* this bit leaves room for the marker */
	while (sc_plan_next(&p, &c)) {
		amiga_put(&o, f, &p, &c);
	}
	first = sc_min(f->first, o.n - header);
	for (u32 k = 0; k < first; k++) {
		u32 above = k + 1 < first ? o.p[header + k + 1] : 1;

		o.p[header + k] = (u8)(o.p[header + k] >> 1 | above << 7);
	}
	return o;
}

static void turn_words(struct sc_out *o, u32 header)
{
	sc_reverse(o->p + header, o->n - header);
	sc_swap_pairs(o->p + header, o->n - header);
}

void sc_super_4wd_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 end = sc_u16(&in) + 2;

	in = sc_open(j, end, 0);
	sc_expect(j, sc_u16(&in));
	amiga_read(j, &baja, 2, end);
	finish(j, end + 2);
}

void sc_super_4wd_encode(struct sc_job *j)
{
	struct sc_out o = amiga_write(j, &baja, 2);

	if (o.n - 2 > 0xffff)
		sc_fail(j);
	turn_words(&o, 2);
	sc_set16(o.p, o.n - 2);
	sc_w16(&o, j->n);
	sc_offer(j, &o);
}

void sc_soccer_kid_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 end = sc_u32b(&in);

	if (end < 8 || end > j->n)
		sc_fail(j);
	in = sc_open(j, end, 0); /* after the checksum */
	sc_expect(j, sc_u32b(&in));
	amiga_read(j, &soccer, 4, end - 4);
	finish(j, end + 4);
}

void sc_soccer_kid_encode(struct sc_job *j)
{
	struct sc_out o = amiga_write(j, &soccer, 4);
	u8 sum[4] = { 0, 0, 0, 0 };

	for (u32 i = 4; i < o.n; i++)
		sum[i & 3] ^= o.p[i];
	sc_reverse(o.p + 4, o.n - 4);
	sc_reverse(sum, 4);
	sc_wn(&o, sum, 4);
	sc_w16b(&o, j->n >> 16);
	sc_w16b(&o, j->n);
	sc_set32b(o.p, o.n - 4);
	sc_offer(j, &o);
}

/* ------------------------------- Doom ------------------------------ */

/*
 * Three methods. The last two are sequences of bytes ended by 0: method 3
 * separates the odd bytes from the even bytes, and adds decreasing runs.
 */
enum { DOOM_BITS = 4, DOOM_WHOLE = 8, DOOM_PLANES = 12 };
#define DOOM_DIST 0x800u

static void doom_commands(struct sc_job *j, struct sc_in *in, int planes,
			  u32 limit)
{
	while (j->size < limit) {
		u32 b = sc_u8(in), n, v;

		if (b >= 0x80) {
			v = b << 8 | sc_u8(in);
			sc_copy(j, (v & 0x7ff) + 1, (b >> 3 & 15) + 3);
		} else if (b >= 0x40) {
			/* these bytes are in normal order */
			n = (b & 0x3f) + 1;
			if (n > j->n || in->pos + n > in->end)
				sc_fail(j);
			for (u32 k = n; k-- > 0;)
				sc_put(j, in->p[in->pos + k]);
			in->pos += n;
		} else if (b >= 0x20 && !planes) {
			sc_copy(j, (b & 0x1f) + 1, 1);
		} else if (b >= 0x20) {
			v = sc_u8(in);
			for (n = (b & 0x1f) + 3; n-- > 0; v--)
				sc_put(j, v);
		} else if (b) {
			sc_put_run(j, sc_u8(in), b + 2);
		} else {
			sc_fail(j);
		}
	}
}

/*
 * The odd bytes, then the even ones, each starting from the end -> reversed
 * block.
 */
static void doom_join(struct sc_job *j)
{
	u32 n = j->size, odd = n / 2;
	u8 *p = sc_alloc(j, n);

	memcpy(p, j->out, n);
	for (u32 i = 0; i < n; i++) {
		u32 at = n - 1 - i; /* position in the final block */

		j->out[i] = at & 1 ? p[odd - 1 - at / 2] : p[n - 1 - at / 2];
	}
}

static void doom_read(struct sc_job *j, struct sc_in *in, u32 method)
{
	u32 size = sc_u16(in);

	sc_expect(j, size);
	if (method == DOOM_BITS) {
		u32 at = in->pos, end = at + sc_u16(in);

		if (end < at + 2)
			sc_fail(j);
		amiga_read(j, &doom, at + 2, end);
		finish(j, end);
		return;
	}
	if (sc_u8(in) != (method == DOOM_WHOLE ? 1 : 2))
		sc_fail(j);
	if (method == DOOM_PLANES)
		doom_commands(j, in, 1, size / 2);
	doom_commands(j, in, method == DOOM_PLANES, size);
	if (sc_u8(in) != 0)
		sc_fail(j);
	if (method == DOOM_PLANES)
		doom_join(j);
	finish(j, in->pos);
}

void sc_doom_1_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 method = sc_u16(&in);

	if (method != DOOM_BITS && method != DOOM_WHOLE &&
	    method != DOOM_PLANES)
		sc_fail(j);
	doom_read(j, &in, method);
}

void sc_doom_2_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	if (j->n < 3)
		sc_fail(j);
	doom_read(j, &in, j->src[2] == 1 ? DOOM_WHOLE : DOOM_PLANES);
}

static void doom_write(struct sc_out *o, struct sc_plan *p)
{
	struct sc_step c;

	while (sc_plan_next(p, &c)) {
		const u8 *s = p->s + c.at;

		switch (c.tag) {
		case RUN:
			sc_w8(o, c.len - 2);
			sc_w8(o, *s);
			break;
		case SLOPE:
			sc_w8(o, 0x20 | (c.len - 3));
			sc_w8(o, *s);
			break;
		case LITERAL:
			sc_w8(o, 0x20 | (c.dist - 1));
			break;
		case BYTES:
			sc_w8(o, 0x40 | (c.len - 1));
			for (u32 k = c.len; k-- > 0;)
				sc_w8(o, s[k]);
			break;
		default:
			sc_w16b(o, 0x8000 | (c.len - 3) << 11 | (c.dist - 1));
			break;
		}
	}
}

static const struct sc_cmd doom_common[] = {
	SC_BYTES(BYTES, 1, 0x40, 1, 1),
	SC_RUNS(RUN, 3, 0x21, 2),
};

static void doom_whole(struct sc_job *j, struct sc_out *o)
{
	static const struct sc_cmd cmds[] = {
		SC_COPIES(LITERAL, 1, 1, 1, 0x20),
		SC_COPIES2(COPY, 3, 0x12, 2, DOOM_DIST),
	};
	struct sc_plan p;

	sc_plan_init(&p, j, reversed_source(j), j->n, 0, 0);
	sc_plan_add(&p, doom_common, SC_COUNT(doom_common));
	sc_plan_add(&p, cmds, SC_COUNT(cmds));
	sc_plan_solve(&p);
	doom_write(o, &p);
}

static const struct sc_cmd doom_slope = { .tag = SLOPE,
					  .src = SC_DEC,
					  .min = 3,
					  .max = 0x22,
					  .cost = 2 };
static const struct sc_cmd doom_copy = SC_COPIES(COPY, 3, 0x12, 2, DOOM_DIST);
/* from the odd bytes, without leaving them */
static const struct sc_cmd doom_far = SC_HOOKED(COPY, 3, 0x12, 2);

static void doom_hook(struct sc_plan *p, u32 i, void *user)
{
	u32 best = 2;

	(void)user;
	for (u32 k = sc_plan_previous(p, i); k != SC_NIL && i - k <= DOOM_DIST;
	     k = sc_plan_previous(p, k)) {
		u32 len = sc_min(sc_plan_common(p, i, k), doom_far.max);

		if (k < p->start)
			len = sc_min(len, p->start - k);
		if (len > best) {
			best = len;
			sc_plan_try(p, i, &doom_far, doom_far.min, len, k);
			if (len == doom_far.max)
				break;
		}
	}
}

static void doom_planes(struct sc_job *j, struct sc_out *o)
{
	const u8 *s = reversed_source(j);
	u32 odd = j->n / 2, even = j->n - odd;
	u8 *planes = sc_alloc(j, j->n);
	struct sc_plan p;

	for (u32 i = 0; i < j->n; i++) {
		u32 at = j->n - 1 - i;

		planes[at & 1 ? odd - 1 - at / 2 : j->n - 1 - at / 2] = s[i];
	}
	if (odd) {
		sc_plan_init(&p, j, planes, odd, 0, 0);
		sc_plan_add(&p, doom_common, SC_COUNT(doom_common));
		sc_plan_add(&p, &doom_slope, 1);
		sc_plan_add(&p, &doom_copy, 1);
		sc_plan_solve(&p);
		doom_write(o, &p);
	}
	sc_plan_init(&p, j, planes + odd, even, odd, 0);
	memcpy(p.s, planes, odd);
	p.hook = doom_hook;
	sc_plan_add(&p, doom_common, SC_COUNT(doom_common));
	sc_plan_add(&p, &doom_slope, 1);
	sc_plan_add(&p, &doom_far, 1);
	sc_plan_solve(&p);
	doom_write(o, &p);
}

/* `header`: 2 if the method number precedes the data, 0 otherwise. */
static void doom_bytes(struct sc_job *j, u32 header, u32 method)
{
	struct sc_out o = sc_new(j, header + 3, 0);

	if (header)
		sc_set16(o.p, method);
	sc_set16(o.p + header, j->n);
	o.p[header + 2] = method == DOOM_WHOLE ? 1 : 2;
	if (method == DOOM_WHOLE)
		doom_whole(j, &o);
	else
		doom_planes(j, &o);
	sc_w8(&o, 0);
	sc_offer(j, &o);
}

void sc_doom_1_encode(struct sc_job *j)
{
	struct sc_out o = amiga_write(j, &doom, 6);

	if (o.n - 4 <= 0xffff) {
		turn_words(&o, 6);
		sc_set16(o.p, DOOM_BITS);
		sc_set16(o.p + 2, j->n);
		sc_set16(o.p + 4, o.n - 4);
		sc_offer(j, &o);
	}
	doom_bytes(j, 2, DOOM_WHOLE);
	doom_bytes(j, 2, DOOM_PLANES);
}

void sc_doom_2_encode(struct sc_job *j)
{
	doom_bytes(j, 0, DOOM_WHOLE);
	doom_bytes(j, 0, DOOM_PLANES);
}

/* ------------------------------ Super Loopz ------------------------ */

#define LOOPZ_SIGNATURE 0x43724d21u /* "CrM!" */
#define LOOPZ_HEADER 14u
#define LOOPZ_BYTES 15u /* shortest sequence of raw bytes */
static const struct sc_range loopz_len[] = {
	/* the code missing from the third one announces bytes */
	{ 0x02, 0x03, 2, 0x0, 0, 0, 1 },
	{ 0x04, 0x07, 4, 0x8, 0, 0, 2 },
	{ 0x08, 0x16, 7, 0x60, 0, 0, 4 },
	{ 0x17, 0x116, 11, 0x700, 0, 0, 8 },
};

static const struct sc_range loopz_dist[] = {
	{ 0x0001, 0x001f, 7, 0x41, 0, 0, 5 },
	{ 0x0020, 0x021f, 10, 0, 0, 0, 9 },
	{ 0x0220, 0x421f, 16, 0xc000, 0, 0, 14 },
};

void sc_super_loopz_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 end, valid, n;

	if (sc_u32b(&in) != LOOPZ_SIGNATURE)
		sc_fail(j);
	in.pos += 2;
	sc_expect(j, sc_u32b(&in));
	n = sc_u32b(&in);
	if (n < 2 || n > j->n)
		sc_fail(j);
	end = LOOPZ_HEADER + n - 2;
	in = sc_open(j, end, 0);
	valid = sc_u16b(&in); /* useful bits of the first two bytes */
	if (valid > 16)
		sc_fail(j);
	in = sc_open_reversed(j, LOOPZ_HEADER, end, SC_LSB8);
	sc_bits(&in, 16 - valid);
	while (sc_more(j)) {
		if (sc_bit(&in)) {
			sc_put(j, sc_bits_low(&in, 8));
		} else if (sc_range(&in, &in, loopz_len, SC_COUNT(loopz_len),
				    &n)) {
			sc_copy(j,
				sc_need(&in, loopz_dist, SC_COUNT(loopz_dist)),
				n);
		} else {
			n = sc_bits_low(&in, sc_bit(&in) ? 5 : 14) +
			    LOOPZ_BYTES;
			while (n-- > 0)
				sc_put(j, sc_bits_low(&in, 8));
		}
	}
	finish(j, end + 2);
}

static const struct sc_cmd super_loopz_cmds[] = {
	SC_BYTES(LITERAL, 1, 1, 9, 0),
	SC_BYTES(BYTES, LOOPZ_BYTES, LOOPZ_BYTES + 0x1f, 14, 8),
	SC_BYTES(BYTES, LOOPZ_BYTES, LOOPZ_BYTES + 0x3fff, 23, 8),
};

static void super_loopz_write(struct sc_out *o, const struct sc_plan *p,
			      const struct sc_step *c)
{
	if (c->tag == COPY) {
		sc_wbit(o, 0);
		sc_wrange(o, o, loopz_len, SC_COUNT(loopz_len), c->len);
		sc_wrange(o, o, loopz_dist, SC_COUNT(loopz_dist), c->dist);
		return;
	}
	if (c->tag == LITERAL) {
		sc_wbit(o, 1);
	} else {
		int brief = c->len <= LOOPZ_BYTES + 0x1f;

		sc_wbits(o, 0x6f, 8);
		sc_wbit(o, brief);
		sc_wbits_low(o, c->len - LOOPZ_BYTES, brief ? 5 : 14);
	}
	for (u32 k = 0; k < c->len; k++)
		sc_wbits_low(o, p->s[c->at + k], 8);
}

void sc_super_loopz_encode(struct sc_job *j)
{
	static const struct sc_cmd copy = { .tag = COPY,
					    .src = SC_COPY,
					    .cost = 1 };
	struct sc_out o = sc_new(j, LOOPZ_HEADER, SC_LSB8);
	struct sc_plan p;

	sc_plan_init(&p, j, reversed_source(j), j->n, 0, 0);
	sc_plan_add(&p, super_loopz_cmds, SC_COUNT(super_loopz_cmds));
	sc_plan_ranges(&p, copy, loopz_dist, SC_COUNT(loopz_dist), loopz_len,
		       SC_COUNT(loopz_len));
	sc_plan_solve(&p);
	sc_wbit(&o, 0);
	sc_plan_write(&p, &o, super_loopz_write);
	sc_reverse(o.p + LOOPZ_HEADER, o.n - LOOPZ_HEADER);
	sc_w16b(&o, 15);
	sc_set32b(o.p, LOOPZ_SIGNATURE);
	sc_set32b(o.p + 6, j->n);
	sc_set32b(o.p + 10, o.n - LOOPZ_HEADER);
	sc_offer(j, &o);
}

/* -------------------------------- NBA Jam -------------------------- */

/*
 * Raw bytes and copies alternate. A copy never overlaps its origin, and it is
 * the gap between the two that is written: distance - length + 1.
 */
static const struct sc_range jam_bytes[] = {
	{ 0x0000, 0x0000, 1, 0x0, 0, 0, 0 },
	{ 0x0001, 0x0003, 3, 0x4, 0, 0, 0 },
	{ 0x0004, 0x0013, 8, 0xe0, 0, 0, 0 },
	{ 0x0014, 0x0103, 13, 0x1e00 + 0x10, 0, 0, 0 },
	{ 0x0104, 0xffff, 21, 0x1f0000 + 0x100, 0, 0, 0 },
};

static const struct sc_range jam_len[] = {
	{ 0x002, 0x002, 1, 0x1, 0, 0, 0 },
	{ 0x003, 0x003, 2, 0x0, 0, 0, 0 },
	{ 0x004, 0x013, 7, 0x20, 0, 0, 0 },
	{ 0x014, 0x103, 11, 0x300 + 0x10, 0, 0, 0 },
};

static const struct sc_range jam_gap[] = {
	{ 0x001, 0x00ff, 9, 0x1, 0, 0, 0 },
	{ 0x100, 0xffff, 17, 0x10000 + 0x100, 0, 0, 0 },
};

enum { JAM_BYTES, JAM_COPY }; /* what is expected */
#define JAM_NEAR 0xffu

void sc_nba_jam_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 end = sc_u16(&in), valid;

	if (end < 3)
		sc_fail(j);
	in = sc_open(j, end - 1, 0);
	valid = sc_u8(&in); /* useful bits, high ones of the first byte */
	if (valid > 8)
		sc_fail(j);
	sc_expect(j, sc_u16(&in));
	in = sc_open_reversed(j, 2, end - 1, SC_MSB8);
	sc_in_ready(&in);
	in.word >>= 8 - valid;
	in.left = valid;
	while (sc_more(j)) {
		u32 n;

		sc_raw(&in, sc_need(&in, jam_bytes, SC_COUNT(jam_bytes)));
		if (!sc_more(j))
			break;
		n = sc_need(&in, jam_len, SC_COUNT(jam_len));
		sc_copy(j,
			(n == 2 ? sc_bits(&in, 8) : sc_need(&in, jam_gap, 2)) +
				n - 1,
			n);
	}
	finish(j, end + 2);
}

/*
 * jam_copy[gap][length]; the gap of a two-byte copy has no prefix.
 */
static const struct sc_cmd jam_copy[2][4] = {
#define JAM(lo, hi, bits)    \
	{ .tag = COPY,       \
	  .src = SC_BY_HOOK, \
	  .from = JAM_COPY,  \
	  .to = JAM_BYTES,   \
	  .min = lo,         \
	  .max = hi,         \
	  .cost = bits }
	{ JAM(2, 2, 9), JAM(3, 3, 11), JAM(4, 0x13, 16), JAM(0x14, 0x103, 20) },
	{ JAM(1, 0, 0), JAM(3, 3, 19), JAM(4, 0x13, 24), JAM(0x14, 0x103, 28) },
#undef JAM
};

#define JAM_CHAIN 512u

/*
 * Tries lengths lo to hi from k. The longest ones have the smallest gap.
 */
static void jam_try(struct sc_plan *p, u32 i, u32 k, u32 lo, u32 hi)
{
	u32 dist = i - k,
	    near = sc_max(lo, dist > JAM_NEAR ? dist - JAM_NEAR + 1 : 0);

	for (u32 far = 0; far < 2; far++) {
		u32 first = far ? lo : near,
		    last = far ? sc_min(hi, near - 1) : hi;
		for (u32 n = 0; n < 4; n++) {
			const struct sc_cmd *c = &jam_copy[far][n];
			u32 from = sc_max(first, c->min),
			    to = sc_min(last, c->max);
			if (from == to)
				sc_plan_relax(p, i, c, from, c->cost, k);
			else if (from < to)
				sc_plan_try(p, i, c, from, to, k);
		}
	}
}

static void jam_hook(struct sc_plan *p, u32 i, void *user)
{
	/* previous position where the same pair starts */
	const u32 *last = user;
	u32 best = 2, steps = 0, k, len;

	for (k = last[i]; k != SC_NIL && i - k < 2;)
		k = last[k];
	if (k != SC_NIL && i - k <= JAM_NEAR + 1)
		jam_try(p, i, k, 2, 2);
	for (k = sc_plan_previous(p, i);
	     k != SC_NIL && best < 0x103 && steps++ < JAM_CHAIN;
	     k = sc_plan_previous(p, k)) {
		len = sc_min(sc_plan_common(p, i, k), i - k);
		if (len > best) {
			/* the rest was seen from closer */
			jam_try(p, i, k, best + 1, len);
			best = len;
		}
	}
	len = sc_plan_longest(p, i, 0xffff, &k);
	if (len > best && sc_min(len, i - k) > best)
		jam_try(p, i, k, best + 1, sc_min(len, i - k));
}

static void nba_jam_write(struct sc_out *o, const struct sc_plan *p,
			  const struct sc_step *c)
{
	if (c->tag != COPY) {
		sc_wrange(o, o, jam_bytes, SC_COUNT(jam_bytes), c->len);
		sc_wn(o, p->s + c->at, c->len);
	} else {
		u32 gap = c->dist - c->len + 1;

		sc_wrange(o, o, jam_len, SC_COUNT(jam_len), c->len);
		if (c->len == 2)
			sc_wbits(o, gap, 8);
		else
			sc_wrange(o, o, jam_gap, 2, gap);
	}
}

void sc_nba_jam_encode(struct sc_job *j)
{
	static const struct sc_cmd none = { .tag = NOTHING,
					    .src = SC_NOTHING,
					    .from = JAM_BYTES,
					    .to = JAM_COPY,
					    .cost = 1 };
	struct sc_out o = sc_new(j, 2, SC_MSB8);
	struct sc_plan p;

	sc_plan_init(&p, j, reversed_source(j), j->n, 0, 0);
	p.states = 2;
	p.hook = jam_hook;
	p.user = sc_plan_pairs(&p);
	for (u32 k = 1; k < SC_COUNT(jam_bytes); k++) {
		struct sc_cmd b = { .tag = BYTES,
				    .src = SC_LITERAL,
				    .from = JAM_BYTES,
				    .to = JAM_COPY,
				    .per = 8 };
		b.min = jam_bytes[k].min;
		b.max = jam_bytes[k].max;
		b.cost = jam_bytes[k].bits;
		sc_plan_add(&p, &b, 1);
	}
	sc_plan_add(&p, &none, 1);
	for (u32 far = 0; far < 2; far++)
		sc_plan_add(&p, jam_copy[far], 4);
	sc_plan_solve(&p);
	sc_plan_write(&p, &o, nba_jam_write);
	if (o.n + 1 > 0xffff)
		sc_fail(j);
	sc_reverse(o.p + 2, o.n - 2);
	sc_set16(o.p, o.n + 1);
	sc_w8(&o, 8);
	sc_w16(&o, j->n);
	sc_offer(j, &o);
}
