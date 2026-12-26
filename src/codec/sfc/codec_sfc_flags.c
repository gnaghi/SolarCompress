/*
 * codec_sfc_flags.c - formats where one bit tells the literal byte from the
 * command, which is itself written on a whole number of bytes. The costs of the
 * sc_cmd tables are in bits.
 */
#include <string.h>

#include "codec/sfc_formats.h"

enum {
	RAW,
	RAW_LONG,
	RUN,
	RUN_LONG,
	COPY,
	COPY_LONG,
	COPY_NEAR,
	COPY_AT,
	COPY_AT_LONG,
	COMMON
};

#define ONE_BYTE SC_BYTES(RAW, 1, 1, 9, 0)

static void write_byte(struct sc_out *o, u32 flag, u32 b)
{
	sc_wbit(o, flag);
	sc_w8(o, b);
}

/* ------------------ Mujintou Monogatari, CB Chara Wars ------------- */

void sc_mujintou_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 1, SC_MSB8);

	sc_expect16(j, sc_u16(&in));
	while (sc_more(j)) {
		if (!sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
		} else {
			u32 v = sc_u16(&in), n = v & 15;

			sc_copy(j, v >> 4, (n < 15 ? n : sc_u8(&in) + 15) + 3);
		}
	}
	sc_done(&in);
}

void sc_mujintou_encode(struct sc_job *j)
{
	static const struct sc_cmd cmds[] = {
		ONE_BYTE,
		SC_COPIES(COPY, 3, 17, 17, 0xfff),
		SC_COPIES(COPY_LONG, 18, 0x111, 25, 0xfff),
	};
	struct sc_out o = sc_new(j, 3, SC_MSB8);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_simple(&p, j, 0, cmds, SC_COUNT(cmds));
	while (sc_plan_next(&p, &c)) {
		if (c.tag == RAW) {
			write_byte(&o, 0, p.s[c.at]);
			continue;
		}
		sc_wbit(&o, 1);
		sc_w16(&o, c.dist << 4 | sc_min(c.len - 3, 15));
		if (c.tag == COPY_LONG)
			sc_w8(&o, c.len - 18);
	}
	o.p[0] = 0x0c;
	sc_set16(o.p + 1, j->n);
	sc_offer(j, &o);
}

/*
 * The header gives the minimum length (7 bits), and bit 7 the existence of long
 * copies.
 */
void sc_cb_chara_wars_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_LSB8);
	u32 head = sc_u8(&in), min = head & 0x7f;

	sc_expect16(j, sc_u16(&in));
	while (sc_more(j)) {
		if (sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
		} else {
			u32 v = sc_u16(&in), n = v >> 12;

			if (n == 15 && head & 0x80)
				n += sc_u8(&in);
			sc_copy(j, (v & 0xfff) + 1, n + min);
		}
	}
	sc_done(&in);
}

void sc_cb_chara_wars_encode(struct sc_job *j)
{
	static const u8 mins[] = { 2, 3, 4, 5, 6, 7, 8, 16, 32, 64, 127 };
	static const struct sc_cmd raw = ONE_BYTE;
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	for (u32 k = 0; k < 2 * SC_COUNT(mins); k++) {
		u32 more = k >= SC_COUNT(mins), min = mins[k % SC_COUNT(mins)];
		struct sc_cmd copy = {
			.tag = COPY, .src = SC_COPY, .cost = 17, .dist = 0x1000
		};
		struct sc_out o = sc_new(j, 3, SC_LSB8);

		sc_plan_clear(&p);
		sc_plan_add(&p, &raw, 1);
		copy.min = min;
		copy.max = min + 15 - more;
		sc_plan_add(&p, &copy, 1);
		if (more) {
			copy.tag = COPY_LONG;
			copy.min = min + 15;
			copy.max = min + 15 + 0xff;
			copy.cost = 25;
			sc_plan_add(&p, &copy, 1);
		}
		sc_plan_solve(&p);
		while (sc_plan_next(&p, &c)) {
			if (c.tag == RAW) {
				write_byte(&o, 1, p.s[c.at]);
				continue;
			}
			sc_wbit(&o, 0);
			sc_w16(&o,
			       sc_min(c.len - min, 15) << 12 | (c.dist - 1));
			if (c.tag == COPY_LONG)
				sc_w8(&o, c.len - min - 15);
		}
		o.p[0] = (u8)(more << 7 | min);
		sc_set16(o.p + 1, j->n);
		sc_offer(j, &o);
	}
}

/* --------------------------- Asuka Kenzan 1 ------------------------ */

/*
 * A byte < 0x80 does without a flag: the flag follows the byte instead of
 * preceding it.
 */
void sc_asuka_1_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_LSB8 | SC_PRE);

	if (sc_u8(&in) != 0x34)
		sc_fail(j);
	sc_expect(j, sc_u32(&in));
	sc_in_ready(&in);
	while (sc_more(j)) {
		u32 b = sc_u8(&in), c;

		if (b < 0x80 || !sc_bit(&in)) {
			sc_put(j, b);
		} else if (!sc_bit(&in)) {
			c = sc_u8(&in);
			sc_copy(j, 0x1000 - (b << 4 | c >> 4), (c & 15) + 3);
		} else {
			c = sc_u8(&in);
			sc_copy(j, 0x10000 - (b << 8 | c), sc_u8(&in) + 4);
		}
	}
	sc_in_trim(&in);
	sc_done(&in);
}

enum { LOW_BYTE = COMMON, HIGH_BYTE };
static const struct sc_cmd asuka_cmds[] = {
	SC_HOOKED(LOW_BYTE, 1, 1, 8),
	SC_HOOKED(HIGH_BYTE, 1, 1, 9),
	SC_COPIES(COPY, 3, 0x12, 18, 0x800),
	SC_COPIES(COPY_LONG, 4, 0x103, 26, 0x8000),
};

