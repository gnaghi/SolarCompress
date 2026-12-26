/*
 * codec_sfc_bytes.c - formats whose commands take a whole number of bytes: the
 * value of the first byte gives the type and part of the length. (In two of
 * them, the unit is the half-byte.) The costs of the sc_cmd tables are in this
 * unit.
 */
#include <string.h>

#include "codec/sfc_formats.h"

enum {
	RAW,
	RAW_LONG,
	RUN,
	RUN_LONG,
	ZEROS,
	ZEROS_LONG,
	ONES,
	INC,
	ZERO_EVEN,
	SAME_EVEN,
	SAME_ODD,
	LOW_0,
	LOW_F,
	LOW,
	HIGH_0,
	HIGH_F,
	HIGH,
	PAIRS,
	COPY,
	COPY_MID,
	COPY_LONG,
	COPY_HUGE,
	COMMON,
	COMMON_FIRST,
	LAST_BYTE,
	LAST_WORD
};

/* Copies one source byte out of `step`. */
static void write_every(struct sc_out *o, const u8 *p, u32 n, u32 step)
{
	for (u32 i = 0; i < n; i += step)
		sc_w8(o, p[i]);
}

/*
 * Low (shift = 0) or high (4) half-bytes, two per byte; the last one is padded
 * with 0.
 */
static void write_halves(struct sc_out *o, const u8 *p, u32 n, u32 shift)
{
	for (u32 i = 0; i < n; i += 2)
		sc_w8(o, (p[i] >> shift & 15u) << 4 |
				 (i + 1 < n ? p[i + 1] >> shift & 15u : 0));
}

/* Alternates `n` times a constant byte and a byte read. */
static void read_even_same(struct sc_job *j, struct sc_in *in, u32 b, u32 n)
{
	while (n-- > 0) {
		sc_put(j, b);
		sc_put(j, sc_u8(in));
	}
}

/* Two half-bytes per byte read; `base` gives the other half of the result. */
static void read_halves(struct sc_job *j, struct sc_in *in, u32 base, u32 n,
			u32 shift)
{
	for (u32 b = 0, i = 0; i < n; i++) {
		if (i % 2 == 0)
			b = sc_u8(in);
		sc_put(j, base | (i % 2 == 0 ? b >> 4 : b & 15) << shift);
	}
}

/* ================================================================== */
/* Konami 2 */
/* ================================================================== */

#define KONAMI_PAD 0x21u

/*
 * param != NULL: even and odd bytes separated in each block of 16 bytes, which
 * bit 15 of the size indicates.
 */
static void konami_shuffle(const u8 *src, u8 *dst, u32 n, int split)
{
	for (u32 i = 0; i + 16 <= n; i += 16)
		for (u32 k = 0; k < 16; k++) {
			u32 apart = k / 2 + k % 2 * 8;

			dst[i + (split ? apart : k)] =
				src[i + (split ? k : apart)];
		}
}

void sc_konami_2_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 size = sc_u16(&in), end = size & 0x7fff;

	j->fill = 0;
	while (in.pos < end) {
		u32 b = sc_u8(&in), n = b & 0x1f;

		if (b < 0x80) {
			u32 at = (b << 8 | sc_u8(&in)) + KONAMI_PAD;
			u32 dist = (j->size - at) & 0x3ff;

			sc_copy(j, dist ? dist : 0x400, (b >> 2) + 2);
		} else if (b < 0xa0) {
			sc_raw(&in, n);
		} else if (b < 0xc0) {
			read_even_same(j, &in, 0, n + 2);
		} else if (b < 0xe0) {
			sc_put_run(j, sc_u8(&in), n + 2);
		} else {
			sc_put_run(j, 0, (b == 0xff ? sc_u8(&in) : n) + 2);
		}
	}
	if (size & 0x8000) {
		u8 *copy = sc_alloc(j, j->size + 1);

		memcpy(copy, j->out, j->size);
		konami_shuffle(copy, j->out, j->size, 0);
	}
	sc_done(&in);
}

static void konami_write(struct sc_out *o, const struct sc_plan *p,
			 const struct sc_step *c)
{
	const u8 *s = p->s + c->at;

	switch (c->tag) {
	case RAW:
		sc_w8(o, 0x80 + c->len);
		sc_wn(o, s, c->len);
		break;
	case RUN:
		sc_w8(o, 0xc0 + c->len - 2);
		sc_w8(o, *s);
		break;
	case ZEROS:
		sc_w8(o, 0xe0 + c->len - 2);
		break;
	case ZEROS_LONG:
		sc_w8(o, 0xff);
		sc_w8(o, c->len - 2);
		break;
	case ZERO_EVEN:
		sc_w8(o, 0xa0 + c->len / 2 - 2);
		write_every(o, s + 1, c->len, 2);
		break;
	default:
		sc_w16b(o, (c->len - 2) << 10 |
				   ((c->src - 2 * KONAMI_PAD) & 0x3ff));
		break;
	}
}

static void konami_encode(struct sc_job *j, const struct sc_cmd *cmds,
			  u32 ncmds)
{
	struct sc_out o = sc_new(j, 2, 0);
	struct sc_plan p;

	if (j->param) {
		u8 *split = sc_alloc(j, j->n);

		konami_shuffle(j->src, split, j->n, 1);
		j->src = split;
	}
	sc_plan_simple(&p, j, KONAMI_PAD, cmds, ncmds);
	sc_plan_write(&p, &o, konami_write);
	if (o.n >= 0x8000)
		sc_fail(j);
	sc_set16(o.p, o.n | (j->param ? 0x8000 : 0));
	sc_offer(j, &o);
}

/* Commands common to both generations of the format. */
#define KONAMI_COMMANDS             \
	{ .tag = RAW,               \
	  .src = SC_LITERAL,        \
	  .min = 1,                 \
	  .max = 31,                \
	  .cost = 1,                \
	  .per = 1 },               \
		{ .tag = RUN,       \
		  .src = SC_RUN,    \
		  .min = 2,         \
		  .max = 0x21,      \
		  .cost = 2 },      \
		{ .tag = ZERO_EVEN, \
		  .src = SC_EVEN,   \
		  .when = SC_ZERO,  \
		  .step = 2,        \
		  .min = 4,         \
		  .max = 0x42,      \
		  .cost = 1,        \
		  .per = 1 },       \
		{ .tag = COPY,      \
		  .src = SC_COPY,   \
		  .min = 2,         \
		  .max = 0x21,      \
		  .cost = 2,        \
		  .dist = 0x400 }

void sc_konami_2_encode(struct sc_job *j)
{
	static const struct sc_cmd cmds[] = {
		SC_RUNS_OF(SC_ZERO, ZEROS, 2, 0x20, 1),
		SC_RUNS_OF(SC_ZERO, ZEROS_LONG, 2, 0x101, 2), KONAMI_COMMANDS
	};
	konami_encode(j, cmds, SC_COUNT(cmds));
}

/* SC_LZ12, without trying to reproduce the choices of the DLL. */
void sc_konami_1_encode(struct sc_job *j)
{
	static const struct sc_cmd cmds[] = {
		SC_RUNS_OF(SC_ZERO, ZEROS, 2, 0x21, 1), KONAMI_COMMANDS
	};
	konami_encode(j, cmds, SC_COUNT(cmds));
}

/* ================================================================== */
/* Mouryou Senki Madara 2 */
/* ================================================================== */

#define MADARA_PAD 0x11u

/* 0x80-0xbf: one half of the bytes is constant. */
static void madara_2_halves(struct sc_job *j, struct sc_in *in, u32 b)
{
	static const u8 base[] = { 0x00, 0x00, 0x0f, 0xf0 };
	u32 k = b >> 4 & 3;

	read_halves(j, in, base[k], 2 * (b & 15) + 2, k % 2 ? 0 : 4);
}

/* 0xf8-0xff: long run, of zeros from 0xfc on. */
static void madara_2_long_run(struct sc_job *j, struct sc_in *in, u32 b)
{
	u32 n = (b & 3) << 8 | sc_u8(in);

	sc_put_run(j, b < 0xfc ? sc_u8(in) : 0, n);
}

void sc_madara_2_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 end = sc_u16(&in);

	j->fill = 0;
	while (in.pos < end) {
		u32 b = sc_u8(&in), n = b & 15, v;

		if (b < 0x40) {
			v = (b & 3) << 8 | sc_u8(&in);
			sc_copy(j, v ? v : 0x400, (b >> 2) + 2);
		} else if (b < 0x60) {
			sc_raw(&in, (b & 0x1f) + 1);
		} else if (b < 0x80) {
			sc_put_run(j, 0, (b & 0x1f) + 1);
		} else if (b < 0xc0) {
			madara_2_halves(j, &in, b);
		} else if (b < 0xd0) {
			read_even_same(j, &in, 0, n + 1);
		} else if (b < 0xe0) {
			sc_put_run(j, sc_u8(&in), n + 2);
		} else if (b < 0xf0) {
			v = sc_u8(&in);
			read_even_same(j, &in, v, n + 2);
		} else if (b < 0xf8) {
			sc_put_run(j, 0xff, n + 1);
		} else {
			madara_2_long_run(j, &in, b);
		}
	}
	sc_done(&in);
}

