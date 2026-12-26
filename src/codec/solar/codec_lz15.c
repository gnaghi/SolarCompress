/*
 * codec_lz15.c - LZ15: everything is written and read backwards, from the end.
 *
 * AddressToStart gives the end of the compressed data (0 = end of the file).
 * The bits are read from 32-bit words; the first word holds only 31 of them and
 * is completed by a bit set to 1 that marks its end.
 */
#include "codec/sfc_core.h"

/* ------------------------------ decoder ---------------------------- */

struct lz15 {
	u32 acc, used;
	int first; /* still in the first word */
	u32 cursor; /* start (going down) of the bytes produced */
};

/* Reads outside the file tolerated before giving up. */
#define EOF_LIMIT 0x10000u

static void read_back(struct sc_dec *d, u8 *b)
{
	d->pos--;
	sc_seek(d->pos);
	if (sc_read(b, 1) != 1 && ++d->eof > EOF_LIMIT)
		d->run = 0;
}

static u32 get_bit(struct sc_dec *d, struct lz15 *z)
{
	u32 word = z->acc;

	z->acc >>= 1;
	if (z->acc == 0) {
		word = 0;
		for (u32 i = 0; i < 4; i++) {
			u8 b = 0;

			read_back(d, &b);
			word |= (u32)b << (i * 8);
		}
		z->acc = word >> 1 | 0x80000000u;
		z->first = 0;
		z->used = 0;
	}
	z->used++;
	return word & 1;
}

static u32 get_bits(struct sc_dec *d, struct lz15 *z, u32 n)
{
	u32 v = 0;

	while (n-- > 0)
		v = v << 1 | get_bit(d, z);
	return v;
}

static void put_back(struct sc_dec *d, struct lz15 *z, u8 b)
{
	if (z->cursor == 0)
		d->run = 0;
	else
		d->out[--z->cursor] = b;
}

static u32 literal_count(struct sc_dec *d, struct lz15 *z)
{
	u32 n = get_bits(d, z, 3);

	if (n < 7)
		return n;
	if (!get_bit(d, z))
		return get_bits(d, z, 4) + 7;
	n = get_bits(d, z, 10);
	if (n == 0) {
		n = get_bits(d, z, 18) & 0xffff;
		if (n == 0)
			n = 0x10000;
	}
	return n;
}

static u32 distance_width(struct sc_dec *d, struct lz15 *z)
{
	if (!get_bit(d, z))
		return 16;
	return get_bit(d, z) ? 8 : 12;
}

/* Reads the length of a copy; *width receives the size of its distance. */
static u32 copy_length(struct sc_dec *d, struct lz15 *z, u32 *width)
{
	u32 len;

	switch (get_bits(d, z, 2)) {
	case 0:
		*width = 8;
		return 2;
	case 1:
		*width = get_bit(d, z) ? 8 : 14;
		return 3;
	case 2:
		*width = distance_width(d, z);
		return 4;
	}
	switch (get_bits(d, z, 2)) {
	case 0:
		len = 5;
		break;
	case 1:
		len = 6;
		break;
	case 2:
		len = get_bits(d, z, 2) + 7;
		break;
	default:
		len = sc_max(get_bits(d, z, 8), 1);
		break;
	}
	*width = distance_width(d, z);
	return len;
}

static void decode_copy(struct sc_dec *d, struct lz15 *z)
{
	u32 width, len = copy_length(d, z, &width);
	u32 src = get_bits(d, z, width) + z->cursor - 1;

	if (src >= SC_BLOCK_MAX || src + 1 < len) {
		d->run = 0;
		return;
	}
	for (u32 i = 0; i < len; i++)
		put_back(d, z, d->out[src - i]);
}

/* Filler bytes of a single word: they were not written. */
static void skip_missing(struct sc_dec *d, struct lz15 *z)
{
	u32 v = z->used < 32 ? z->acc << z->used : 0;

	for (u32 i = 0; i < 4; i++) {
		if (v >> (i * 8) & 0xff) {
			d->pos += 3 - i;
			z->used = 32;
			break;
		}
	}
}

/* 16-bit word, low byte read first. */
static u32 read_back16(struct sc_dec *d)
{
	u8 a = 0, b = 0;

	read_back(d, &b);
	read_back(d, &a);
	return (u32)a << 8 | b;
}

static void decode(struct sc_dec *d, struct lz15 *z)
{
	u32 total = read_back16(d), end = total ? SC_BLOCK_MAX - total : 0;

	z->cursor = SC_BLOCK_MAX;
	if (read_back16(d) != 0)
		return;

	z->acc = 0;
	u32 bit = get_bit(d, z); /* loads the first word... */

	z->acc = z->acc << 1 | bit; /* ... and makes it whole again */
	z->used = 0;
	z->first = 1;

	while (d->run) {
		for (u32 n = literal_count(d, z); n > 0 && d->run; n--)
			put_back(d, z, (u8)get_bits(d, z, 8));
		if (z->cursor <= end)
			break;
		decode_copy(d, z);
	}

	if (z->cursor != end)
		z->cursor = SC_BLOCK_MAX; /* inconsistent data */
	else if (z->first)
		skip_missing(d, z);
}