static void asuka_hook(struct sc_plan *p, u32 i, void *user)
{
	(void)user;
	sc_plan_try(p, i, &asuka_cmds[p->s[i] >> 7], 1, 1, 0);
}

static void asuka_1_write(struct sc_out *o, const struct sc_plan *p,
			  const struct sc_step *c)
{
	u32 v;

	switch (c->tag) {
	case LOW_BYTE:
		sc_w8(o, p->s[c->at]);
		break;
	case HIGH_BYTE:
		sc_w8(o, p->s[c->at]);
		sc_wbit(o, 0);
		break;
	case COPY:
		v = 0x1000 - c->dist;
		sc_w8(o, v >> 4);
		sc_wbits(o, 2, 2);
		sc_w8(o, v << 4 | (c->len - 3));
		break;
	default:
		v = 0x10000 - c->dist;
		sc_w8(o, v >> 8);
		sc_wbits(o, 3, 2);
		sc_w8(o, v);
		sc_w8(o, c->len - 4);
		break;
	}
}

void sc_asuka_1_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 5, SC_LSB8 | SC_PRE);
	struct sc_plan p;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = asuka_hook;
	sc_plan_add(&p, asuka_cmds, SC_COUNT(asuka_cmds));
	sc_plan_solve(&p);
	sc_out_ready(&o);
	sc_plan_write(&p, &o, asuka_1_write);
	sc_out_trim(&o);
	o.p[0] = 0x34;
	sc_set32(o.p + 1, j->n);
	sc_offer(j, &o);
}

/* ---------- Super Robot Wars, Tactics Ogre 2, Tenchi Souzou -------- */

struct robot_wars {
	/* header bytes, and first bytes that are always raw */
	u32 header, skipped;
	u32 max; /* maximum length */
};

const struct robot_wars sc_robot_wars = { 0, 0, 0x100 };
const struct robot_wars sc_tactics_ogre_2 = { 0, 0, 0x108 };
const struct robot_wars sc_tenchi_souzou = { 3, 1, 0x100 };

void sc_robot_wars_decode(struct sc_job *j)
{
	const struct robot_wars *f = j->param;
	struct sc_in in = sc_open(j, f->header, SC_MSB8);

	sc_raw(&in, f->skipped);
	for (;;) {
		u32 v, n;

		if (sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
		} else if (!sc_bit(&in)) {
			n = sc_bits(&in, 2);
			sc_copy(j, 0x100 - sc_u8(&in), n + 2);
		} else {
			v = sc_u16b(&in);
			n = v & 7;
			if (n == 0) {
				n = sc_u8(&in);
				if (n == 0)
					break;
				n += f->max - 0xff - 2;
			}
			sc_copy(j, 0x2000 - (v >> 3), n + 2);
		}
	}
	sc_done(&in);
}

void sc_robot_wars_encode(struct sc_job *j)
{
	const struct robot_wars *f = j->param;
	struct sc_cmd cmds[] = {
		ONE_BYTE,
		SC_COPIES(COPY_NEAR, 2, 5, 12, 0x100),
		SC_COPIES(COPY, 3, 9, 18, 0x2000),
		{ .tag = COPY_LONG,
		  .src = SC_COPY,
		  .min = 10,
		  .cost = 26,
		  .dist = 0x2000 },
	};
	struct sc_out o = sc_new(j, f->header, SC_MSB8);
	struct sc_plan p;
	struct sc_step c;

	cmds[3].max = f->max;
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.start = f->skipped;
	sc_plan_add(&p, cmds, SC_COUNT(cmds));
	sc_plan_solve(&p);
	sc_wn(&o, p.s, f->skipped);
	while (sc_plan_next(&p, &c)) {
		switch (c.tag) {
		case RAW:
			write_byte(&o, 1, p.s[c.at]);
			break;
		case COPY_NEAR:
			sc_wbits(&o, c.len - 2, 4);
			sc_w8(&o, 0x100 - c.dist);
			break;
		case COPY:
			sc_wbits(&o, 1, 2);
			sc_w16b(&o, (0x2000 - c.dist) << 3 | (c.len - 2));
			break;
		default:
			sc_wbits(&o, 1, 2);
			sc_w16b(&o, (0x2000 - c.dist) << 3);
			sc_w8(&o, c.len - (f->max - 0xff));
			break;
		}
	}
	sc_wbits(&o, 1, 2);
	sc_w24b(&o, 0);
	if (f->header)
		sc_set16(o.p + 1, j->n);
	sc_offer(j, &o);
}

/* -------------------------- Tales of Phantasia --------------------- */

/* Type 0x80: raw data; 0x81: copies; 0x83: copies and runs. */
#define TALES_HEADER 9u

void sc_tales_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_LSB8);
	u32 type = sc_u8(&in);

	if (type != 0x80 && type != 0x81 && type != 0x83)
		sc_fail(j);
	sc_u32(&in);
	sc_expect(j, sc_u32(&in));
	if (type == 0x80)
		sc_raw(&in, j->limit);
	while (sc_more(j)) {
		u32 v, n;

		if (sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
			continue;
		}
		v = sc_u16(&in);
		n = v >> 12;
		if (type == 0x81 || n < 15)
			sc_copy(j, v & 0xfff, n + 3);
		else if (v >> 8 & 15)
			sc_put_run(j, v & 0xff, (v >> 8 & 15) + 3);
		else
			sc_put_run(j, sc_u8(&in), (v & 0xff) + 0x13);
	}
	sc_done(&in);
}

static void tales_write(struct sc_out *o, const struct sc_plan *p,
			const struct sc_step *c)
{
	u32 b = p->s[c->at];

	sc_wbit(o, c->tag == RAW);
	switch (c->tag) {
	case RAW:
		sc_w8(o, b);
		break;
	case COPY:
		sc_w16(o, (c->len - 3) << 12 | c->dist);
		break;
	case RUN:
		sc_w16(o, 0xf000 | (c->len - 3) << 8 | b);
		break;
	default:
		sc_w16(o, 0xf000 | (c->len - 0x13));
		sc_w8(o, b);
		break;
	}
}