static void madara_2_write(struct sc_out *o, const struct sc_plan *p,
			   const struct sc_step *c)
{
	const u8 *s = p->s + c->at;
	u32 half = c->len / 2 - 1;

	switch (c->tag) {
	case RAW:
		sc_w8(o, 0x40 + c->len - 1);
		sc_wn(o, s, c->len);
		break;
	case ZEROS:
		sc_w8(o, 0x60 + c->len - 1);
		break;
	case LOW_0:
		sc_w8(o, 0x80 + half);
		write_halves(o, s, c->len, 4);
		break;
	case HIGH_0:
		sc_w8(o, 0x90 + half);
		write_halves(o, s, c->len, 0);
		break;
	case LOW_F:
		sc_w8(o, 0xa0 + half);
		write_halves(o, s, c->len, 4);
		break;
	case HIGH_F:
		sc_w8(o, 0xb0 + half);
		write_halves(o, s, c->len, 0);
		break;
	case ZERO_EVEN:
		sc_w8(o, 0xc0 + half);
		write_every(o, s + 1, c->len, 2);
		break;
	case RUN:
		sc_w8(o, 0xd0 + c->len - 2);
		sc_w8(o, *s);
		break;
	case SAME_EVEN:
		sc_w8(o, 0xe0 + half - 1);
		sc_w8(o, *s);
		write_every(o, s + 1, c->len, 2);
		break;
	case ONES:
		sc_w8(o, 0xf0 + c->len - 1);
		break;
	case RUN_LONG:
		sc_w16b(o, 0xf800 | c->len);
		sc_w8(o, *s);
		break;
	case ZEROS_LONG:
		sc_w16b(o, 0xfc00 | c->len);
		break;
	default:
		sc_w16b(o, (c->len - 2) << 10 | (c->dist & 0x3ff));
		break;
	}
}

void sc_madara_2_encode(struct sc_job *j)
{
#define HALVES(name, half, value) \
	{ .tag = name,            \
	  .src = half,            \
	  .when = value,          \
	  .step = 2,              \
	  .min = 2,               \
	  .max = 0x20,            \
	  .cost = 1,              \
	  .per = 1 }
	static const struct sc_cmd cmds[] = {
		SC_BYTES(RAW, 1, 0x20, 1, 1),
		SC_RUNS_OF(SC_ZERO, ZEROS, 1, 0x20, 1),
		SC_RUNS_OF(SC_ZERO, ZEROS_LONG, 0x21, 0x3ff, 2),
		SC_RUNS_OF(SC_FF, ONES, 1, 8, 1),
		SC_RUNS(RUN, 2, 0x11, 2),
		SC_RUNS(RUN_LONG, 0x12, 0x3ff, 3),
		HALVES(ZERO_EVEN, SC_EVEN, SC_ZERO),
		{ .tag = SAME_EVEN,
		  .src = SC_EVEN,
		  .step = 2,
		  .min = 4,
		  .max = 0x22,
		  .cost = 2,
		  .per = 1 },
		HALVES(HIGH_0, SC_HIGH, SC_ZERO),
		HALVES(HIGH_F, SC_HIGH, SC_FF),
		HALVES(LOW_0, SC_LOW, SC_ZERO),
		HALVES(LOW_F, SC_LOW, SC_FF),
		SC_COPIES(COPY, 2, 0x11, 2, 0x400),
	};
#undef HALVES
	struct sc_out o = sc_new(j, 2, 0);
	struct sc_plan p;

	sc_plan_simple(&p, j, MADARA_PAD, cmds, SC_COUNT(cmds));
	sc_plan_write(&p, &o, madara_2_write);
	sc_set_size16(j, o.p, o.n);
	sc_offer(j, &o);
}

/* ================================================================== */
/* Shin Megami Tensei II */
/* ================================================================== */

void sc_megami_tensei_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	for (;;) {
		u32 b = sc_u8(&in), n = b & 0x1f, v;

		if (b < 0x80) {
			v = b << 8 | sc_u8(&in);
			if (v == 0x7fff)
				break;
			sc_copy(j, 0x400 - (v & 0x3ff), (v >> 10) + 2);
		} else if (b < 0xa0) {
			sc_raw(&in, n + 1);
		} else if (b < 0xc0) {
			read_even_same(j, &in, 0, n + 1);
		} else if (b < 0xe0) {
			sc_put_run(j, sc_u8(&in), n + 2);
		} else {
			sc_put_run(j, 0, b == 0xff ? sc_u8(&in) + 0x20 : n + 1);
		}
	}
	sc_done(&in);
}

static const struct sc_cmd megami_tensei_cmds[] = {
	SC_BYTES(RAW, 1, 32, 1, 1),
	SC_RUNS_OF(SC_ZERO, ZEROS, 1, 0x1f, 1),
	SC_RUNS_OF(SC_ZERO, ZEROS_LONG, 0x20, 0x11f, 2),
	SC_RUNS(RUN, 2, 0x21, 2),
	{ .tag = ZERO_EVEN,
	  .src = SC_EVEN,
	  .when = SC_ZERO,
	  .step = 2,
	  .min = 2,
	  .max = 0x40,
	  .cost = 1,
	  .per = 1 },
	/*
	 * At a distance of one byte, the longest copy would be mistaken
	 * for the end.
	 */
	SC_COPIES2(COPY, 2, 0x21, 2, 0x400),
};

static void megami_tensei_write(struct sc_out *o, const struct sc_plan *p,
				const struct sc_step *c)
{
	const u8 *s = p->s + c->at;

	switch (c->tag) {
	case RAW:
		sc_w8(o, 0x80 + c->len - 1);
		sc_wn(o, s, c->len);
		break;
	case ZERO_EVEN:
		sc_w8(o, 0xa0 + c->len / 2 - 1);
		write_every(o, s + 1, c->len, 2);
		break;
	case RUN:
		sc_w8(o, 0xc0 + c->len - 2);
		sc_w8(o, *s);
		break;
	case ZEROS:
		sc_w8(o, 0xe0 + c->len - 1);
		break;
	case ZEROS_LONG:
		sc_w8(o, 0xff);
		sc_w8(o, c->len - 0x20);
		break;
	default:
		sc_w16b(o, (c->len - 2) << 10 | (0x400 - c->dist));
		break;
	}
}

void sc_megami_tensei_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);
	struct sc_plan p;

	sc_plan_simple(&p, j, 0, megami_tensei_cmds,
		       SC_COUNT(megami_tensei_cmds));
	sc_plan_write(&p, &o, megami_tensei_write);
	sc_w16b(&o, 0x7fff);
	sc_offer(j, &o);
}

/* ================================================================== */
/* Papuwa */
/* ================================================================== */

void sc_papuwa_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	sc_expect16(j, sc_u16(&in));
	while (sc_more(j)) {
		u32 b = sc_u8(&in), v;

		if (b < 0x40) { /* 00ddddll */
			sc_copy(j, (b >> 2) + 1, (b & 3) + 3);
		} else if (b < 0x80) { /* 01ddddll dddddddd */
			v = (b >> 2 & 15) << 8;
			sc_copy(j, (v | sc_u8(&in)) + 1, (b & 3) + 3);
		} else if (b < 0xc0) { /* 10lllldd dddddddd */
			v = (b & 3) << 8;
			sc_copy(j, (v | sc_u8(&in)) + 1, (b >> 2 & 15) + 7);
		} else if (b < 0xe0) { /* 110Lllll LLLLdddd dddddddd */
			v = sc_u16b(&in);
			sc_copy(j, (v & 0xfff) + 1,
				((b & 0x10) << 4 | v >> 12 << 4 | (b & 15)) +
					7);
		} else if (b < 0xf0) {
			sc_raw(&in, (b & 15) + 1);
		} else if (b < 0xf8) { /* 11110LLL llllllll LLLLdddd dddddddd */
			u32 low = sc_u8(&in);

			v = sc_u16b(&in);
			sc_copy(j, (v & 0xfff) + 1,
				((b & 7) << 12 | v >> 12 << 8 | low) + 0x207);
		} else {
			sc_raw(&in, ((b & 3) << 8 | sc_u8(&in)) + 0x11);
		}
	}
	sc_done(&in);
}

enum { NEAR, SHORT, MID, FAR, HUGE_COPY, BYTES, BYTES_LONG };

