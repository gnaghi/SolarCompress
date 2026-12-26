/*
 * codec_chips.c - data read by the decompression chips of the cartridges:
 * S-DD1 (Star Ocean, Street Fighter Alpha 2) and SPC7110 (Tengai Makyou Zero,
 * Momotarou Dentetsu Happy, Super Power League 4).
 *
 * Both encode the pixels bit by bit, from the neighboring pixels, with
 * probabilities that adapt. The model is the same for reading and writing: so
 * it is written only once, and only the function that exchanges a bit with the
 * data changes direction.
 *
 * The size is not in the data. S-DD1: Format2, or failing that MaxDataSize.
 * SPC7110: Format2 = mode of the chip (0: 1 plane, 1: 2 planes, 2: 4 planes)
 * + 4 * size, or failing that MaxDataSize.
 */
#include <string.h>

#include "codec/sfc_core.h"
#include "codec/sfc_formats.h"

/* ------------------------------- S-DD1 ------------------------------- */

/*
 * Each context has a likely value and a state; the state gives the code k in
 * use. A word of code k covers up to 2^k bits: "0" = 2^k likely values; "1"
 * followed by k bits = less than 2^k likely values, then an unlikely one. All
 * the contexts that use code k share the same word, and a word is read when its
 * first bit is requested.
 */
struct sdd1_state {
	u8 code;
	u8 likely, unlikely; /* next states, at the end of a word */
};

static const struct sdd1_state sdd1_states[33] = {
	{ 0, 25, 25 }, { 0, 2, 1 },   { 0, 3, 1 },   { 0, 4, 2 },
	{ 0, 5, 3 },   { 1, 6, 4 },   { 1, 7, 5 },   { 1, 8, 6 },
	{ 1, 9, 7 },   { 2, 10, 8 },  { 2, 11, 9 },  { 2, 12, 10 },
	{ 2, 13, 11 }, { 3, 14, 12 }, { 3, 15, 13 }, { 3, 16, 14 },
	{ 3, 17, 15 }, { 4, 18, 16 }, { 4, 19, 17 }, { 5, 20, 18 },
	{ 5, 21, 19 }, { 6, 22, 20 }, { 6, 23, 21 }, { 7, 24, 22 },
	{ 7, 24, 23 }, { 0, 26, 1 },  { 1, 27, 2 },  { 2, 28, 4 },
	{ 3, 29, 8 },  { 4, 30, 12 }, { 5, 31, 16 }, { 6, 32, 18 },
	{ 7, 24, 22 },
};

struct sdd1_word {
	u8 code;
	u8 count; /* likely values before the unlikely one */
	u8 broken; /* 1: ends with an unlikely value */
};

struct sdd1 {
	struct sc_in *in; /* reading; NULL: writing */
	struct sdd1_word *words; /* writing: words, in reading order */
	u32 nwords;
	struct {
		u32 left; /* likely values left, or already seen */
		int broken; /* an unlikely one follows them */
		u32 word; /* writing: current word + 1; 0 = none */
	} run[8];
	struct {
		u8 state, likely;
	} context[32];
	u32 history[8]; /* previous bits of each plane */
	u32 planes, neighbours; /* the two halves of the header */
	u32 count; /* bits already processed */
};

static u32 sdd1_read_bit(struct sdd1 *s, u32 code, int *end)
{
	u32 bit = 0;

	if (!s->run[code].left && !s->run[code].broken) {
		s->run[code].broken = (int)sc_bit(s->in);
		s->run[code].left = 1u << code;
		if (s->run[code].broken)
			s->run[code].left -= 1 + sc_bits_low(s->in, code);
	}
	if (s->run[code].left) {
		s->run[code].left--;
	} else {
		s->run[code].broken = 0;
		bit = 1;
	}
	*end = !s->run[code].left && !s->run[code].broken;
	return bit;
}

static void sdd1_write_bit(struct sdd1 *s, u32 code, u32 bit, int *end)
{
	struct sdd1_word *w;

	if (!s->run[code].word) {
		s->words[s->nwords].code = (u8)code;
		s->words[s->nwords].broken = 0;
		s->run[code].word = ++s->nwords;
		s->run[code].left = 0;
	}
	w = &s->words[s->run[code].word - 1];
	if (bit) {
		w->broken = 1;
		w->count = (u8)s->run[code].left;
	} else {
		s->run[code].left++;
	}
	*end = bit || s->run[code].left == 1u << code;
	if (*end)
		s->run[code].word = 0;
}