static void tales_offer(struct sc_job *j, struct sc_out *o, u32 type)
{
	o->p[0] = (u8)type;
	sc_set32(o->p + 1, o->n - TALES_HEADER);
	sc_set32(o->p + 5, j->n);
	sc_offer(j, o);
}

void sc_tales_encode(struct sc_job *j)
{
	/* type 0x81: the first and the last; 0x83: the first four */
	static const struct sc_cmd cmds[] = {
		ONE_BYTE,
		SC_COPIES(COPY, 3, 0x11, 17, 0xfff),
		SC_RUNS(RUN, 4, 0x12, 17),
		SC_RUNS(RUN_LONG, 0x13, 0x112, 25),
		SC_COPIES(COPY, 3, 0x12, 17, 0xfff),
	};
	struct sc_out raw = sc_new(j, TALES_HEADER, 0);
	struct sc_plan p;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	for (u32 type = 0x81; type <= 0x83; type += 2) {
		struct sc_out o = sc_new(j, TALES_HEADER, SC_LSB8);

		sc_plan_clear(&p);
		sc_plan_add(&p, cmds, type == 0x81 ? 1 : 4);
		if (type == 0x81)
			sc_plan_add(&p, &cmds[4], 1);
		sc_plan_solve(&p);
		sc_plan_write(&p, &o, tales_write);
		tales_offer(j, &o, type);
	}
	sc_wn(&raw, j->src, j->n);
	tales_offer(j, &raw, 0x80);
}

/* -------------------------- SD Gundam G-Next ----------------------- */

/*
 * 4 KB ring buffer, odd lengths. Size - 1; bit 15: compressed data.
 */
#define GNEXT_PAD 0x22u

void sc_gnext_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_LSB8);
	u32 size = sc_u16(&in);

	sc_expect(j, (size & 0x7fff) + 1);
	j->fill = 0;
	if (!(size & 0x8000))
		sc_raw(&in, j->limit);
	while (sc_more(j)) {
		if (sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
		} else {
			u32 v = sc_u16(&in), dist = (j->size - v) & 0xfff;

			sc_copy(j, dist ? dist : 0x1000, (v >> 12) * 2 + 3);
		}
	}
	sc_done(&in);
}

void sc_gnext_encode(struct sc_job *j)
{
	static const struct sc_cmd cmds[] = {
		ONE_BYTE,
		{ .tag = COPY,
		  .src = SC_COPY,
		  .step = 2,
		  .min = 3,
		  .max = 0x21,
		  .cost = 17,
		  .dist = 0x1000 },
	};
	struct sc_out o = sc_new(j, 2, SC_LSB8), raw = sc_new(j, 2, 0);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_simple(&p, j, GNEXT_PAD, cmds, SC_COUNT(cmds));
	while (sc_plan_next(&p, &c)) {
		if (c.tag == RAW) {
			write_byte(&o, 1, p.s[c.at]);
		} else {
			sc_wbit(&o, 0);
			sc_w16(&o, (c.len - 3) / 2 << 12 |
					   ((c.src - GNEXT_PAD) & 0xfff));
		}
	}
	sc_wn(&raw, j->src, j->n);
	sc_set16(raw.p, j->n - 1);
	sc_offer(j, &raw);
	sc_set16(o.p, (j->n - 1) | 0x8000);
	sc_offer(j, &o);
}

/* --------------------------- Front Mission 2 ----------------------- */

/* The header gives the number of commands. */
void sc_front_mission_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_LSB8);

	for (u32 count = sc_u16(&in); count > 0; count--) {
		u32 b;

		if (!sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
			continue;
		}
		b = sc_u8(&in);
		if (b & 1)
			sc_copy(j, (b >> 4) << 8 | sc_u8(&in), (b & 14) + 4);
		else
			sc_copy(j, 1, (b >> 1) + 3);
	}
	sc_done(&in);
}

void sc_front_mission_encode(struct sc_job *j)
{
	static const struct sc_cmd cmds[] = {
		ONE_BYTE,
		SC_COPIES(RUN, 3, 0x82, 9, 1),
		{ .tag = COPY,
		  .src = SC_COPY2,
		  .step = 2,
		  .min = 4,
		  .max = 0x12,
		  .cost = 17,
		  .dist = 0xfff },
	};
	struct sc_out o = sc_new(j, 2, SC_LSB8);
	struct sc_plan p;
	struct sc_step c;
	u32 count = 0;

	sc_plan_simple(&p, j, 0, cmds, SC_COUNT(cmds));
	for (; sc_plan_next(&p, &c); count++) {
		sc_wbit(&o, c.tag != RAW);
		switch (c.tag) {
		case RAW:
			sc_w8(&o, p.s[c.at]);
			break;
		case RUN:
			sc_w8(&o, (c.len - 3) << 1);
			break;
		default:
			sc_w8(&o, (c.dist >> 8) << 4 | (c.len - 4) | 1);
			sc_w8(&o, c.dist);
			break;
		}
	}
	if (count >= 0x10000)
		sc_fail(j);
	sc_set16(o.p, count);
	sc_offer(j, &o);
}

/* ------------------------------ Flintstones ------------------------ */

/* Two of the commands choose their distance from a table. */
#define FLINT_NEAR 16u
#define FLINT_ALL 32u
static const u16 flint_near[FLINT_NEAR] = { 0x001, 0x002, 0x003, 0x004,
					    0x006, 0x008, 0x00c, 0x010,
					    0x018, 0x020, 0x030, 0x040,
					    0x060, 0x080, 0x0c0, 0x100 };