static const struct sc_cmd papuwa_cmds[] = {
	SC_BYTES(BYTES, 1, 0x10, 1, 1),
	SC_BYTES(BYTES_LONG, 0x11, 0x410, 2, 1),
	SC_COPIES(NEAR, 3, 6, 1, 0x10),
	SC_COPIES(MID, 7, 22, 2, 0x400),
	SC_COPIES(SHORT, 3, 6, 2, 0x1000),
	SC_COPIES(FAR, 7, 0x206, 3, 0x1000),
	SC_COPIES(HUGE_COPY, 0x207, 0x8206, 4, 0x1000),
};

static void papuwa_write(struct sc_out *o, const struct sc_plan *p,
			 const struct sc_step *c)
{
	u32 d = c->dist - 1, n;

	switch (c->tag) {
	case NEAR:
		sc_w8(o, d << 2 | (c->len - 3));
		break;
	case SHORT:
		sc_w16b(o, 0x4000 | (d >> 8) << 10 | (c->len - 3) << 8 |
				   (d & 0xff));
		break;
	case MID:
		sc_w16b(o, 0x8000 | (c->len - 7) << 10 | d);
		break;
	case FAR:
		n = c->len - 7;
		sc_w8(o, 0xc0 | (n >> 8) << 4 | (n & 15));
		sc_w16b(o, (n >> 4 & 15) << 12 | d);
		break;
	case HUGE_COPY:
		n = c->len - 0x207;
		sc_w8(o, 0xf0 | n >> 12);
		sc_w8(o, n);
		sc_w16b(o, (n >> 8 & 15) << 12 | d);
		break;
	case BYTES:
		sc_w8(o, 0xe0 + c->len - 1);
		sc_wn(o, p->s + c->at, c->len);
		break;
	default:
		sc_w16b(o, 0xf800 + c->len - 0x11);
		sc_wn(o, p->s + c->at, c->len);
		break;
	}
}

void sc_papuwa_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 2, 0);
	struct sc_plan p;

	sc_plan_simple(&p, j, 0, papuwa_cmds, SC_COUNT(papuwa_cmds));
	sc_plan_write(&p, &o, papuwa_write);
	sc_set16(o.p, j->n);
	sc_offer(j, &o);
}

/* ================================================================== */
/* Popful Mail */
/* ================================================================== */

/*
 * A 7-byte copy is extended by bytes 0x60-0x7f, of at most 31 bytes each.
 */
#define POPFUL_MORE 0x1fu

void sc_popful_mail_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 b, dist = 0;

	sc_u16(&in);
	while ((b = sc_u8(&in)) != 0) {
		if (b < 0x20) {
			sc_raw(&in, b);
		} else if (b < 0x40) {
			b = (b & 0x1f) << 8;
			sc_raw(&in, b | sc_u8(&in));
		} else if (b < 0x50) {
			sc_put_run(j, sc_u8(&in), (b & 15) + 4);
		} else if (b < 0x60) {
			b = (b & 15) << 8;
			b |= sc_u8(&in);
			sc_put_run(j, sc_u8(&in), b + 4);
		} else if (b < 0x80) {
			sc_copy(j, dist, b & POPFUL_MORE);
		} else {
			dist = (b & 0x1f) << 8 | sc_u8(&in);
			sc_copy(j, dist, (b >> 5 & 3) + 4);
		}
	}
	sc_done(&in);
}

static const struct sc_cmd popful_mail_cmds[] = {
	SC_BYTES(RAW, 1, 0x1f, 1, 1),
	SC_BYTES(RAW_LONG, 0x20, 0x1fff, 2, 1),
	SC_RUNS(RUN, 4, 0x13, 2),
	SC_RUNS(RUN_LONG, 0x14, 0x1003, 3),
	SC_COPIES(COPY, 4, 7, 2, 0x1fff),
};

static void popful_mail_write(struct sc_out *o, const struct sc_plan *p,
			      const struct sc_step *c)
{
	const u8 *s = p->s + c->at;
	u32 n;

	switch (c->tag) {
	case RAW:
		sc_w8(o, c->len);
		sc_wn(o, s, c->len);
		break;
	case RAW_LONG:
		sc_w16b(o, 0x2000 | c->len);
		sc_wn(o, s, c->len);
		break;
	case RUN:
		sc_w8(o, 0x40 | (c->len - 4));
		sc_w8(o, *s);
		break;
	case RUN_LONG:
		sc_w16b(o, 0x5000 | (c->len - 4));
		sc_w8(o, *s);
		break;
	default:
		n = sc_min(c->len, 7);
		sc_w16b(o, 0x8000 | (n - 4) << 13 | c->dist);
		for (n = c->len - n; n > 0; n -= sc_min(n, POPFUL_MORE))
			sc_w8(o, 0x60 | sc_min(n, POPFUL_MORE));
		break;
	}
}

void sc_popful_mail_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 2, 0);
	struct sc_plan p;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, popful_mail_cmds, SC_COUNT(popful_mail_cmds));
	/* Long copies: one more byte per slice of 31. */
	for (u32 k = 1; k <= POPFUL_MORE; k++) {
		struct sc_cmd more = { .tag = COPY,
				       .src = SC_COPY,
				       .step = POPFUL_MORE,
				       .per = 1,
				       .max = 0x10000,
				       .dist = 0x1fff };
		more.min = 7 + k;
		more.cost = 3 - more.min / POPFUL_MORE;
		sc_plan_add(&p, &more, 1);
	}
	sc_plan_solve(&p);
	sc_plan_write(&p, &o, popful_mail_write);
	sc_w8(&o, 0);
	sc_set_size16(j, o.p, o.n - 2);
	sc_offer(j, &o);
}

/* ================================================================== */
/* Sansara Naga 2, Tactics Ogre 1 */
/* ================================================================== */

void sc_sansara_naga_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	if (sc_u8(&in) != 'P' || sc_u8(&in) != '2')
		sc_fail(j);
	sc_expect16(j, sc_u16(&in));
	sc_u16(&in);
	while (sc_more(j)) {
		u32 b = sc_u8(&in), v;

		if (b == 0) {
			v = sc_u8(&in) << 16;
			v |= sc_u16b(&in);
			sc_copy(j, (v & 0x3ff) + 1, (v >> 10) + 1);
		} else if (b < 0x40) {
			sc_raw(&in, b);
		} else if (b < 0x80) {
			sc_copy(j, (b & 15) + 1, (b >> 4 & 3) + 2);
		} else {
			v = (b & 0x7f) << 8 | sc_u8(&in);
			sc_copy(j, (v & 0x3ff) + 1, (v >> 10) + 1);
		}
	}
	sc_done(&in);
}

static const struct sc_cmd sansara_naga_cmds[] = {
	SC_BYTES(RAW, 1, 0x3f, 1, 1),
	SC_COPIES(COPY, 2, 5, 1, 0x10),
	SC_COPIES(COPY_MID, 1, 0x20, 2, 0x400),
	SC_COPIES(COPY_LONG, 1, 0x4000, 4, 0x400),
};

static void sansara_naga_write(struct sc_out *o, const struct sc_plan *p,
			       const struct sc_step *c)
{
	u32 v = (c->len - 1) << 10 | (c->dist - 1);

	switch (c->tag) {
	case RAW:
		sc_w8(o, c->len);
		sc_wn(o, p->s + c->at, c->len);
		break;
	case COPY:
		sc_w8(o, 0x40 | (c->len - 2) << 4 | (c->dist - 1));
		break;
	case COPY_MID:
		sc_w16b(o, 0x8000 | v);
		break;
	default:
		sc_w8(o, 0);
		sc_w24b(o, v);
		break;
	}
}

void sc_sansara_naga_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 6, 0);
	struct sc_plan p;

	sc_plan_simple(&p, j, 0, sansara_naga_cmds,
		       SC_COUNT(sansara_naga_cmds));
	sc_plan_write(&p, &o, sansara_naga_write);
	o.p[0] = 'P';
	o.p[1] = '2';
	sc_set16(o.p + 2, j->n);
	sc_set_size16(j, o.p + 4, o.n - 6);
	sc_offer(j, &o);
}

void sc_tactics_ogre_1_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	sc_expect16(j, sc_u16(&in));
	while (sc_more(j)) {
		u32 b = sc_u8(&in), v;

		if (b >= 0x80) {
			v = b << 8 | sc_u8(&in);
			sc_copy(j, (v & 0x7ff) + 1, (v >> 11 & 15) + 3);
		} else if (b >= 0x40) {
			sc_raw(&in, (b & 0x3f) + 1);
		} else if (b >= 0x20) {
			sc_put_run(j, 0, (b & 0x1f) + 2);
		} else if (b >= 0x10) {
			v = sc_u16b(&in);
			sc_copy(j, (v & 0x3fff) + 1,
				(v >> 14 << 4 | (b & 15)) + 4);
		} else if (b == 0) {
			/* written by the game at the end of a bank */
			sc_next_bank(&in, SC_LOROM_BANK);
		} else {
			sc_fail(j);
		}
	}
	sc_done(&in);
}