void sc_lz15_decode(struct sc_dec *d)
{
	struct lz15 z = { 0, 32, 0, SC_BLOCK_MAX };
	u32 base = d->pos ? 0 : sc_file_size();
	u32 start = d->pos + base;

	d->pos = start;
	decode(d, &z);
	d->start = z.cursor;
	d->size = SC_BLOCK_MAX - z.cursor;
	/* Bytes of the last word left unused. */
	d->pos += (32 - ((z.used + 7) & ~7u)) >> 3;
	/*
	 * AddressToStart + size read, as if reading had moved forward.
	 */
	d->pos = (start - base) + (start - d->pos);
}

/* ------------------------------ encoder ---------------------------- */

/*
 * The output is filled backwards: e->start goes down from the end of the
 * buffer.
 */
struct lz15_enc {
	struct sc_enc *e;
	u32 word, nbits; /* 32-bit word being assembled */
	int first; /* first word: 31 useful bits + an end bit */
};

static void out_back(struct sc_enc *e, u32 b)
{
	if (e->start == 0)
		e->ok = 0;
	else
		e->out[--e->start] = (u8)b;
}

static void flush_word(struct lz15_enc *z)
{
	for (u32 i = 0; i < 32; i += 8)
		out_back(z->e, z->word >> i);
	z->word = 0;
	z->nbits = 0;
	z->first = 0;
}

static void put_bit(struct lz15_enc *z, u32 bit)
{
	if (z->first && z->nbits == 31) {
		z->word = z->word >> 1 | 0x80000000u;
		flush_word(z);
	} else if (z->nbits == 32) {
		flush_word(z);
	}
	z->word = z->word >> 1 | (bit & 1) << 31;
	z->nbits++;
}

static void put_bits(struct lz15_enc *z, u32 v, u32 n)
{
	while (n-- > 0)
		put_bit(z, v >> n);
}

/* Size on 16 bits, then two zero bytes. */
static void put_head(struct sc_enc *e)
{
	e->start = SC_BLOCK_MAX;
	e->lit = e->n;
	out_back(e, e->n);
	out_back(e, e->n >> 8);
	out_back(e, 0);
	out_back(e, 0);
}

static void put_literal_count(struct lz15_enc *z, u32 n)
{
	if (n < 7) {
		put_bits(z, n, 3);
		return;
	}
	put_bits(z, 7, 3);
	put_bit(z, n >= 0x17);
	if (n < 0x17) {
		put_bits(z, n - 7, 4);
	} else if (n < 0x400) {
		put_bits(z, n, 10);
	} else {
		put_bits(z, 0, 10);
		put_bits(z, n & 0xffff, 18);
	}
}

/* Emits the bytes [pos, lit) starting from the end. */
static void put_literals(struct lz15_enc *z, u32 pos)
{
	struct sc_enc *e = z->e;

	put_literal_count(z, e->lit - pos);
	while (e->lit > pos && e->ok)
		put_bits(z, e->src[--e->lit], 8);
}

static u32 put_distance_width(struct lz15_enc *z, u32 dist)
{
	if (dist >= 0xfff) {
		put_bit(z, 0);
		return 16;
	}
	put_bit(z, 1);
	put_bit(z, dist < 0xff);
	return dist < 0xff ? 8 : 12;
}

/* Finds the best copy ending at pos-1. Returns the length. */
static u32 find(struct sc_enc *e, u32 pos, u32 *src)
{
	const u8 *s = e->src;
	u32 max = sc_min(pos, 0xff), limit = sc_min(e->n, pos + 0xfffe),
	    best = 0;
	u32 i = e->head[sc_pair(s + pos - 2)];

	/* Chains by decreasing positions; q = index of the last byte. */
	while (i != SC_NIL && i + 1 >= limit)
		i = e->next[i];
	for (; i != SC_NIL && i + 1 >= pos; i = e->next[i]) {
		u32 q = i + 1, dist = q - pos, len = 2;

		while (len < max && s[q - len] == s[pos - 1 - len])
			len++;
		if (len < best || (len == 2 && dist >= 0xff) ||
		    (len == 3 && dist >= 0x3fff))
			continue;
		best = len;
		*src = q;
		if (len > 3 && len == max && dist <= 0xfe)
			break;
	}
	return best;
}

/* Copy of len bytes; dist = distance - 1. */
static void put_copy(struct lz15_enc *z, u32 len, u32 dist)
{
	u32 width;

	if (len == 2) {
		put_bits(z, 0, 2);
		width = 8;
	} else if (len == 3) {
		put_bits(z, 1, 2);
		put_bit(z, dist < 0xff);
		width = dist < 0xff ? 8 : 14;
	} else if (len == 4) {
		put_bits(z, 2, 2);
		width = put_distance_width(z, dist);
	} else {
		put_bits(z, 3, 2);
		if (len < 7) {
			put_bits(z, len - 5, 2);
		} else if (len < 11) {
			put_bits(z, 2, 2);
			put_bits(z, len - 7, 2);
		} else {
			put_bits(z, 3, 2);
			put_bits(z, len, 8);
		}
		width = put_distance_width(z, dist);
	}
	put_bits(z, dist + 1, width);
}