static const u16 flint_all[FLINT_ALL] = {
	0x0001, 0x0002, 0x0003, 0x0004, 0x0006, 0x0008, 0x000c, 0x0010,
	0x0018, 0x0020, 0x0030, 0x0040, 0x0060, 0x0080, 0x00a0, 0x00c0,
	0x00e0, 0x0100, 0x0140, 0x0180, 0x0200, 0x0300, 0x0400, 0x0600,
	0x0800, 0x0c00, 0x1000, 0x1800, 0x2000, 0x2800, 0x3000, 0x4000
};

void sc_flintstones_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);

	if (sc_u8(&in) != 0x9a)
		sc_fail(j);
	sc_u16(&in); /* size: the end marker is enough */
	for (;;) {
		u32 b, v, n;

		if (!sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
			continue;
		}
		b = sc_u8(&in);
		if (b < 0xc0) {
			sc_copy(j, (b & 0x3f) + 1, (b >> 6) + 2);
			continue;
		}
		if (b >= 0xf0 && b < 0xf8) {
			sc_copy(j, flint_near[sc_bits(&in, 4)], (b & 7) + 5);
			continue;
		}
		v = (b & 7) << 1 | sc_bit(&in);
		v = v << 8 | sc_u8(&in);
		if (b < 0xf0) {
			sc_copy(j, v + 1, (b >> 3 & 7) + 3);
		} else if (b < 0xfc) {
			sc_copy(j, flint_all[v >> 6 & 31], (v & 0x3f) + 9);
		} else {
			if (v == 0xfff)
				break;
			n = (v >> 5 & 0x3f) + 4;
			v = (v & 0x1f) << 1 | sc_bit(&in);
			v = v << 8 | sc_u8(&in);
			sc_copy(j, v + 1, n);
		}
	}
	sc_done(&in);
}

static const struct sc_cmd flint_cmds[] = {
	ONE_BYTE,
	SC_COPIES(COPY_NEAR, 2, 4, 9, 0x40),
	SC_COPIES(COPY, 3, 8, 18, 0x1000),
	SC_HOOKED(COPY_AT, 5, 12, 13),
	SC_HOOKED(COPY_AT_LONG, 9, 0x48, 18),
	/* The longest and farthest one would be mistaken for the end. */
	SC_COPIES(COPY_LONG, 4, 0x43, 27, 0x3e00),
	SC_COPIES(COPY_LONG, 4, 0x42, 27, 0x4000),
};

/* user: lengths of the current copies, by distance of flint_all. */
static void flint_hook(struct sc_plan *p, u32 i, void *user)
{
	u32 *len = user, near = 0, near_at = 0, all = 0, all_at = 0;

	for (u32 k = 0; k < FLINT_ALL; k++) {
		const u32 dist = flint_all[k];

		if (dist > i)
			break;
		len[k] = p->s[i] == p->s[i - dist] ? len[k] + 1 : 0;
		if (len[k] > all) {
			all = len[k];
			all_at = i - dist;
		}
		if (len[k] > near)
			for (u32 h = 0; h < FLINT_NEAR; h++)
				if (flint_near[h] == dist) {
					near = len[k];
					near_at = i - dist;
				}
	}
	if (near >= 5)
		sc_plan_try(p, i, &flint_cmds[3], 5, sc_min(near, 12), near_at);
	if (all >= 9)
		sc_plan_try(p, i, &flint_cmds[4], 9, sc_min(all, 0x48), all_at);
}

static u32 flint_index(const u16 *t, u32 dist)
{
	u32 k = 0;

	while (t[k] != dist)
		k++;
	return k;
}

static void flintstones_write(struct sc_out *o, const struct sc_plan *p,
			      const struct sc_step *c)
{
	u32 d = c->dist - 1, k;

	sc_wbit(o, c->tag != RAW);
	switch (c->tag) {
	case RAW:
		sc_w8(o, p->s[c->at]);
		break;
	case COPY_NEAR:
		sc_w8(o, (c->len - 2) << 6 | d);
		break;
	case COPY:
		sc_w8(o, 0xc0 | (c->len - 3) << 3 | d >> 9);
		write_byte(o, d >> 8, d);
		break;
	case COPY_AT:
		sc_w8(o, 0xf0 | (c->len - 5));
		sc_wbits(o, flint_index(flint_near, c->dist), 4);
		break;
	case COPY_AT_LONG:
		k = flint_index(flint_all, c->dist);
		sc_w8(o, 0xf8 | k >> 3);
		write_byte(o, k >> 2, (k & 3) << 6 | (c->len - 9));
		break;
	default:
		k = c->len - 4;
		sc_w8(o, 0xfc | k >> 4);
		write_byte(o, k >> 3, (k & 7) << 5 | d >> 9);
		write_byte(o, d >> 8, d);
		break;
	}
}

void sc_flintstones_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 3, SC_MSB8);
	u32 len[FLINT_ALL] = { 0 };
	struct sc_plan p;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = flint_hook;
	p.user = len;
	sc_plan_add(&p, flint_cmds, SC_COUNT(flint_cmds));
	sc_plan_solve(&p);
	sc_plan_write(&p, &o, flintstones_write);
	write_byte(&o, 1, 0xff);
	write_byte(&o, 1, 0xff);
	o.p[0] = 0x9a;
	sc_set16(o.p + 1, j->n);
	sc_offer(j, &o);
}

/* ------------------------------- Lennus II ------------------------- */

#define LENNUS_PAD 0x800u
#define LENNUS_HEADER 8u
static const u8 lennus_len[16] = { 3,  4,  5,  6,  7,  8,  9,  10,
				   11, 12, 14, 16, 24, 32, 64, 128 };

void sc_lennus_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);
	u32 type = sc_u16(&in);

	if (type != 0x5059 && type != 0x5159)
		sc_fail(j);
	sc_expect(j, sc_u24(&in));
	sc_u24(&in);
	j->fill = 0;
	while (sc_more(j)) {
		u32 v, dist;

		if (!sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
		} else if (type == 0x5059) {
			v = sc_u16(&in);
			dist = v >> 4;
			sc_copy(j, dist ? dist : 0x1000, lennus_len[v & 15]);
		} else {
			v = sc_u8(&in);
			if (v & 0x80) {
				dist = v & 0x7f;
				sc_copy(j, dist ? dist : 0x800, 2);
			} else {
				v = v << 8 | sc_u8(&in);
				dist = v >> 4;
				sc_copy(j, dist ? dist : 0x800,
					lennus_len[v & 15]);
			}
		}
	}
	sc_done(&in);
}