static const struct sc_cmd tactics_ogre_1_cmds[] = {
	SC_BYTES(RAW, 1, 0x40, 1, 1),
	SC_RUNS_OF(SC_ZERO, ZEROS, 2, 0x21, 1),
	SC_COPIES(COPY, 3, 0x12, 2, 0x800),
	SC_COPIES(COPY_LONG, 4, 0x43, 3, 0x4000),
};

static void tactics_ogre_1_write(struct sc_out *o, const struct sc_plan *p,
				 const struct sc_step *c)
{
	u32 n = c->len - 4;

	switch (c->tag) {
	case RAW:
		sc_w8(o, 0x40 + c->len - 1);
		sc_wn(o, p->s + c->at, c->len);
		break;
	case ZEROS:
		sc_w8(o, 0x20 + c->len - 2);
		break;
	case COPY:
		sc_w16b(o, 0x8000 | (c->len - 3) << 11 | (c->dist - 1));
		break;
	default:
		sc_w8(o, 0x10 | (n & 15));
		sc_w16b(o, (n >> 4) << 14 | (c->dist - 1));
		break;
	}
}

void sc_tactics_ogre_1_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 2, 0);
	struct sc_plan p;

	sc_plan_simple(&p, j, 0, tactics_ogre_1_cmds,
		       SC_COUNT(tactics_ogre_1_cmds));
	sc_plan_write(&p, &o, tactics_ogre_1_write);
	sc_set16(o.p, j->n);
	sc_offer(j, &o);
}

/* ================================================================== */
/* Fire Emblem 4 */
/* ================================================================== */

/*
 * Peculiarity: a command 0xf8-0xfd refers to bytes already read from the
 * COMPRESSED stream, from which the next commands will come. A command can
 * start there and end in the normal continuation of the stream.
 */
#define FE4_BACK_MIN 3u
#define FE4_BACK_MAX 0x22u
#define FE4_BACK_DIST 0x1fffu
#define FE4_NEAR_MAX 10u
#define FE4_NEAR_DIST 0x3fu

struct fe4 {
	struct sc_job *j;
	struct sc_in in;
	u32 at, left; /* rereading in progress */
};

static u32 fe4_u8(struct fe4 *f)
{
	if (f->left) {
		f->left--;
		return f->in.p[f->at++];
	}
	return sc_u8(&f->in);
}

static u32 fe4_u16(struct fe4 *f, u32 high)
{
	return high << 8 | fe4_u8(f);
}

static void fe4_go_back(struct fe4 *f, u32 b)
{
	u32 here = f->in.pos - 1, v = sc_u8(&f->in), dist;

	if (b < 0xfc) {
		f->left = ((b & 3) << 3 | v >> 5) + FE4_BACK_MIN;
		dist = (v & 0x1f) << 8 | sc_u8(&f->in);
	} else {
		f->left = ((b & 1) << 2 | v >> 6) + FE4_BACK_MIN;
		dist = v & 0x3f;
	}
	if (dist < f->left || dist > here)
		sc_fail(f->j);
	f->at = here - dist;
}

/* 0x40-0x4f: bytes of which one half is constant. */
static void fe4_halves(struct fe4 *f, u32 n)
{
	struct sc_job *j = f->j;
	u32 mode = fe4_u8(f), first = mode & 15, b = 0;
	u32 shift = mode & 0x10 ? 4 : 0; /* variable half: high if 1 */
	u32 base = mode & 0x80 ? (mode & 0x40 ? 15 : 0) : first;

	base <<= 4 - shift;
	if (mode & 0x80)
		sc_put(j, base | first << shift);
	for (u32 i = 0; i < n; i++) {
		if (i % 2 == 0)
			b = fe4_u8(f);
		sc_put(j, base | (i % 2 == 0 ? b >> 4 : b & 15) << shift);
	}
}

/* 0x50-0x7f: doubled bytes, or a constant byte and one read. */
static void fe4_pairs(struct fe4 *f, u32 type, u32 n)
{
	u32 same = type == 5 ? 0 : fe4_u8(f);

	for (n += type == 5 ? 1 : 2; n > 0; n--) {
		u32 b = fe4_u8(f);

		sc_put(f->j, type == 6 ? same : b);
		sc_put(f->j, type == 7 ? same : b);
	}
}

void sc_fe4_decode(struct sc_job *j)
{
	struct fe4 f = { j, sc_open(j, 0, 0), 0, 0 };
	u32 b, v;

	while ((b = fe4_u8(&f)) != 0xff) {
		if (b < 0x40) {
			for (u32 n = b + 1; n > 0; n--)
				sc_put(j, fe4_u8(&f));
		} else if (b < 0x50) {
			fe4_halves(&f, (b & 15) + 2);
		} else if (b < 0x80) {
			fe4_pairs(&f, b >> 4, b & 15);
		} else if (b < 0xc0) {
			v = fe4_u16(&f, b);
			sc_copy(j, v & 0x3ff, (v >> 10 & 15) + 2);
		} else if (b < 0xe0) {
			v = fe4_u16(&f, b);
			v = fe4_u16(&f, v);
			sc_copy(j, v & 0x7fff, (v >> 15 & 0x3f) + 2);
		} else if (b < 0xf0) {
			v = fe4_u16(&f, b & 15);
			sc_put_run(j, fe4_u8(&f), v + 3);
		} else if (b < 0xf8) {
			sc_put_run(j, fe4_u8(&f), (b & 15) + 3);
		} else if (f.left || b == 0xfe) {
			sc_fail(j);
		} else {
			fe4_go_back(&f, b);
		}
	}
	sc_done(&f.in);
}

/*
 * The same long copy repeated gives a sequence of period 3. To shorten it, it
 * is better to first write a certain number of its bytes, which short then long
 * back references then double. l: length of the sequence, of which `known`
 * bytes are already written; returns the number of bytes to write and *shorts,
 * the number of short back references.
 */
static u32 fe4_repeat(u32 l, u32 *shorts)
{
	u32 best = SC_NIL, bytes = 0;

	for (u32 f = 3; f <= sc_min(l, 33); f += 3) {
		u32 unit = sc_min(f, 9);

		for (u32 t = 0; t <= 14 && f + t * unit <= l &&
				unit + 2 * t <= FE4_NEAR_DIST;
		     t++) {
			u32 rest = l - f - t * unit;
			u32 cost =
				f + 2 * t + rest / f * 3 + sc_min(rest % f, 3);
			if (cost < best) {
				best = cost;
				bytes = f;
				*shorts = t;
			}
		}
	}
	return bytes;
}

static void fe4_back(struct sc_out *o, u32 len, u32 dist)
{
	u32 n = len - FE4_BACK_MIN;

	if (len <= FE4_NEAR_MAX && dist <= FE4_NEAR_DIST) {
		sc_w8(o, 0xfc | n >> 2);
		sc_w8(o, n << 6 | dist);
	} else {
		sc_w8(o, 0xf8 | n >> 3);
		sc_w8(o, n << 5 | dist >> 8);
		sc_w8(o, dist);
	}
}

/*
 * Longest sequence of o that starts like p, `most` bytes at most; *dist
 * receives its distance.
 */
static u32 fe4_find(const struct sc_out *o, const u8 *p, u32 most, u32 *dist)
{
	u32 best = 0, from = 0;

	most = sc_min(most, FE4_BACK_MAX);
	for (u32 k = o->n;
	     k-- > 0 && o->n - k <= FE4_BACK_DIST && best < most;) {
		u32 len, limit = sc_min(most, o->n - k);

		if (o->p[k] != p[0] || limit <= best ||
		    o->p[k + best] != p[best])
			continue;
		len = sc_match(o->p + k, p, 1, limit);
		if (len > best) {
			best = len;
			from = k;
		}
	}
	*dist = o->n - from;
	return best;
}

/*
 * Writes a sequence of period 3 if that is better than a back reference of
 * `best` bytes; returns the number of bytes covered, or 0. `left` bytes remain
 * from p on, and the `known` previous ones belong to the sequence.
 */
static u32 fe4_put_repeat(struct sc_out *o, const u8 *p, u32 left, u32 known,
			  u32 best)
{
	u32 l = 3, shorts = 0, bytes, unit;

	while (l < left && p[l] == p[l - 3])
		l++;
	bytes = fe4_repeat(l + known, &shorts);
	if (bytes <= best + known)
		return 0;
	sc_wn(o, p, bytes - known);
	unit = sc_min(bytes, 9);
	for (u32 k = 0; k < shorts; k++)
		fe4_back(o, unit, unit + 2 * k);
	return bytes - known + shorts * unit;
}

/*
 * Second pass: replaces beginnings of commands by back references. start[]
 * marks the bytes of `a` where a command starts.
 */
