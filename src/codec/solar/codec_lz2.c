/*
 * codec_lz2.c - LZ1, LZ2 (Super Mario World, Zelda 3...) and LZ20.
 *
 * Command: 3 bits of type, 5 bits of length-1; type 7 introduces a length
 * on 10 bits, and type 6 (LZ20 only) a length on 16 bits.
 *   0 literal, 1 repeated byte, 2 two alternating bytes, 3 increasing bytes,
 *   4..7 copy from a 16-bit absolute address. 0xff ends the block.
 */
#include <stdlib.h>
#include <string.h>

#include "codec/solar/solar.h"

enum { B_COPY = 4 }; /* after the common types */

static void decode(struct sc_dec *d, int long_lengths)
{
	struct sc_operands o = { 0, 0, 0 };

	while (d->run) {
		sc_dec_u8(d, &o.cmd);
		if (o.cmd == SC_CMD_END)
			break;

		u32 type, len = sc_dec_command(d, &o, &type);

		if (type == 6 && o.cmd < 0xe0 && long_lengths) {
			type = o.cmd >> 2 & 7;
			len = sc_dec_u16(d, d->big_endian) + 1;
		}
		if (type <= SC_CMD_INC)
			sc_dec_basic(d, &o, type, len);
		else
			sc_dec_copy(d, sc_dec_u16(d, d->big_endian), len);
	}
}

/*
 * A tile has 16 bytes for its first two bitplanes, then 8 bytes in 3bpp, or 16
 * in 4bpp: the same 8 bytes, each followed by a zero byte (empty fourth
 * bitplane).
 */
#define TILE_3BPP 24u
#define TILE_4BPP 32u
#define FIRST_PLANES 16u

/*
 * 3bpp -> 4bpp tiles, in place and therefore starting from the end. As in the
 * DLL, the result only makes sense if the size is a multiple of 24: a remainder
 * is badly laid out.
 */
static void expand_3bpp(struct sc_dec *d)
{
	u32 from = d->size, to, rest = d->size % TILE_3BPP;

	if (d->size <= FIRST_PLANES)
		return;
	to = d->size / TILE_3BPP * TILE_4BPP + rest + (rest & 0xf);
	if (to > SC_BLOCK_MAX) {
		to = SC_BLOCK_MAX;
		from = SC_BLOCK_MAX / TILE_4BPP * TILE_3BPP;
	}
	d->size = to;
	for (u32 i = to - 1; i >= FIRST_PLANES; i--) {
		if (i & 0x10) /* i is odd: byte of the fourth bitplane */
			d->out[i--] = 0;
		d->out[i] = d->out[--from];
	}
}

void sc_lz2_decode(struct sc_dec *d)
{
	decode(d, 0);
	if (d->fmt2 != 0)
		expand_3bpp(d);
}

void sc_lz20_decode(struct sc_dec *d)
{
	decode(d, 1);
}

static void put_copy(struct sc_enc *e, u32 len, u32 src)
{
	sc_enc_command(e, B_COPY, len);
	sc_enc_put16(e, src, e->big_endian);
}

/* ------------------------------------------------------------------ */
/* Smallest result (SC_SMALLEST), costs in bytes */
/* ------------------------------------------------------------------ */

/* Three forms of length: 5 bits, 10 bits, 16 bits (LZ20). */
#define FORMS(name, source, base, ...)                                    \
	SC_FORMS(name, source, base, __VA_ARGS__),                        \
	{                                                                 \
		.tag = name, .src = source, .min = 0x401, .max = 0x10000, \
		.cost = base + 2, __VA_ARGS__                             \
	}

static const struct sc_cmd best_cmds[] = {
	FORMS(SC_CMD_RAW, SC_LITERAL, 1, .per = 1),
	FORMS(SC_CMD_RUN, SC_RUN, 2, .per = 0),
	FORMS(SC_CMD_INC, SC_INC, 2, .per = 0),
	FORMS(B_COPY, SC_COPY, 3, .dist = 0xffff),
	FORMS(SC_CMD_ALT, SC_BY_HOOK, 3, .per = 0),
};

#define ALT_AT 12

struct best_alt {
	u32 len, forms;
};

static void best_hook(struct sc_plan *p, u32 i, void *user)
{
	struct best_alt *a = user;

	a->len = sc_plan_alternate(p, i, a->len);
	sc_plan_forms(p, i, best_cmds + ALT_AT, a->forms, a->len, 0);
}

static void best_encode(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	/* arg: forms of length allowed */
	struct best_alt alt = { 0, arg };
	struct sc_plan p;
	struct sc_step c;

	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	p.hook = best_hook;
	p.user = &alt;
	for (u32 k = 0; k < SC_COUNT(best_cmds); k++)
		if (k % 3 < alt.forms)
			sc_plan_add(&p, &best_cmds[k], 1);
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == B_COPY)
			put_copy(e, c.len, c.src);
		else
			sc_enc_basic(e, c.tag, c.len, p.s + c.at);
	}
	sc_enc_put(e, SC_CMD_END);
}

static void encode(struct sc_enc *e, u32 longest)
{
	if (e->smallest && e->n >= 2) {
		sc_smallest(e, best_encode, longest > SC_CMD_LONGEST ? 3 : 2);
		return;
	}
	if (!sc_enc_index(e, 0))
		return;

	while (e->ok && e->pos + 3 <= e->n) {
		const u8 *cur = e->src + e->pos;
		u32 max = sc_min(e->n - e->pos, longest), src = 0;
		u32 len = max > 3 ? sc_enc_find(e, e->pos, max, 0, 4, &src) : 0;
		struct sc_fills f = sc_find_fills(cur, max);

		if (!len && !f.run && !f.alt && !f.inc) {
			sc_enc_command_skip(e, longest);
			continue;
		}

		/*
		 * Order and thresholds imposed by binary compatibility. A copy
		 * costs 3 bytes, a run or a ramp 2 (hence the + 1), an
		 * alternation 3.
		 */
		sc_enc_command_literals(e, e->pos, longest);
		if (len > f.run + 1 && len > f.alt && len > f.inc + 1)
			put_copy(e, len, src);
		else
			len = sc_enc_fill(e, &f, cur);
		sc_enc_advance(e, len);
	}
	sc_enc_command_literals(e, e->n, longest);
	sc_enc_put(e, SC_CMD_END);
}

/*
 * 4bpp -> 3bpp: every other byte of the second half of the tiles is removed.
 * Returns the size obtained.
 */
static u32 shrink_4bpp(const u8 *src, u32 n, u8 *packed)
{
	u32 to = FIRST_PLANES;

	memcpy(packed, src, FIRST_PLANES);
	for (u32 i = FIRST_PLANES; i < n; i++) {
		packed[to++] = src[i];
		if (i & 0x10)
			i++;
	}
	return to;
}

void sc_lz2_encode(struct sc_enc *e)
{
	const u8 *original = e->src;
	u8 *packed = NULL;

	/* The DLL compacted the caller's buffer directly. */
	if (e->fmt2 != 0 && e->n > FIRST_PLANES) {
		packed = malloc(e->n);
		if (!packed) {
			e->ok = 0;
			return;
		}
		e->n = shrink_4bpp(original, e->n, packed);
		e->src = packed;
	}
	encode(e, SC_CMD_LONGEST);
	e->src = original;
	free(packed);
}

void sc_lz20_encode(struct sc_enc *e)
{
	encode(e, 0x10000);
}