static const struct sc_cmd lennus_far = SC_HOOKED(COPY_NEAR, 2, 2, 9);

static void lennus_hook(struct sc_plan *p, u32 i, void *user)
{
	(void)user;
	if (i + 1 < p->n && sc_pair(p->s + i) == sc_pair(p->s + i - 0x800))
		sc_plan_try(p, i, &lennus_far, 2, 2, i - 0x800);
}

static void lennus_write(struct sc_out *o, const struct sc_plan *p,
			 const struct sc_step *c)
{
	const int near = p->hook != NULL;
	u32 k = 0;

	if (c->tag == RAW) {
		write_byte(o, 0, p->s[c->at]);
		return;
	}
	sc_wbit(o, 1);
	if (c->tag == COPY_NEAR) {
		sc_w8(o, 0x80 | (c->dist & 0x7f));
		return;
	}
	while (lennus_len[k] != c->len)
		k++;
	if (near)
		sc_w16b(o, (c->dist & 0x7ff) << 4 | k);
	else
		sc_w16(o, (c->dist & 0xfff) << 4 | k);
}

static void lennus_commands(struct sc_plan *p, int near)
{
	static const struct sc_cmd cmds[] = {
		ONE_BYTE,
		SC_COPIES(COPY_NEAR, 2, 2, 9, 0x7f),
	};

	sc_plan_clear(p);
	sc_plan_add(p, cmds, near ? 2 : 1);
	if (near) {
		sc_plan_add(p, &lennus_far, 1);
		p->hook = lennus_hook;
	}
	for (u32 k = 0; k < 16; k++) {
		struct sc_cmd copy = SC_COPIES(COPY, lennus_len[k],
					       lennus_len[k], 17,
					       near ? 0x800 : 0x1000);

		sc_plan_add(p, &copy, 1);
	}
}

void sc_lennus_encode(struct sc_job *j)
{
	struct sc_plan p;

	sc_plan_init(&p, j, j->src, j->n, LENNUS_PAD, 0);
	for (int near = 0; near < 2; near++) { /* types 0x5059 and 0x5159 */
		struct sc_out o = sc_new(j, LENNUS_HEADER, SC_MSB8);

		lennus_commands(&p, near);
		sc_plan_solve(&p);
		sc_plan_write(&p, &o, lennus_write);
		sc_set16(o.p, near ? 0x5159 : 0x5059);
		sc_set16(o.p + 2, j->n);
		o.p[4] = (u8)(j->n >> 16);
		sc_set16(o.p + 5, o.n - LENNUS_HEADER);
		o.p[7] = (u8)((o.n - LENNUS_HEADER) >> 16);
		sc_offer(j, &o);
	}
}

/* ----------------------------- Kamen Rider SD ---------------------- */

/*
 * Table of repeated bytes: the first two are repeated 2 to 9 times, the others
 * 2 times. A header 0x20 or 0x40 refers to one of the tables of the game.
 */
#define RIDER_TABLE 17u
static const u8 rider_tables[2][RIDER_TABLE] = {
	{ 0x00, 0xff, 0x80, 0xc0, 0xe0, 0xf0, 0xf8, 0xfc, 0xfe, 0x7f, 0x3f,
	  0x1f, 0x0f, 0x07, 0x03, 0x01, 0x18 },
	{ 0x9e, 0xc9, 0x92, 0xcb, 0xb9, 0xb0, 0xbc, 0xaf, 0xbb, 0xa8, 0xa6,
	  0xa4, 0xb5, 0xad, 0xb7, 0xca, 0xa9 }
};

void sc_kamen_rider_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);
	u32 head = sc_u8(&in);
	u8 table[0x20] = { 0 };

	if (head == 0x20 || head == 0x40)
		memcpy(table, rider_tables[head / 0x20 - 1], RIDER_TABLE);
	else if (head > RIDER_TABLE)
		sc_fail(j);
	else
		for (u32 k = 0; k < head; k++)
			table[k] = (u8)sc_u8(&in);
	for (;;) {
		u32 b;

		if (!sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
			continue;
		}
		b = sc_u8(&in);
		if (b < 0xa0) {
			sc_copy(j, (b & 0x1f) + 1, (b >> 5) + 2);
		} else if (b < 0xb0) {
			sc_put_run(j, table[b >> 3 & 1], (b & 7) + 2);
		} else if (b == 0xbf) {
			break;
		} else if (b < 0xc0) {
			sc_put_run(j, table[2 + (b & 15)], 2);
		} else {
			sc_copy(j, ((b & 15) << 8 | sc_u8(&in)) + 1,
				(b >> 4 & 3) + 3);
		}
	}
	sc_done(&in);
}

struct rider {
	u8 table[0x100];
	u32 n, longs; /* longs: values repeatable more than twice */
	u32 length; /* current run */
};

enum { RIDER_NEAR, RIDER_FAR, RIDER_RAW, RIDER_LONG, RIDER_TWICE };
static const struct sc_cmd rider_cmds[] = {
	SC_BYTES(RIDER_RAW, 1, 1, 9, 0),
	SC_COPIES(RIDER_NEAR, 2, 6, 9, 0x20),
	SC_COPIES(RIDER_FAR, 3, 6, 17, 0x1000),
	SC_HOOKED(RIDER_LONG, 2, 9, 9),
	SC_HOOKED(RIDER_TWICE, 2, 2, 9),
};

static u32 rider_index(const struct rider *r, u32 v)
{
	u32 k = 0;

	while (k < r->n && r->table[k] != v)
		k++;
	return k;
}