static struct sc_out fe4_fold(struct sc_job *j, const struct sc_out *a,
			      const u8 *start)
{
	struct sc_out o = sc_new(j, 0, 0);
	u32 i = 0;

	while (i < a->n) {
		const u8 *p = a->p + i;
		u32 dist, best = fe4_find(&o, p, a->n - i, &dist), done = 0;

		if (best > FE4_BACK_MIN ||
		    (best == FE4_BACK_MIN && dist <= FE4_NEAR_DIST)) {
			if (p[0] >= 0xc0 && p[0] < 0xf0)
				done = fe4_put_repeat(&o, p, a->n - i,
						      dist == 3 ? 3 : 0, best);
			if (done) {
				i += done;
				continue;
			}
			fe4_back(&o, best, dist);
			i += best;
		} else {
			sc_w8(&o, a->p[i++]);
		}
		while (i < a->n && !start[i]) /* finish the current command */
			sc_w8(&o, a->p[i++]);
	}
	return o;
}

#define HALVES(name, half, value, first, last, base, next) \
	{ .tag = name,                                     \
	  .src = half,                                     \
	  .when = value,                                   \
	  .step = 2,                                       \
	  .min = first,                                    \
	  .max = last,                                     \
	  .cost = base,                                    \
	  .per = 1 },                                      \
		{ .tag = name,                             \
		  .src = half,                             \
		  .when = value,                           \
		  .step = 2,                               \
		  .min = first + 1,                        \
		  .max = last,                             \
		  .cost = next,                            \
		  .per = 1 }
static const struct sc_cmd fe4_cmds[] = {
	SC_BYTES(RAW, 1, 0x40, 1, 1),
	{ .tag = PAIRS,
	  .src = SC_PAIRS,
	  .step = 2,
	  .min = 2,
	  .max = 0x20,
	  .cost = 1,
	  .per = 1 },
	{ .tag = SAME_EVEN,
	  .src = SC_EVEN,
	  .step = 2,
	  .min = 4,
	  .max = 0x22,
	  .cost = 2,
	  .per = 1 },
	{ .tag = SAME_ODD,
	  .src = SC_ODD,
	  .step = 2,
	  .min = 4,
	  .max = 0x22,
	  .cost = 2,
	  .per = 1 },
	SC_RUNS(RUN, 3, 10, 2),
	SC_RUNS(RUN_LONG, 11, 0x1002, 3),
	SC_COPIES(COPY, 2, 0x11, 2, 0x3ff),
	SC_COPIES(COPY_LONG, 2, 0x41, 3, 0x7fff),
	/*
	 * Constant half 0 or 15: 2 + length / 2; other: rounded up.
	 */
	HALVES(HIGH_0, SC_HIGH, SC_ZERO, 3, 0x12, 2, 2),
	HALVES(HIGH_F, SC_HIGH, SC_FF, 3, 0x12, 2, 2),
	HALVES(LOW_0, SC_LOW, SC_ZERO, 3, 0x12, 2, 2),
	HALVES(LOW_F, SC_LOW, SC_FF, 3, 0x12, 2, 2),
	HALVES(HIGH, SC_HIGH, SC_NOT_ZERO_FF, 2, 0x11, 2, 3),
	HALVES(LOW, SC_LOW, SC_NOT_ZERO_FF, 2, 0x11, 2, 3),
};
#undef HALVES

static void fe4_write(struct sc_out *o, const struct sc_plan *p,
		      const struct sc_step *c)
{
	const u8 *s = p->s + c->at;
	u32 low = *s & 15u, high = *s >> 4, n = c->len;

	switch (c->tag) {
	case RAW:
		sc_w8(o, n - 1);
		sc_wn(o, s, n);
		break;
	case HIGH:
		sc_w16b(o, (0x40 + n - 2) << 8 | high);
		write_halves(o, s, n, 0);
		break;
	case LOW:
		sc_w16b(o, (0x40 + n - 2) << 8 | 0x10 | low);
		write_halves(o, s, n, 4);
		break;
	case HIGH_0:
	case HIGH_F:
		sc_w16b(o, (0x40 + n - 3) << 8 |
				   (c->tag == HIGH_0 ? 0x80 : 0xc0) | low);
		write_halves(o, s + 1, n - 1, 0);
		break;
	case LOW_0:
	case LOW_F:
		sc_w16b(o, (0x40 + n - 3) << 8 |
				   (c->tag == LOW_0 ? 0x90 : 0xd0) | high);
		write_halves(o, s + 1, n - 1, 4);
		break;
	case PAIRS:
		sc_w8(o, 0x50 + n / 2 - 1);
		write_every(o, s, n, 2);
		break;
	case SAME_EVEN:
		sc_w8(o, 0x60 + n / 2 - 2);
		sc_w8(o, s[0]);
		write_every(o, s + 1, n, 2);
		break;
	case SAME_ODD:
		sc_w8(o, 0x70 + n / 2 - 2);
		sc_w8(o, s[1]);
		write_every(o, s, n, 2);
		break;
	case COPY:
		sc_w16b(o, 0x8000 | (n - 2) << 10 | c->dist);
		break;
	case COPY_LONG:
		sc_w24b(o, 0xc00000 | (n - 2) << 15 | c->dist);
		break;
	case RUN:
		sc_w8(o, 0xf0 + n - 3);
		sc_w8(o, *s);
		break;
	default:
		sc_w16b(o, 0xe000 + n - 3);
		sc_w8(o, *s);
		break;
	}
}

void sc_fe4_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);
	u8 *start = sc_alloc(j, 3 * (size_t)j->n + 2);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_simple(&p, j, 0, fe4_cmds, SC_COUNT(fe4_cmds));
	while (sc_plan_next(&p, &c)) {
		start[o.n] = 1;
		fe4_write(&o, &p, &c);
	}
	start[o.n] = 1;
	sc_w8(&o, 0xff);
	o = fe4_fold(j, &o, start);
	sc_offer(j, &o);
}

/* ================================================================== */
/* Super Bomberman 5 */
/* ================================================================== */

#define BOMBERMAN_PAD 0x100u
static const u8 bomberman_dist[6] = { 1, 2, 4, 16, 32, 64 };

/*
 * ttt lllll: 0 = raw bytes, 1 = increasing run, otherwise copy at a fixed
 * distance.
 */
void sc_bomberman_5_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	sc_expect_format2(j);
	j->fill = 0;
	while (sc_more(j)) {
		u32 b = sc_u8(&in), n = (b & 0x1f) + 1;

		if (b < 0x20)
			sc_raw(&in, n);
		else if (b < 0x40)
			for (u32 last = j->size ? j->out[j->size - 1] : 0;
			     n > 0; n--)
				sc_put(j, ++last);
		else
			sc_copy(j, bomberman_dist[(b >> 5) - 2], n);
	}
	sc_done(&in);
}

static const struct sc_cmd bomberman_cmds[] = {
	SC_BYTES(RAW, 1, 0x20, 1, 1),
	SC_HOOKED(INC, 1, 0x20, 1),
	SC_HOOKED(COPY, 1, 0x20, 1),
};

/* user: current lengths for the increasing run, then each distance. */
static void bomberman_hook(struct sc_plan *p, u32 i, void *user)
{
	u32 *len = user;

	len[0] = p->s[i] == (u8)(p->s[i - 1] + 1) ? len[0] + 1 : 0;
	if (len[0])
		sc_plan_try(p, i, &bomberman_cmds[1], 1, sc_min(0x20, len[0]),
			    0);
	for (u32 k = 0; k < SC_COUNT(bomberman_dist); k++) {
		u32 from = i - bomberman_dist[k];

		len[k + 1] = p->s[i] == p->s[from] ? len[k + 1] + 1 : 0;
		if (len[k + 1])
			sc_plan_try(p, i, &bomberman_cmds[2], 1,
				    sc_min(0x20, len[k + 1]), from);
	}
}

void sc_bomberman_5_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);
	u32 len[7] = { 0 };
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, BOMBERMAN_PAD, 0);
	p.hook = bomberman_hook;
	p.user = len;
	sc_plan_add(&p, bomberman_cmds, SC_COUNT(bomberman_cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		u32 k = 0;

		if (c.tag == RAW) {
			sc_w8(&o, c.len - 1);
			sc_wn(&o, p.s + c.at, c.len);
		} else if (c.tag == INC) {
			sc_w8(&o, 0x20 | (c.len - 1));
		} else {
			while (bomberman_dist[k] != c.dist)
				k++;
			sc_w8(&o, (k + 2) << 5 | (c.len - 1));
		}
	}
	sc_offer(j, &o);
}

/* ================================================================== */
/* Rayearth */
/* ================================================================== */

/*
 * Length on 6 bits, 0x3f = continued on one byte. The distance field (2 + 8
 * bits) is distance + 0x100; 0x3ff = continued on one byte.
 */
