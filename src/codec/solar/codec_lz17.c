/*
 * codec_lz17.c - LZ17: 16-bit flag words, three forms of copy.
 *   1            literal
 *   0 0 h l + o8 copy of 2 to 5 bytes, distance <= 0x100
 *   0 1 + o13 l3 copy of 3 to 9 bytes, distance <= 0x2000 (l3 = 0: length
 *                on one more byte; 0 = end, 1 = no effect)
 */
#include "codec/solar/solar.h"

/* The next word is read as soon as the sixteenth bit is consumed. */
static u32 next_flag(struct sc_dec *d)
{
	u32 r = d->bits & 1;

	d->bits >>= 1;
	if (--d->nbits == 0) {
		d->bits = sc_dec_u16(d, 0);
		d->nbits = 16;
	}
	return r;
}

void sc_lz17_decode(struct sc_dec *d)
{
	u8 a = 0, b = 0, c = 0;

	d->bits = sc_dec_u16(d, 0);
	d->nbits = 16;
	while (d->run) {
		if (next_flag(d)) {
			u32 n = 1;

			while (d->nbits != 1 && (d->bits & 1))
				n += next_flag(d);
			sc_dec_literal(d, n);
		} else if (!next_flag(d)) {
			u32 len = next_flag(d) << 1;

			len |= next_flag(d);
			sc_dec_u8(d, &a);
			sc_dec_copy(d, d->size - (0x100u - a), len + 2);
		} else {
			u32 len;

			sc_dec_u8(d, &a);
			sc_dec_u8(d, &b);
			len = (b & 7u) + 2;
			if (len == 2) {
				sc_dec_u8(d, &c);
				if (c == 0)
					break;
				if (c == 1)
					continue;
				len = c + 1u;
			}
			sc_dec_copy(
				d, d->size - (0x2000u - (a | (b & 0xf8u) << 5)),
				len);
		}
	}
}

static void put_flag(struct sc_enc *e, u32 bit)
{
	e->flag |= bit << e->nbits;
	if (++e->nbits == 16) {
		sc_enc_put16(e, e->flag, 0);
		sc_enc_block(e, e->pend, e->npend);
		e->flag = 0;
		e->nbits = 0;
		e->npend = 0;
	}
}

enum { LITERAL, NEAR, MID, FAR, FORMS };

/* Copy of 2 to 5 bytes (NEAR), 3 to 9 (MID) or up to 256 (FAR). */
static void put_copy(struct sc_enc *e, u32 form, u32 dist, u32 len)
{
	u32 v = 0x2000 - dist;

	put_flag(e, 0);
	if (form == NEAR) {
		put_flag(e, 0);
		put_flag(e, (len - 2) >> 1 & 1);
		put_flag(e, (len - 2) & 1);
		sc_enc_pend(e, 0x100 - dist);
		return;
	}
	put_flag(e, 1);
	sc_enc_pend(e, v);
	sc_enc_pend(e, (v & 0x1f00) >> 5 | (form == MID ? len - 2 : 0));
	if (form == FAR)
		sc_enc_pend(e, len - 1);
}

static void lz17_end(struct sc_enc *e)
{
	/*
	 * End mark: copy of form "0 1" with l3 = 0, then a zero length.
	 */
	put_flag(e, 0);
	put_flag(e, 1);
	sc_enc_pend(e, 0x00);
	sc_enc_pend(e, 0xf0);
	sc_enc_pend(e, 0x00);
	do
		put_flag(e, 0);
	while (e->nbits != 0);
}

static void lz17_best(struct sc_job *j, struct sc_enc *e, u32 arg)
{
	static const struct sc_cmd cmds[] = {
		SC_BYTES(LITERAL, 1, 1, 9, 0),
		SC_COPIES(NEAR, 2, 5, 12, 0x100),
		SC_COPIES(MID, 3, 9, 18, 0x2000),
		SC_COPIES(FAR, 3, 0x100, 26, 0x2000),
	};
	struct sc_plan p;
	struct sc_step c;

	(void)arg;
	sc_plan_init(&p, j, j->src, j->n, 0, 0);
	sc_plan_add(&p, cmds, SC_COUNT(cmds));
	sc_plan_solve(&p);
	while (sc_plan_next(&p, &c)) {
		if (c.tag == LITERAL) {
			put_flag(e, 1);
			sc_enc_pend(e, p.s[c.at]);
		} else {
			put_copy(e, c.tag, c.dist, c.len);
		}
	}
	lz17_end(e);
}

/* The longest copy of each form; length 0: none. */
struct found {
	u32 len, dist;
};

static void find_copies(struct sc_enc *e, struct found *found)
{
	u32 pos = e->pos, max = sc_min(e->n - pos, 0x100);
	u32 min_pos = pos > 0x2000 ? pos - 0x2000 : 0;

	for (u32 p = sc_enc_first_candidate(e, pos, min_pos);
	     p != SC_NIL && p < pos; p = e->next[p]) {
		u32 len = sc_match(e->src + p, e->src + pos, 2, max),
		    dist = pos - p;

		if (len > found[NEAR].len && dist <= 0x100)
			found[NEAR] = (struct found){ sc_min(len, 5), dist };
		if (len > 2 && len > found[MID].len)
			found[MID] = (struct found){ sc_min(len, 9), dist };
		if (len > 3 && len > found[FAR].len)
			found[FAR] = (struct found){ len, dist };
		if (found[FAR].len == max)
			break;
	}
}

/* Order and thresholds imposed by binary compatibility. */
static u32 choose(const struct found *found)
{
	u32 near = found[NEAR].len, mid = found[MID].len, far = found[FAR].len;

	if (!near && !mid && !far)
		return LITERAL;
	if (mid <= near && far <= near + 1)
		return NEAR;
	return far > mid + 1 ? FAR : MID;
}

void sc_lz17_encode(struct sc_enc *e)
{
	if (e->smallest && e->n >= 2) {
		sc_smallest(e, lz17_best, 0);
		return;
	}
	if (!sc_enc_index(e, 0))
		return;

	while (e->ok && e->pos < e->n) {
		struct found found[FORMS] = { { 0, 0 } };
		u32 form = LITERAL;

		if (e->pos + 2 <= e->n) {
			find_copies(e, found);
			form = choose(found);
		}
		if (form == LITERAL) {
			put_flag(e, 1);
			sc_enc_pend(e, e->src[e->pos++]);
		} else {
			put_copy(e, form, found[form].dist, found[form].len);
			e->pos += found[form].len;
		}
	}
	lz17_end(e);
}