static void rider_hook(struct sc_plan *p, u32 i, void *user)
{
	struct rider *r = user;
	u32 k;

	r->length = i + 1 < p->n && p->s[i] == p->s[i + 1] ? r->length + 1 : 1;
	if (r->length < 2)
		return;
	k = rider_index(r, p->s[i]);
	if (k < r->longs)
		sc_plan_try(p, i, &rider_cmds[3], 2, sc_min(9, r->length), 0);
	else if (k < r->n)
		sc_plan_try(p, i, &rider_cmds[4], 2, 2, 0);
}

/* Rebuilds the table with the most useful values. */
static void rider_pick(struct rider *r, const u32 *gain, u32 longs, u32 n)
{
	u8 used[0x100] = { 0 };

	for (r->n = 0; r->n < n; r->n++) {
		u32 best = 0x100;

		for (u32 v = 0; v < 0x100; v++)
			if (gain[v] && !used[v] &&
			    (best == 0x100 || gain[v] > gain[best]))
				best = v;
		if (best == 0x100)
			break;
		used[best] = 1;
		r->table[r->n] = (u8)best;
	}
	r->longs = sc_min(longs, r->n);
}

static void rider_solve(struct sc_plan *p, u32 *gain)
{
	struct sc_step c;

	sc_plan_solve(p);
	memset(gain, 0, 0x100 * sizeof(*gain));
	while (sc_plan_next(p, &c))
		if (c.tag == RIDER_LONG || c.tag == RIDER_TWICE)
			gain[p->s[c.at]] += c.len - 1;
	sc_plan_rewind(p);
}

static void rider_write(struct sc_job *j, struct sc_plan *p,
			const struct rider *r, u32 head)
{
	struct sc_out o = sc_new(j, 1, SC_MSB8);
	struct sc_step c;

	o.p[0] = (u8)(head ? head : r->n);
	if (!head)
		sc_wn(&o, r->table, r->n);
	while (sc_plan_next(p, &c)) {
		u32 b = p->s[c.at];

		sc_wbit(&o, c.tag != RIDER_RAW);
		switch (c.tag) {
		case RIDER_RAW:
			sc_w8(&o, b);
			break;
		case RIDER_NEAR:
			sc_w8(&o, (c.len - 2) << 5 | (c.dist - 1));
			break;
		case RIDER_LONG:
			sc_w8(&o, 0xa0 | rider_index(r, b) << 3 | (c.len - 2));
			break;
		case RIDER_TWICE:
			sc_w8(&o, 0xb0 | (rider_index(r, b) - 2));
			break;
		default:
			sc_w16b(&o, 0xc000 | (c.len - 3) << 12 | (c.dist - 1));
			break;
		}
	}
	write_byte(&o, 1, 0xbf);
	sc_offer(j, &o);
}

void sc_kamen_rider_encode(struct sc_job *j)
{
	static const u8 coeffs[] = { 128, 64, 32, 16, 8, 0, 0 };
	u32 gain[0x100] = { 0 }, present;
	struct rider r;
	struct sc_plan p;

	memset(&r, 0, sizeof(r));
	for (u32 i = 1; i < j->n; i++)
		gain[j->src[i]] += j->src[i] == j->src[i - 1];
	rider_pick(&r, gain, 0x100, 0x100);
	present = r.n;
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = rider_hook;
	p.hook_last = 1;
	p.user = &r;
	sc_plan_add(&p, rider_cmds, SC_COUNT(rider_cmds));
	/*
	 * From all the values, always repeatable 9 times, to the final table.
	 */
	for (u32 k = 0; k < SC_COUNT(coeffs); k++) {
		u32 size = present <= RIDER_TABLE ?
				   present :
				   RIDER_TABLE + (present - RIDER_TABLE) *
							 coeffs[k] / 256;
		rider_solve(&p, gain);
		rider_pick(&r, gain,
			   size <= 2 ? size : 2 + (size - 2) / RIDER_TABLE,
			   size);
	}
	rider_solve(&p, gain);
	rider_write(j, &p, &r, 0);
	for (u32 k = 0; k < 2; k++) {
		memcpy(r.table, rider_tables[k], RIDER_TABLE);
		r.n = RIDER_TABLE;
		r.longs = 2;
		rider_solve(&p, gain);
		rider_write(j, &p, &r, 0x20 * (k + 1));
	}
}

/* ------------------------- Knights of the Round -------------------- */

/*
 * Two streams. The number of zeros before a 1 gives the type: byte, copy, one
 * of the four bytes of the header, near copy (followed by 3 bits), and without
 * any 1, sequence of bytes.
 */
#define KNIGHTS_PAD 0x12u
static const u8 knights_bits[4] = { 3, 5, 6, 7 }; /* bytes of the header */

void sc_knights_decode(struct sc_job *j)
{
	struct sc_in flags = sc_open(j, 0, SC_LSB8),
		     bytes = sc_open(j, sc_u16(&flags) + 2, 0);
	u32 common[4], dist, v;

	sc_expect(j, sc_u16(&bytes));
	for (u32 k = 0; k < 4; k++)
		common[k] = sc_u8(&bytes);
	j->fill = 0x20;
	while (sc_more(j)) {
		u32 zeros = 0;

		while (zeros < 7 && !sc_bit(&flags))
			zeros++;
		switch (zeros) {
		case 0:
			sc_put(j, sc_u8(&bytes));
			break;
		case 1:
			v = sc_u16(&bytes);
			dist = (j->size - KNIGHTS_PAD -
				(v >> 12 << 8 | (v & 0xff))) &
			       0xfff;
			sc_copy(j, dist ? dist : 0x1000, (v >> 8 & 15) + 3);
			break;
		case 3:
			v = sc_bits(&flags, 3);
			sc_copy(j, 0x100 - sc_u8(&bytes), v + 2);
			break;
		case 7:
			sc_raw(&bytes, sc_u8(&bytes) + 0x10);
			break;
		default:
			sc_put(j, common[zeros == 2 ? 0 : zeros - 3]);
			break;
		}
	}
	sc_done(&flags);
	sc_done(&bytes);
}