void sc_rayearth_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 1, 0);

	sc_expect16(j, sc_u16(&in));
	while (sc_more(j)) {
		u32 b = sc_u8(&in), n = b & 0x3f, v;

		if (n == 0x3f)
			n += sc_u8(&in);
		if (b < 0x40) {
			sc_raw(&in, n + 1);
		} else {
			v = (b >> 6) << 8;
			v |= sc_u8(&in);
			sc_copy(j, v == 0x3ff ? sc_u8(&in) + 0x2ff : v - 0x100,
				n + 3);
		}
	}
	sc_done(&in);
}

void sc_rayearth_encode(struct sc_job *j)
{
	static const struct sc_cmd cmds[] = {
		SC_BYTES(RAW, 1, 0x3f, 1, 1),
		SC_BYTES(RAW, 0x40, 0xff, 2, 1),
		SC_COPIES(COPY, 3, 0x41, 2, 0x2fe),
		SC_COPIES(COPY, 0x42, 0xff, 3, 0x2fe),
		SC_COPIES(COPY, 3, 0x41, 3, 0x3fe),
		SC_COPIES(COPY, 0x42, 0xff, 4, 0x3fe),
	};
	struct sc_out o = sc_new(j, 3, 0);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_simple(&p, j, 0, cmds, SC_COUNT(cmds));
	while (sc_plan_next(&p, &c)) {
		u32 n = c.len - (c.tag == RAW ? 1 : 3),
		    v = sc_min(c.dist + 0x100, 0x3ff);

		sc_w8(&o, (c.tag == RAW ? 0 : v >> 8 << 6) | sc_min(n, 0x3f));
		if (n >= 0x3f)
			sc_w8(&o, n - 0x3f);
		if (c.tag == RAW) {
			sc_wn(&o, p.s + c.at, c.len);
		} else {
			sc_w8(&o, v);
			if (v == 0x3ff)
				sc_w8(&o, c.dist - 0x2ff);
		}
	}
	sc_set16(o.p + 1, j->n);
	sc_offer(j, &o);
}

/* ================================================================== */
/* Final Fantasy USA */
/* ================================================================== */

/*
 * Each byte: number of literals (4 low bits), then length - 2 of the copy. The
 * literals are apart, after the final zero byte.
 */
void sc_ffusa_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0),
		     bytes = sc_open(j, sc_u16(&in) + 2, 0);
	u32 b;

	while ((b = sc_u8(&in)) != 0) {
		sc_raw(&bytes, b & 15);
		if (b >> 4)
			sc_copy(j, sc_u8(&in) + 1, (b >> 4) + 2);
	}
	sc_done(&in);
	sc_done(&bytes);
}

void sc_ffusa_encode(struct sc_job *j)
{
	enum { NO_BYTES = RAW + 100, NO_COPY };
	static const struct sc_cmd cmds[] = {
		{ .tag = RAW,
		  .src = SC_LITERAL,
		  .to = 1,
		  .min = 1,
		  .max = 15,
		  .cost = 1,
		  .per = 1 },
		{ .tag = NO_BYTES, .src = SC_NOTHING, .to = 1, .cost = 1 },
		{ .tag = COPY,
		  .src = SC_COPY,
		  .from = 1,
		  .min = 3,
		  .max = 0x11,
		  .cost = 1,
		  .dist = 0x100 },
		{ .tag = NO_COPY, .src = SC_NOTHING, .from = 1 },
	};
	struct sc_out o = sc_new(j, 2, 0), bytes = sc_new(j, 0, 0);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.states = 2;
	sc_plan_add(&p, cmds, SC_COUNT(cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		if (c.from == 0) {
			sc_w8(&o, c.len);
			sc_wn(&bytes, p.s + c.at, c.len);
		} else if (c.tag == COPY) {
			o.p[o.n - 1] |= (u8)((c.len - 2) << 4);
			sc_w8(&o, c.dist - 1);
		}
	}
	sc_w8(&o, 0);
	sc_set_size16(j, o.p, o.n - 2);
	sc_append(&o, &bytes);
	sc_offer(j, &o);
}

/* ================================================================== */
/* Formats with a table of frequent values */
/* ================================================================== */

/*
 * Without knowing the commands in advance, there is no telling which values to
 * put in the table. So we start with a large list of candidates, reduced at
 * each new try to those that were used the most.
 */
struct candidates {
	u16 *value; /* by decreasing usefulness */
	u32 n;
	u32 *score; /* by value */
	u16 *index; /* rank + 1, 0 = absent */
};

/*
 * Stored in order of appearance: for equal scores, pairs that are neighbors in
 * the source will be kept together, which avoids splitting sequences of
 * literals.
 */
static struct candidates word_candidates(struct sc_job *j)
{
	struct candidates w = { sc_alloc(j, 0x20000), 0, sc_alloc(j, 0x40000),
				sc_alloc(j, 0x20000) };

	for (u32 i = 0; i + 1 < j->n; i++)
		if (w.score[sc_pair(j->src + i)]++ == 0)
			w.value[w.n++] = sc_pair(j->src + i);
	for (u32 v = 0; v < 0x10000; v++)
		if (w.score[v] == 0)
			w.value[w.n++] = (u16)v;
	return w;
}

/* Keeps the n best ones, and resets the scores to zero. */
static void keep_best(struct candidates *w, u32 n)
{
	for (u32 i = 0; i < w->n; i++)
		w->index[w->value[i]] = 0;
	for (u32 i = 0; i < n; i++) {
		u32 best = i;

		for (u32 k = i + 1; k < w->n; k++)
			if (w->score[w->value[k]] > w->score[w->value[best]])
				best = k;
		u16 v = w->value[best];

		for (; best > i; best--)
			w->value[best] = w->value[best - 1];
		w->value[i] = v;
		if (w->score[v] == 0) /* the rest was never used */
			break;
	}
	w->n = n;
	for (u32 i = 0; i < n; i++)
		w->index[w->value[i]] = (u16)(i + 1);
	memset(w->score, 0, 0x10000 * sizeof(*w->score));
}

/* The two most frequent bytes according to count[]. */
static void two_best(const u32 *count, u8 *best)
{
	for (u32 k = 0; k < 2; k++) {
		u32 b = k == 1 && best[0] == 0;

		for (u32 v = 0; v < 256; v++)
			if (count[v] > count[b] && (k == 0 || v != best[0]))
				b = v;
		best[k] = (u8)b;
	}
}

/* ------------------------- Super Donkey Kong ----------------------- */

/*
 * 00 = end, otherwise 6 bits of length (0 = 256), or number of one of the 64
 * pairs of the table.
 */
void sc_donkey_kong_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0x80, 0);
	u32 b;

	while ((b = sc_u8(&in)) != 0) {
		u32 n = b & 0x3f;

		if (b >= 0xc0) {
			sc_put(j, j->src[2 * n]);
			sc_put(j, j->src[2 * n + 1]);
			continue;
		}
		if (n == 0)
			n = 0x100;
		if (b < 0x40) {
			sc_raw(&in, n);
		} else if (b < 0x80) {
			sc_put_run(j, sc_u8(&in), n);
		} else {
			u32 at = sc_u16(&in);

			if (at >= j->size)
				sc_fail(j);
			sc_copy(j, j->size - at, n);
		}
	}
	sc_done(&in);
}

static const struct sc_cmd donkey_cmds[] = {
	SC_BYTES(RAW, 1, 0x3f, 1, 1),
	SC_RUNS(RUN, 1, 0x3f, 2),
	SC_RUNS(RUN, 0x100, 0x100, 2),
	SC_COPIES(COPY, 1, 0x3f, 3, 0xffff),
	SC_COPIES(COPY, 0x100, 0x100, 3, 0xffff),
	SC_HOOKED(COMMON, 2, 2, 1),
};

static void donkey_hook(struct sc_plan *p, u32 i, void *user)
{
	const struct candidates *w = user;

	if (i + 1 < p->n && w->index[sc_pair(p->s + i)])
		sc_plan_try(p, i, &donkey_cmds[SC_COUNT(donkey_cmds) - 1], 2, 2,
			    0);
}

void sc_donkey_kong_encode(struct sc_job *j)
{
	static const u16 sizes[] = { 2048, 512, 256, 128, 96, 80, 72, 68, 64 };
	struct sc_out o = sc_new(j, 0x80, 0);
	struct candidates w = word_candidates(j);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = donkey_hook;
	p.hook_last = 1;
	p.user = &w;
	sc_plan_add(&p, donkey_cmds, SC_COUNT(donkey_cmds));
	for (u32 pass = 0; pass < SC_COUNT(sizes); pass++) {
		keep_best(&w, sizes[pass]);
		sc_plan_solve(&p);
		while (sc_plan_next(&p, &c))
			if (c.tag == COMMON)
				w.score[sc_pair(p.s + c.at)]++;
	}
	sc_plan_rewind(&p);
	while (sc_plan_next(&p, &c)) {
		u32 n = c.len & 0x3f;

		switch (c.tag) {
		case RAW:
			sc_w8(&o, n);
			sc_wn(&o, p.s + c.at, n);
			break;
		case RUN:
			sc_w8(&o, 0x40 + n);
			sc_w8(&o, p.s[c.at]);
			break;
		case COPY:
			sc_w8(&o, 0x80 + n);
			sc_w16(&o, c.src);
			break;
		default:
			sc_w8(&o, 0xc0 + w.index[sc_pair(p.s + c.at)] - 1u);
			break;
		}
	}
	for (u32 k = 0; k < 64; k++)
		sc_set16(o.p + 2 * k, w.value[k]);
	sc_w8(&o, 0);
	sc_offer(j, &o);
}