/* Reads a bit, or writes the given one. */
static u32 sdd1_bit(struct sdd1 *s, u32 context, u32 bit)
{
	const struct sdd1_state *t = &sdd1_states[s->context[context].state];
	u32 likely = s->context[context].likely;
	int end;

	if (s->in)
		bit = sdd1_read_bit(s, t->code, &end) ^ likely;
	else
		sdd1_write_bit(s, t->code, bit ^ likely, &end);
	if (end && bit == likely) {
		s->context[context].state = t->likely;
	} else if (end) {
		if (s->context[context].state < 2)
			s->context[context].likely ^= 1;
		s->context[context].state = t->unlikely;
	}
	return bit;
}

/* Plane of bit number s->count. */
static u32 sdd1_plane(const struct sdd1 *s)
{
	u32 pair = s->count >> 7; /* 8 rows of 8 pixels of 2 planes */

	switch (s->planes) {
	case 0: /* 2 planes */
		return s->count & 1;
	case 1: /* 8 planes */
		return (s->count & 1) + 2 * (pair & 3);
	case 2: /* 4 planes */
		return (s->count & 1) + 2 * (pair & 1);
	default: /* 1 byte per pixel */
		return s->count & 7;
	}
}

static u32 sdd1_pixel_bit(struct sdd1 *s, u32 bit)
{
	/* neighboring bits: on the left, and above (8 pixels earlier) */
	static const u16 above[4] = { 0x1c0, 0x180, 0xc0, 0x180 };
	u32 plane = sdd1_plane(s), h = s->history[plane];
	u32 context = (plane & 1) << 4 | (h & above[s->neighbours]) >> 5 |
		      (h & (s->neighbours == 3 ? 3 : 1));

	bit = sdd1_bit(s, context, bit);
	s->history[plane] = h << 1 | bit;
	s->count++;
	return bit;
}

/*
 * Two bytes, one per plane; the bits are interleaved. In mode 3, only one, its
 * low bit first.
 */
static void sdd1_bytes(struct sdd1 *s, u8 *p)
{
	for (u32 i = 0; i < 8 && s->planes == 3; i++)
		p[0] |= (u8)(sdd1_pixel_bit(s, p[0] >> i & 1) << i);
	for (u32 i = 8; i-- && s->planes != 3;) {
		p[0] |= (u8)(sdd1_pixel_bit(s, p[0] >> i & 1) << i);
		p[1] |= (u8)(sdd1_pixel_bit(s, p[1] >> i & 1) << i);
	}
}

void sc_sdd1_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);
	struct sdd1 s = { 0 };

	sc_expect_format2(j);
	s.in = &in;
	s.planes = sc_bits(&in, 2);
	s.neighbours = sc_bits(&in, 2);
	while (sc_more(j)) {
		u8 p[2] = { 0, 0 };

		sdd1_bytes(&s, p);
		sc_put(j, p[0]);
		if (s.planes != 3)
			sc_put(j, p[1]);
	}
	sc_done(&in);
}

static void sdd1_encode(struct sc_job *j, struct sdd1_word *words, u32 header)
{
	struct sc_out o = sc_new(j, 0, SC_MSB8);
	struct sdd1 s = { 0 };

	s.words = words;
	s.planes = header >> 2;
	s.neighbours = header & 3;
	for (u32 i = 0; i < j->n; i += s.planes == 3 ? 1 : 2) {
		u8 p[2] = { j->src[i], 0 };

		if (i + 1 < j->n)
			p[1] = j->src[i + 1];
		sdd1_bytes(&s, p);
	}
	sc_wbits(&o, header, 4);
	/* a word left incomplete is written "0": the rest is not read */
	for (u32 i = 0; i < s.nwords; i++) {
		const struct sdd1_word *w = &words[i];

		sc_wbit(&o, w->broken);
		if (w->broken)
			sc_wbits_low(&o, (1u << w->code) - 1 - w->count,
				     w->code);
	}
	sc_offer(j, &o);
}

void sc_sdd1_encode(struct sc_job *j)
{
	/* at worst one word per bit; + 1: leftover byte of an odd size */
	struct sdd1_word *words = sc_alloc(j, (j->n + 1) * 8 * sizeof(*words));

	for (u32 header = 0; header < 16; header++)
		sdd1_encode(j, words, header);
}

/* ------------------------------ SPC7110 ------------------------------ */

/*
 * Arithmetic coder: the current interval [low, low + large) is cut in two for
 * each bit, the likely value at the bottom. It is doubled as soon as its width
 * goes below 128, and only then does the state change.
 */
struct spc_state {
	u8 unlikely; /* width of the unlikely value */
	u8 next[2]; /* next state: likely value, unlikely one */
};