/*
 * Frequent bytes: the first ones are final, with their true cost; the next ones
 * are candidates, at the average cost.
 */
struct knights {
	u8 value[32];
	u32 n, fixed;
	struct sc_cmd cmd[4 + 1];
};

static void knights_hook(struct sc_plan *p, u32 i, void *user)
{
	const struct knights *t = user;

	for (u32 k = 0; k < t->n; k++)
		if (t->value[k] == p->s[i])
			sc_plan_try(p, i, &t->cmd[sc_min(k, t->fixed)], 1, 1,
				    0);
}

/* Sorts value[from ..] by count, and keeps only n of them in all. */
static void knights_keep(struct knights *t, const u32 *count, u32 from, u32 n)
{
	for (u32 i = from; i < n; i++) {
		u32 best = i;

		for (u32 k = i + 1; k < t->n; k++)
			if (count[t->value[k]] > count[t->value[best]])
				best = k;
		u8 v = t->value[best];

		t->value[best] = t->value[i];
		t->value[i] = v;
	}
	t->n = n;
}

static const struct sc_cmd knights_cmds[] = {
	ONE_BYTE,
	SC_BYTES(RAW_LONG, 0x10, 0x10f, 15, 8),
	SC_COPIES(COPY_NEAR, 2, 9, 15, 0x100),
	SC_COPIES(COPY, 3, 0x12, 18, 0x1000),
	SC_HOOKED(COMMON, 1, 1, 6),
};

/* The 32 most frequent bytes of the source, and their costs. */
static void knights_init(struct knights *t, const u8 *src, u32 n)
{
	u32 count[0x100] = { 0 };
	u8 all[0x100];

	memset(t, 0, sizeof(*t));
	for (u32 k = 0; k < 5; k++) {
		t->cmd[k] = knights_cmds[4];
		if (k < 4)
			t->cmd[k].cost = knights_bits[k];
	}
	for (u32 i = 0; i < n; i++)
		count[src[i]]++;
	for (u32 v = 0; v < 0x100; v++)
		all[v] = (u8)v;
	for (t->n = 0; t->n < 32; t->n++) {
		u32 best = 0;

		for (u32 v = 1; v < 0x100u - t->n; v++)
			if (count[all[v]] > count[all[best]])
				best = v;
		t->value[t->n] = all[best];
		all[best] = all[0xff - t->n];
	}
}

/* Solves the plan while gradually reducing the table to four bytes. */
static void knights_solve(struct sc_plan *p, struct knights *t)
{
	static const u8 sizes[] = { 16, 12, 8, 4 };
	struct sc_step c;

	sc_plan_solve(p);
	while (t->fixed < SC_COUNT(sizes)) {
		u32 count[0x100] = { 0 };

		while (sc_plan_next(p, &c))
			if (c.tag == COMMON)
				count[p->s[c.at]]++;
		knights_keep(t, count, t->fixed, sizes[t->fixed]);
		t->fixed++;
		sc_plan_solve(p);
	}
}

/* `o` receives the bits, `bytes` the bytes. */
static void knights_write(struct sc_out *o, struct sc_out *bytes,
			  const struct sc_plan *p, const struct sc_step *c)
{
	const struct knights *t = p->user;
	u32 v, k = 0;

	switch (c->tag) {
	case RAW:
		sc_wbit(o, 1);
		sc_w8(bytes, p->s[c->at]);
		break;
	case RAW_LONG:
		sc_wbits(o, 0, 7);
		sc_w8(bytes, c->len - 0x10);
		sc_wn(bytes, p->s + c->at, c->len);
		break;
	case COPY_NEAR:
		sc_wbits(o, 8 + c->len - 2, 7);
		sc_w8(bytes, 0x100 - c->dist);
		break;
	case COPY:
		v = c->src - 2 * KNIGHTS_PAD;
		sc_wbits(o, 1, 2);
		sc_w16(bytes,
		       (v >> 8 & 15) << 12 | (c->len - 3) << 8 | (v & 0xff));
		break;
	default:
		while (t->value[k] != p->s[c->at])
			k++;
		sc_wbits(o, 1, knights_bits[k]);
		break;
	}
}

void sc_knights_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 2, SC_LSB8), bytes = sc_new(j, 6, 0);
	struct knights t;
	struct sc_plan p;
	struct sc_step c;

	knights_init(&t, j->src, j->n);
	sc_plan_init(&p, j, j->src, j->n, KNIGHTS_PAD, 0x20);
	p.hook = knights_hook;
	p.hook_last = 1;
	p.user = &t;
	sc_plan_add(&p, knights_cmds, SC_COUNT(knights_cmds));
	knights_solve(&p, &t);
	while (sc_plan_next(&p, &c))
		knights_write(&o, &bytes, &p, &c);
	sc_set_size16(j, o.p, o.n - 2);
	sc_set16(bytes.p, j->n);
	memcpy(bytes.p + 2, t.value, 4);
	sc_append(&o, &bytes);
	sc_offer(j, &o);
}

/* ------------------------ Sotsugyou Bangai Hen --------------------- */

/*
 * Like LZ10, without the size: 256-byte ring buffer, full of spaces.
 */
#define BANGAI_PAD 0x11u

void sc_sotsugyou_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);

	sc_expect_format2(j);
	j->fill = 0x20;
	while (sc_more(j)) {
		if (sc_bit(&in)) {
			sc_put(j, sc_bits(&in, 8));
		} else {
			u32 dist = (j->size - BANGAI_PAD - sc_bits(&in, 8)) &
				   0xff;
			sc_copy(j, dist ? dist : 0x100, sc_bits(&in, 4) + 2);
		}
	}
	sc_done(&in);
}