/* ---------------------- Rareware (Donkey Kong 2 and 3) ------------- */

/*
 * The unit is the half-byte, high bits first. 39-byte header: two bytes for the
 * runs (at 1), two single bytes (3), seventeen pairs (5).
 */
#define RARE_HEADER 0x27u
#define RARE_RUN 1u
#define RARE_BYTE 3u
#define RARE_WORD 5u
#define RARE_FAR 0x103u

/* One or two bytes, read as is or taken from the header. */
static void rare_bytes(struct sc_job *j, struct sc_in *in, u32 op)
{
	u32 v;

	if (op <= 2) {
		while (op-- > 0)
			sc_put(j, sc_bits(in, 8));
	} else if (op == 7 || op == 8) {
		sc_put(j, j->src[RARE_BYTE + op - 7]);
	} else {
		v = RARE_WORD + 2 * (op == 6 ? 0 : sc_bits(in, 4) + 1);
		sc_put(j, j->src[v]);
		sc_put(j, j->src[v + 1]);
	}
}

/* Commands 9 to 14. */
static void rare_copy(struct sc_job *j, struct sc_in *in, u32 op)
{
	u32 n = 0;

	if (op >= 10 && op <= 12)
		n = sc_bits(in, 4) + 3;
	switch (op) {
	case 9:
		sc_copy(j, sc_bits(in, 4) + 2, 2);
		break;
	case 10:
		sc_copy(j, sc_bits(in, 8) + n, n);
		break;
	case 11:
		sc_copy(j, sc_bits(in, 12) + RARE_FAR, n);
		break;
	case 12:
		sc_copy(j, sc_bits(in, 16), n);
		break;
	default: /* 13 and 14: last byte, or last two */
		sc_copy(j, op - 12, op - 12);
		break;
	}
}

void sc_rareware_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, RARE_HEADER, SC_MSB8);

	for (;;) {
		u32 op = sc_bits(&in, 4), n;

		if (op == 0) {
			n = sc_bits(&in, 4);
			if (n == 0)
				break;
			while (n-- > 0)
				sc_put(j, sc_bits(&in, 8));
		} else if (op == 3) {
			n = sc_bits(&in, 4) + 3;
			sc_put_run(j, sc_bits(&in, 8), n);
		} else if (op == 4 || op == 5) {
			sc_put_run(j, j->src[RARE_RUN + op - 4],
				   sc_bits(&in, 4) + 3);
		} else if (op >= 9 && op <= 14) {
			rare_copy(j, &in, op);
		} else {
			rare_bytes(j, &in, op);
		}
	}
	sc_done(&in);
}

/* The tags are the operation codes. */
enum {
	RARE_COPY_2 = 9,
	RARE_COPY_8,
	RARE_COPY_12,
	RARE_COPY_16,
	RARE_AGAIN,
	RARE_AGAIN_2,
	RARE_WORDS
};

#define RARE_OP(op, how, lo, hi, base, by) \
	{ .tag = op, .src = how, .min = lo, .max = hi, .cost = base, .per = by }
static const struct sc_cmd rare_cmds[16] = {
	RARE_OP(0, SC_LITERAL, 3, 15, 2, 2),
	RARE_OP(1, SC_LITERAL, 1, 1, 3, 0),
	RARE_OP(2, SC_LITERAL, 2, 2, 5, 0),
	RARE_OP(3, SC_RUN, 3, 18, 4, 0),
	RARE_OP(4, SC_BY_HOOK, 3, 18, 2, 0),
	RARE_OP(5, SC_BY_HOOK, 3, 18, 2, 0),
	RARE_OP(6, SC_BY_HOOK, 2, 2, 1, 0),
	RARE_OP(7, SC_BY_HOOK, 1, 1, 1, 0),
	RARE_OP(8, SC_BY_HOOK, 1, 1, 1, 0),
	RARE_OP(9, SC_BY_HOOK, 2, 2, 2, 0),
	RARE_OP(10, SC_BY_HOOK, 3, 18, 4, 0),
	RARE_OP(11, SC_BY_HOOK, 3, 18, 5, 0),
	SC_COPIES(12, 3, 18, 6, 0xffff),
	RARE_OP(13, SC_BY_HOOK, 1, 1, 1, 0),
	RARE_OP(14, SC_BY_HOOK, 2, 2, 1, 0),
	RARE_OP(15, SC_BY_HOOK, 2, 2, 2, 0),
};

struct rare {
	struct candidates words;
	u8 run[2], byte[2];
	u32 length; /* current run */
};

/*
 * Copies whose distance is bounded on both sides: the origins are walked from
 * the closest to the farthest.
 */
static void rare_copies(struct sc_plan *p, u32 i)
{
	u32 near = 2, far = 2; /* lengths already tried */

	for (u32 k = sc_plan_previous(p, i); k != SC_NIL;
	     k = sc_plan_previous(p, k)) {
		u32 dist = i - k, len;

		if (dist >= RARE_FAR + 0x1000 || far == 18)
			break;
		if (dist < RARE_FAR && near == 18)
			continue;
		len = sc_min(18, sc_plan_common(p, i, k));
		/* Length <= distance <= length + 255. */
		if (dist <= 18 + 0xff && sc_min(len, dist) > near) {
			near = sc_min(len, dist);
			sc_plan_try(p, i, &rare_cmds[RARE_COPY_8],
				    dist > 3 + 0xff ? dist - 0xff : 3, near, k);
		}
		if (dist >= RARE_FAR && len > far) {
			far = len;
			sc_plan_try(p, i, &rare_cmds[RARE_COPY_12], 3, len, k);
		}
	}
}

static void rare_hook(struct sc_plan *p, u32 i, void *user)
{
	struct rare *r = user;
	const u8 *s = p->s + i;
	u32 word;

	r->length = i + 1 < p->n && s[0] == s[1] ? r->length + 1 : 1;
	for (u32 k = 0; k < 2; k++) {
		if (*s == r->run[k])
			sc_plan_try(p, i, &rare_cmds[4 + k], 3,
				    sc_min(18, r->length), 0);
		if (*s == r->byte[k])
			sc_plan_try(p, i, &rare_cmds[7 + k], 1, 1, 0);
	}
	if (i >= 1 && s[0] == s[-1])
		sc_plan_try(p, i, &rare_cmds[RARE_AGAIN], 1, 1, 0);
	if (i + 1 < p->n) {
		word = sc_pair(s);
		if (i >= 2 && sc_pair(s - 2) == word)
			sc_plan_try(p, i, &rare_cmds[RARE_AGAIN_2], 2, 2, 0);
		for (u32 dist = 2; dist <= sc_min(i, 0x11); dist++)
			if (sc_pair(s - dist) == word) {
				sc_plan_try(p, i, &rare_cmds[RARE_COPY_2], 2, 2,
					    i - dist);
				break;
			}
		if (r->words.index[word])
			sc_plan_try(p, i,
				    &rare_cmds[r->words.index[word] == 1 ?
						       6 :
						       RARE_WORDS],
				    2, 2, 0);
	}
	rare_copies(p, i);
}

static void rare_write(struct sc_out *o, const struct rare *r,
		       const struct sc_plan *p, const struct sc_step *c)
{
	const u8 *s = p->s + c->at;

	sc_wbits(o, c->tag, 4);
	switch (c->tag) {
	case 0:
		sc_wbits(o, c->len, 4);
		/* fallthrough */
	case 1:
	case 2:
		for (u32 k = 0; k < c->len; k++)
			sc_wbits(o, s[k], 8);
		break;
	case 3:
		sc_wbits(o, c->len - 3, 4);
		sc_wbits(o, *s, 8);
		break;
	case 4:
	case 5:
		sc_wbits(o, c->len - 3, 4);
		break;
	case RARE_COPY_2:
		sc_wbits(o, c->dist - 2, 4);
		break;
	case RARE_COPY_8:
		sc_wbits(o, c->len - 3, 4);
		sc_wbits(o, c->dist - c->len, 8);
		break;
	case RARE_COPY_12:
		sc_wbits(o, c->len - 3, 4);
		sc_wbits(o, c->dist - RARE_FAR, 12);
		break;
	case RARE_COPY_16:
		sc_wbits(o, c->len - 3, 4);
		sc_wbits(o, c->dist, 16);
		break;
	case RARE_WORDS:
		sc_wbits(o, r->words.index[sc_pair(s)] - 2u, 4);
		break;
	default:
		break;
	}
}