static const struct spc_state spc_states[53] = {
	{ 0x5a, { 1, 1 } },   { 0x25, { 2, 6 } },   { 0x11, { 3, 8 } },
	{ 0x08, { 4, 10 } },  { 0x03, { 5, 12 } },  { 0x01, { 5, 15 } },
	{ 0x5a, { 7, 7 } },   { 0x3f, { 8, 19 } },  { 0x2c, { 9, 21 } },
	{ 0x20, { 10, 22 } }, { 0x17, { 11, 23 } }, { 0x11, { 12, 25 } },
	{ 0x0c, { 13, 26 } }, { 0x09, { 14, 28 } }, { 0x07, { 15, 29 } },
	{ 0x05, { 16, 31 } }, { 0x04, { 17, 32 } }, { 0x03, { 18, 34 } },
	{ 0x02, { 5, 35 } },  { 0x5a, { 20, 20 } }, { 0x48, { 21, 39 } },
	{ 0x3a, { 22, 40 } }, { 0x2e, { 23, 42 } }, { 0x26, { 24, 44 } },
	{ 0x1f, { 25, 45 } }, { 0x19, { 26, 46 } }, { 0x15, { 27, 25 } },
	{ 0x11, { 28, 26 } }, { 0x0e, { 29, 26 } }, { 0x0b, { 30, 27 } },
	{ 0x09, { 31, 28 } }, { 0x08, { 32, 29 } }, { 0x07, { 33, 30 } },
	{ 0x05, { 34, 31 } }, { 0x04, { 35, 33 } }, { 0x04, { 36, 33 } },
	{ 0x03, { 37, 34 } }, { 0x02, { 38, 35 } }, { 0x02, { 5, 36 } },
	{ 0x58, { 40, 39 } }, { 0x4d, { 41, 47 } }, { 0x43, { 42, 48 } },
	{ 0x3b, { 43, 49 } }, { 0x34, { 44, 50 } }, { 0x2e, { 45, 51 } },
	{ 0x29, { 46, 44 } }, { 0x25, { 24, 45 } }, { 0x56, { 48, 47 } },
	{ 0x4f, { 49, 47 } }, { 0x47, { 50, 48 } }, { 0x41, { 51, 49 } },
	{ 0x3c, { 52, 50 } }, { 0x37, { 43, 51 } },
};

struct spc {
	struct sc_job *j;
	int writing;
	u32 large;
	u32 shifts; /* doublings already done */
	/* Reading: value - low, on 8 integer bits and 8 fraction bits. */
	u32 value;
	u32 pos, last; /* bytes read, and the last one */
	/* Writing: low, with unlimited precision. */
	struct sc_out *o;
	struct {
		u8 state, likely;
	} context[5][15];
	u32 bpp;
	u32 line, ranks; /* 1 plane: last pixels, and last ranks */
	u32 pixel[9]; /* the last 9 pixels; [0] = most recent */
	u8 recent[16]; /* colors, last used first */
};

static u32 spc_next_byte(struct spc *s)
{
	/* the register is up to two bytes ahead of the useful data */
	if (s->pos >= s->j->n + 2)
		sc_fail(s->j);
	s->last = s->pos < s->j->n ? s->j->src[s->pos] : 0;
	s->pos++;
	return s->last;
}

/* Adds v (8 bits) to the low bound, at its current place. */
static void spc_add_low(struct spc *s, u32 v)
{
	struct sc_out *o = s->o;
	u32 last = (s->shifts + 7) / 8;

	while (o->n <= last)
		sc_w8(o, 0);
	v <<= last * 8 - s->shifts;
	for (u32 i = last; v; i--) {
		v += o->p[i];
		o->p[i] = (u8)v;
		v >>= 8;
	}
}

/* Reads a bit, or writes the given one. */
static u32 spc_bit(struct spc *s, u32 set, u32 index, u32 bit)
{
	const struct spc_state *t = &spc_states[s->context[set][index].state];
	u32 likely = s->context[set][index].likely;
	u32 split = s->large - t->unlikely, odd;

	if (!s->writing)
		bit = (s->value >= split << 8) ^ likely;
	odd = bit ^ likely;
	if (odd) {
		if (s->writing)
			spc_add_low(s, split);
		else
			s->value -= split << 8;
	}
	s->large = odd ? t->unlikely : split;
	if (s->large < 128)
		s->context[set][index].state = t->next[odd];
	for (; s->large < 128; s->large <<= 1) {
		s->value <<= 1;
		if (!(++s->shifts & 7) && !s->writing)
			s->value += spc_next_byte(s);
	}
	if (odd && t->unlikely > 0x55)
		s->context[set][index].likely ^= 1;
	return bit;
}

/* Rank of color c in the list, then c moves to the front. */
static void spc_to_front(u8 *list, u32 c)
{
	u32 i = 0;

	while (list[i] != c)
		i++;
	memmove(list + 1, list, i);
	list[0] = (u8)c;
}