void sc_sotsugyou_encode(struct sc_job *j)
{
	static const struct sc_cmd cmds[] = {
		ONE_BYTE,
		SC_COPIES(COPY, 2, 0x11, 13, 0x100),
	};
	struct sc_out o = sc_new(j, 0, SC_MSB8);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, BANGAI_PAD, 0x20);
	sc_plan_add(&p, cmds, SC_COUNT(cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == RAW) {
			sc_wbits(&o, 0x100 | p.s[c.at], 9);
		} else {
			sc_wbits(&o, (c.src - 2 * BANGAI_PAD) & 0xff, 9);
			sc_wbits(&o, c.len - 2, 4);
		}
	}
	sc_offer(j, &o);
}

/* ------------------ Bahamut Lagoon and Trials of Mana -------------- */

/*
 * Close to LZ13. The block starts with the position of its first "joint": a
 * byte giving the number of remaining flags (0 = end), then the position of the
 * next joint and a byte of flags. Beyond 8, the flags are 0: as many free
 * literals.
 */
struct joints {
	u32 first; /* origin of the position of the first joint */
	u32 near; /* smallest distance of a copy */
	u32 bits; /* size of the distance; the length takes the rest */
	u32 flags; /* maximum number of flags written for a joint */
	int zero; /* a zero byte of flags always means eight literals */
};

const struct joints sc_bahamut = { .first = 2,
				   .near = 0,
				   .bits = 12,
				   .flags = 0x7f,
				   .zero = 0 };
const struct joints sc_trials_chain = { .first = 0,
					.near = 1,
					.bits = 11,
					.flags = 0xff,
					.zero = 1 };

void sc_joints_decode(struct sc_job *j)
{
	const struct joints *f = j->param;
	const u32 mask = (1u << f->bits) - 1;
	struct sc_in in = sc_open(j, 0, 0);
	u32 joint = sc_u16(&in) + f->first, left = 0, flags = 0;

	for (;;) {
		u32 v;

		if (left == 0) {
			left = 8;
			if (in.pos > joint)
				sc_fail(j);
			if (in.pos == joint) {
				left = sc_u8(&in);
				if (left == 0)
					break;
				joint = sc_u16(&in);
			}
			flags = sc_u8(&in);
			if (flags == 0 && f->zero)
				left = 8;
		}
		left--;
		if (flags & 1) {
			v = sc_u16(&in);
			sc_copy(j, (v & mask) + f->near, (v >> f->bits) + 3);
		} else {
			sc_put(j, sc_u8(&in));
		}
		flags >>= 1;
	}
	sc_done(&in);
}

/*
 * States: 0 to 7, flags still free; 8 + k, free literals of a joint made with k
 * free flags. Closing a group before it is full costs a joint, which is also
 * needed at the end of the block.
 */
#define JOINT_COST 3u

/* Possible commands when b flags are free (0: group to open). */
static void joints_commands(struct sc_plan *p, const struct joints *f, u32 b)
{
	const u32 left = (b + 7) & 7, open = b == 0;
	struct sc_cmd raw = SC_BYTES(RAW, 1, 1, 1 + open, 0);
	struct sc_cmd copy = SC_COPIES(COPY, 3, (0xffffu >> f->bits) + 3,
				       2 + open, (1u << f->bits) - 1 + f->near);
	struct sc_cmd more = SC_BYTES(RAW_LONG, 1, f->flags - (8 - left), 0, 1);

	raw.from = (u8)b;
	copy.from = (u8)b;
	raw.to = (u8)left;
	copy.to = (u8)left;
	sc_plan_add(p, &raw, 1);
	sc_plan_add(p, &copy, 1);
	raw.to = 0;
	copy.to = 0;
	raw.cost += JOINT_COST;
	copy.cost += JOINT_COST;
	if (left) { /* joint right after */
		sc_plan_add(p, &raw, 1);
		sc_plan_add(p, &copy, 1);
	}
	copy.to = (u8)(8 + left);
	sc_plan_add(p, &copy, 1);
	more.from = (u8)(8 + left);
	sc_plan_add(p, &more, 1);
}

struct joints_group {
	u32 at; /* byte of flags */
	u32 used; /* bits used */
	u32 joint; /* last joint */
};

/* Inserts a joint before the flags of the group. */
static void joints_insert(struct sc_out *o, const struct joints *f,
			  struct joints_group *g)
{
	sc_w16(o, 0);
	sc_w8(o, 0);
	memmove(o->p + g->at + 3, o->p + g->at, o->n - g->at - 3);
	sc_set16(o->p + g->joint, g->at - (g->joint == 0 ? f->first : 0));
	o->p[g->at] = (u8)g->used;
	g->joint = g->at + 1;
	if (g->used < 8) /* a zero byte is misread by the game */
		o->p[g->at + 3] |= (u8)(0xff << g->used);
}

void sc_joints_encode(struct sc_job *j)
{
	const struct joints *f = j->param;
	struct sc_out o = sc_new(j, 2, 0);
	struct joints_group g = { 0, 0, 0 };
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.states = 16;
	p.ends = 1;
	for (u32 b = 0; b < 8; b++)
		joints_commands(&p, f, b);
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		if (g.used == 0) {
			g.at = o.n;
			sc_w8(&o, 0);
		}
		if (c.tag == COPY) {
			o.p[g.at] |= (u8)(1u << g.used);
			sc_w16(&o, (c.len - 3) << f->bits | (c.dist - f->near));
		} else {
			sc_wn(&o, p.s + c.at, c.len);
		}
		g.used += c.tag == RAW_LONG ? c.len : 1;
		if (c.to != 0)
			continue;
		if (g.used != 8)
			joints_insert(&o, f, &g);
		g.used = 0;
	}
	sc_set16(o.p + g.joint, o.n - (g.joint == 0 ? f->first : 0));
	sc_w8(&o, 0);
	if (o.n >= 0x10000)
		sc_fail(j);
	sc_offer(j, &o);
}