/* Completes the last word, then records the size. */
static void put_tail(struct lz15_enc *z)
{
	struct sc_enc *e = z->e;

	if (z->first) {
		z->word = z->word >> 1 | 0x80000000u;
		z->nbits++;
	}
	z->word >>= (32 - z->nbits) & 31;
	for (u32 i = 0; i < (z->nbits + 7) / 8; i++)
		out_back(e, z->word >> (i * 8));
	e->size = SC_BLOCK_MAX - e->start;
}

static const struct {
	u16 min, max, dist, bits;
} copies[] = {
	{ 2, 2, 0xff, 10 },    { 3, 3, 0xff, 11 },     { 3, 3, 0x3fff, 17 },
	{ 4, 4, 0xff, 12 },    { 4, 4, 0xfff, 16 },    { 4, 4, 0xfffe, 19 },
	{ 5, 6, 0xff, 14 },    { 5, 6, 0xfff, 18 },    { 5, 6, 0xfffe, 21 },
	{ 7, 10, 0xff, 16 },   { 7, 10, 0xfff, 20 },   { 7, 10, 0xfffe, 23 },
	{ 11, 255, 0xff, 22 }, { 11, 255, 0xfff, 26 }, { 11, 255, 0xfffe, 29 },
};
static const struct {
	u32 min, max, bits;
} runs[] = {
	{ 1, 6, 3 },
	{ 7, 22, 8 },
	{ 23, 0x3ff, 14 },
	{ 0x400, 0x10000, 32 },
};

/*
 * State 1: literals have just been written, a copy must follow; a copy made
 * from state 0 pays the 3 bits of the zero literal count.
 */
static void add_commands(struct sc_plan *p)
{
	p->states = 2;
	for (u32 k = 0; k < SC_COUNT(runs); k++) {
		struct sc_cmd cmd = { .tag = 0,
				      .src = SC_LITERAL,
				      .per = 8,
				      .from = 0,
				      .to = 1,
				      .min = runs[k].min,
				      .max = runs[k].max,
				      .cost = runs[k].bits };
		sc_plan_add(p, &cmd, 1);
	}
	for (u32 k = 0; k < 2 * SC_COUNT(copies); k++) {
		u32 from = k % 2;
		struct sc_cmd cmd = { .tag = 1,
				      .src = SC_COPY,
				      .from = (u8)from,
				      .to = 0,
				      .min = copies[k / 2].min,
				      .max = copies[k / 2].max,
				      .dist = copies[k / 2].dist,
				      .cost = copies[k / 2].bits +
					      (from ? 0 : 3u) };
		sc_plan_add(p, &cmd, 1);
	}
}

/* Plan of minimum cost in bits, on the reversed source. */
static void lz15_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	struct lz15_enc z = { e, 0, 0, 1 };
	u32 n = j->n;
	u8 *r = sc_alloc(j, (size_t)n + 1);
	int after_literals = 0;
	struct sc_plan p;
	struct sc_step c;

	(void)arg;
	for (u32 i = 0; i < n; i++)
		r[i] = j->src[n - 1 - i];
	sc_plan_init(&p, j, r, n, 0, 0);
	add_commands(&p);
	sc_plan_solve(&p);

	put_head(e);
	while (sc_plan_next(&p, &c) && e->ok) {
		u32 pos = n - c.at; /* end of the command in the source */

		if (c.tag == 0) {
			put_literals(&z, pos - c.len);
			after_literals = 1;
			continue;
		}
		if (!after_literals)
			put_literals(&z, pos);
		after_literals = 0;
		put_copy(&z, c.len, c.dist - 1);
		e->lit = pos - c.len;
	}
	if (!after_literals)
		put_literals(&z, 0);
	put_tail(&z);
}

void sc_lz15_encode(struct sc_enc *e)
{
	struct lz15_enc z = { e, 0, 0, 1 };
	u32 pos = e->n, src = 0;

	if (e->smallest && e->n >= 2 && e->n < SC_BLOCK_MAX) {
		sc_smallest(e, lz15_best, 0);
		return;
	}

	if (!sc_enc_index_alloc(e))
		return;
	/* Decreasing positions, since encoding starts from the end. */
	for (u32 i = 0; i + 1 < e->n; i++) {
		u32 k = sc_pair(e->src + i);

		e->next[i] = e->head[k];
		e->head[k] = i;
	}

	put_head(e);
	while (e->ok && pos > 1) {
		u32 len = find(e, pos, &src), dist = src - pos;

		if (len == 0) {
			pos--;
			continue;
		}
		put_literals(&z, pos);
		put_copy(&z, len, dist);
		pos -= len;
		e->lit = pos;
	}
	put_literals(&z, 0);
	put_tail(&z);
}