/* A pixel: read, or written if it is given. Its high bit is in plane 0. */
static u32 spc_pixel(struct spc *s, u32 x, u32 pixel)
{
	u8 list[16];
	u32 set = 0, rank = 0, diff = 0;

	if (s->bpp == 1) {
		/* difference with the pixel located 16 pixels earlier */
		u32 bit = 1u << (x & 3), before = s->line >> 15 & 1;

		rank = spc_bit(s, x >= 4, bit + ((bit - 1) & s->ranks) - 1,
			       pixel ^ before);
		pixel = rank ^ before;
		s->ranks = s->ranks << 1 | rank;
		s->line = s->line << 1 | pixel;
		return pixel;
	}

	/* neighbors: left (a), above (b), above left (c) */
	u32 a = s->pixel[s->bpp == 2 ? 1 : 0], b = s->pixel[7], c = s->pixel[8];

	if (a != b || b != c)
		diff = b == c ? 1 : a == c ? 2 : a == b ? 3 : 4;
	spc_to_front(s->recent, a);
	memcpy(list, s->recent, sizeof(list));
	spc_to_front(list, c);
	spc_to_front(list, b);
	spc_to_front(list, a);
	while (s->writing && list[rank] != pixel)
		rank++;

	/* the rank of the pixel, high bit first */
	for (u32 plane = 0, done = 0; plane < s->bpp; plane++) {
		u32 bit = rank >> (s->bpp - 1 - plane) & 1;

		set = s->bpp == 2 || (plane >= 2 && done <= 1) ? diff : 0;
		bit = spc_bit(s, set, (1u << plane) + done - 1, bit);
		done = done << 1 | bit;
		if (plane == s->bpp - 1)
			rank = done;
	}
	pixel = list[rank];
	memmove(s->pixel + 1, s->pixel, sizeof(s->pixel) - sizeof(*s->pixel));
	s->pixel[0] = pixel;
	return pixel;
}

/* A tile of 8 * bpp bytes, with planes interleaved two by two. */
static void spc_tile(struct spc *s, u8 *tile)
{
	for (u32 y = 0; y < 8; y++) {
		u8 *row[4];

		for (u32 p = 0; p < s->bpp; p++)
			row[p] = tile + (s->bpp == 1 ? y :
						       2 * y + (p & 1) +
							       (p >> 1) * 16);
		for (u32 x = 0; x < 8; x++) {
			u32 pixel = 0;

			for (u32 p = 0; p < s->bpp && s->writing; p++)
				pixel = pixel << 1 | (*row[p] >> (7 - x) & 1);
			pixel = spc_pixel(s, x, pixel);
			for (u32 p = 0; p < s->bpp; p++)
				if (pixel >> (s->bpp - 1 - p) & 1)
					*row[p] |= (u8)(0x80 >> x);
		}
	}
}

static void spc_start(struct spc *s, struct sc_job *j)
{
	memset(s, 0, sizeof(*s));
	s->j = j;
	if ((j->fmt2 & 3) == 3)
		sc_fail(j);
	s->bpp = 1u << (j->fmt2 & 3);
	s->large = 256;
	for (u32 i = 0; i < 16; i++)
		s->recent[i] = (u8)i;
}

void sc_spc7110_decode(struct sc_job *j)
{
	struct spc s;
	u32 low;

	spc_start(&s, j);
	j->fmt2 >>= 2;
	sc_expect_format2(j);
	s.value = spc_next_byte(&s) << 8;
	s.value |= spc_next_byte(&s);
	while (sc_more(j)) {
		u8 tile[32] = { 0 };

		spc_tile(&s, tile);
		for (u32 i = 0; i < 8 * s.bpp; i++)
			sc_put(j, tile[i]);
	}
	/* was the last byte read of any use? no, if any byte would do */
	low = s.shifts & 7;
	if (s.value >= s.last << low &&
	    s.value - (s.last << low) + (256u << low) <= s.large << 8)
		s.pos--;
	if (s.pos > j->n)
		sc_fail(j);
	j->end = s.pos;
}

void sc_spc7110_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, SC_MSB8);
	struct spc s;
	u32 unit, low;

	spc_start(&s, j);
	if (j->n % (8 * s.bpp))
		sc_fail(j);
	s.writing = 1;
	s.o = &o;
	for (u32 i = 0; i < j->n; i += 8 * s.bpp) {
		u8 tile[32];

		memcpy(tile, j->src + i, 8 * s.bpp);
		spc_tile(&s, tile);
	}
	/* the value of the final interval that takes the fewest bytes */
	spc_add_low(&s, 0);
	unit = o.n * 8 - 8 - s.shifts;
	low = o.p[o.n - 1];
	if (o.n > 1 && (low ? 256 - low : 0) + 256 <= s.large << unit) {
		o.n--;
		for (u32 i = o.n; low && i-- && !++o.p[i];)
			;
	}
	sc_offer(j, &o);
}