void sc_rareware_encode(struct sc_job *j)
{
	static const u16 sizes[] = { 1024, 512, 256, 128, 96, 64,
				     48,   32,	25,  20,  17 };
	struct sc_out o = sc_new(j, RARE_HEADER, SC_MSB8);
	u32 bytes[256] = { 0 }, runs[256] = { 0 };
	struct sc_plan p;
	struct sc_step c;
	struct rare r;

	memset(&r, 0, sizeof(r));
	for (u32 i = 0, n; i < j->n; i += n) {
		u32 b = j->src[i];

		for (n = 1; i + n < j->n && j->src[i + n] == b; n++)
			;
		bytes[b] += n;
		runs[b] += n >= 3;
	}
	two_best(bytes, r.byte);
	two_best(runs, r.run);
	r.words = word_candidates(j);

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = rare_hook;
	p.hook_last = 1;
	p.user = &r;
	sc_plan_add(&p, rare_cmds, SC_COUNT(rare_cmds));
	for (u32 pass = 0; pass < SC_COUNT(sizes); pass++) {
		keep_best(&r.words, sizes[pass]);
		sc_plan_solve(&p);
		while (sc_plan_next(&p, &c))
			if (c.tag == 6 || c.tag == RARE_WORDS)
				r.words.score[sc_pair(p.s + c.at)] +=
					c.tag == 6 ? 1 : 2;
	}
	sc_plan_rewind(&p);
	while (sc_plan_next(&p, &c))
		rare_write(&o, &r, &p, &c);
	sc_wbits(&o, 0, 8);
	memcpy(o.p + RARE_RUN, r.run, 2);
	memcpy(o.p + RARE_BYTE, r.byte, 2);
	for (u32 k = 0; k < 17; k++)
		sc_set16(o.p + RARE_WORD + 2 * k, r.words.value[k]);
	sc_offer(j, &o);
}

/* ------------------------- Hebereke no Popoon ---------------------- */

/* Header: size, 14 distances - 1, 15 lengths (0 = 256). */
#define POPOON_HEADER 0x21u
#define POPOON_DIST 4u
#define POPOON_DISTS 14u
#define POPOON_LEN 0x12u
#define POPOON_LENS 15u

static u32 popoon_length(u32 b)
{
	return b ? b : 0x100;
}

void sc_heberekes_popoon_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	sc_expect(j, sc_u32(&in));
	in = sc_open(j, POPOON_HEADER, 0);
	while (sc_more(j)) {
		u32 b = sc_u8(&in), k = b >> 4, n = b & 15, dist;

		if (k == 14) {
			sc_raw(&in,
			       n == 15 ? popoon_length(sc_u8(&in)) : n + 1);
			continue;
		}
		dist = k < 14 ? j->src[POPOON_DIST + k] : sc_u8(&in);
		sc_copy(j, dist + 1,
			popoon_length(n < 15 ? j->src[POPOON_LEN + n] :
					       sc_u8(&in)));
	}
	sc_done(&in);
}

struct popoon {
	u8 len[0x101], dist[0x101]; /* still in the tables? */
	u32 length[0x101]; /* current copy, by distance */
	u32 max_len, max_dist; /* largest values present */
};

enum { P_RAW, P_RAW_LONG, P_FREE, P_LEN, P_DIST, P_BOTH };
static const struct sc_cmd popoon_cmds[] = {
	SC_BYTES(P_RAW, 1, 0x0f, 1, 1),
	SC_BYTES(P_RAW_LONG, 0x10, 0x100, 2, 1),
	SC_COPIES(P_FREE, 3, 0x100, 3, 0x100),
	SC_HOOKED(P_LEN, 1, 0x100, 2),
	SC_HOOKED(P_DIST, 1, 0x100, 2),
	SC_HOOKED(P_BOTH, 1, 0x100, 1),
};

static void popoon_hook(struct sc_plan *p, u32 i, void *user)
{
	struct popoon *t = user;
	u32 src = 0, any = sc_plan_longest(p, i, 0x100, &src), best = 0,
	    from = 0;

	for (u32 d = 1; d <= sc_min(i, 0x100); d++) {
		t->length[d] = p->s[i] == p->s[i - d] ? t->length[d] + 1 : 0;
		if (t->dist[d] && t->length[d] > best) {
			best = t->length[d];
			from = i - d;
		}
	}
	if (best >= 2)
		sc_plan_try(p, i, &popoon_cmds[P_DIST], 2, sc_min(best, 0x100),
			    from);
	any = sc_min(any, 0x100);
	if (any > t->max_len)
		t->max_len = any;
	if (any && i - src > t->max_dist)
		t->max_dist = i - src;
	for (u32 n = 1; n <= any; n++)
		if (t->len[n])
			sc_plan_relax(p, i,
				      &popoon_cmds[n <= best ? P_BOTH : P_LEN],
				      n, n <= best ? 1 : 2,
				      n <= best ? from : src);
}

/* Keeps only the n most used values; score[0] is ignored. */
static void popoon_keep(u8 *used, const u32 *score, u32 n)
{
	u8 kept[0x101] = { 0 };

	for (; n > 0; n--) {
		u32 best = 0;

		for (u32 v = 1; v <= 0x100; v++)
			if (used[v] && !kept[v] &&
			    (!best || score[v] > score[best]))
				best = v;
		if (!best)
			break;
		kept[best] = 1;
	}
	memcpy(used, kept, sizeof(kept));
}

/*
 * Size of the table at the next try: from all the values present down to its
 * final size.
 */
static u32 popoon_size(u32 final, u32 present, u32 coeff)
{
	return present <= final ? final :
				  final + (present - final) * coeff / 256;
}

static u32 popoon_rank(const u8 *used, u32 v)
{
	u32 k = 0;

	while (--v > 0)
		k += used[v];
	return k;
}

/* Narrows the tables to the values that are used; coeff: see popoon_size. */
static void popoon_shrink(struct sc_plan *p, struct popoon *t, u32 coeff)
{
	u32 lens[0x101] = { 0 }, dists[0x101] = { 0 };
	struct sc_step c;

	while (sc_plan_next(p, &c)) {
		if (c.tag == P_LEN || c.tag == P_BOTH)
			lens[c.len]++;
		if (c.tag == P_DIST || c.tag == P_BOTH)
			dists[c.dist]++;
	}
	popoon_keep(t->len, lens, popoon_size(POPOON_LENS, t->max_len, coeff));
	popoon_keep(t->dist, dists,
		    popoon_size(POPOON_DISTS, t->max_dist, coeff));
}

static void popoon_write(struct sc_out *o, const struct sc_plan *p,
			 const struct sc_step *c)
{
	const struct popoon *t = p->user;
	u32 k = 15, n = 15; /* 15: not in the table */

	if (c->tag == P_RAW || c->tag == P_RAW_LONG) {
		sc_w8(o, c->tag == P_RAW ? 0xe0 | (c->len - 1) : 0xef);
		if (c->tag == P_RAW_LONG)
			sc_w8(o, c->len);
		sc_wn(o, p->s + c->at, c->len);
		return;
	}
	if (c->tag == P_DIST || c->tag == P_BOTH)
		k = popoon_rank(t->dist, c->dist);
	if (c->tag == P_LEN || c->tag == P_BOTH)
		n = popoon_rank(t->len, c->len);
	sc_w8(o, k << 4 | n);
	if (k == 15)
		sc_w8(o, c->dist - 1);
	if (n == 15)
		sc_w8(o, c->len);
}

void sc_heberekes_popoon_encode(struct sc_job *j)
{
	static const u16 coeffs[] = { 64, 32, 16, 8, 4, 2, 0 };
	struct sc_out o = sc_new(j, POPOON_HEADER, 0);
	struct popoon *t = sc_alloc(j, sizeof(*t));
	struct sc_plan p;

	memset(t->len, 1, sizeof(t->len));
	memset(t->dist, 1, sizeof(t->dist));
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = popoon_hook;
	p.hook_last = 1;
	p.user = t;
	sc_plan_add(&p, popoon_cmds, SC_COUNT(popoon_cmds));
	sc_plan_solve(&p);
	for (u32 pass = 0; pass < SC_COUNT(coeffs); pass++) {
		popoon_shrink(&p, t, coeffs[pass]);
		memset(t->length, 0, sizeof(t->length));
		sc_plan_solve(&p);
	}
	sc_plan_write(&p, &o, popoon_write);
	sc_set32(o.p, j->n);
	for (u32 v = 1, k = 0, n = 0; v <= 0x100; v++) {
		if (t->dist[v])
			o.p[POPOON_DIST + k++] = (u8)(v - 1);
		if (t->len[v])
			o.p[POPOON_LEN + n++] = (u8)v;
	}
	sc_offer(j, &o);
}
