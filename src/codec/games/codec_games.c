/*
 * codec_games.c - formats missing from sfc-comp and ProtonNoir, established
 * from the routines of the games (address given for each one).
 */
#include "codec/sfc_formats.h"

/* --------------------- Ardy Lightfoot, levels ($80:F430) ------------ */

/*
 * Decompressed size on 32 bits, number of nodes of the tree, then the tree:
 * left children, right children, and one bit per child (left ones first): 1 =
 * node, 0 = byte. Node 0 is the root. Finally come the codes: 0 = left,
 * 1 = right.
 */
#define ARDY_NODES 256u
#define ARDY_TREE 5u /* position of the tree in the block */

void sc_ardy_huffman_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0), bits;
	u32 n = sc_u32(&in), nodes = sc_u8(&in);
	u8 child[2][ARDY_NODES], inner[2][ARDY_NODES];

	sc_expect(j, n);
	for (u32 side = 0; side < 2; side++)
		for (u32 i = 0; i < nodes; i++)
			child[side][i] = (u8)sc_u8(&in);
	for (u32 side = 0; side < 2; side++) {
		bits = in;
		for (u32 i = 0; i < nodes; i++)
			inner[side][i] = (u8)sc_bit(&bits);
		in.pos += (nodes + 7) / 8;
	}
	while (sc_more(j)) {
		u32 node = 0, side;

		do {
			if (node >= nodes)
				sc_fail(j);
			side = sc_bit(&in);
			n = inner[side][node];
			node = child[side][node];
		} while (n);
		sc_put(j, node);
	}
	sc_done(&in);
}

void sc_ardy_huffman_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, ARDY_TREE, 0);
	u32 freq[256] = { 0 }, nodes = 1, size;
	u8 child[2][ARDY_NODES] = { { 0 } }, inner[2][ARDY_NODES] = { { 0 } };
	struct sc_huff *h = sc_alloc(j, sizeof(*h));

	for (u32 i = 0; i < j->n; i++)
		freq[j->src[i]]++;
	sc_huff_build(j, h, freq, 256, SC_HUFF_BITS);
	for (u32 k = 0; k < h->n; k++) {
		u32 w = h->word[k], node = 0;

		for (u32 bit = h->bits[w]; bit-- > 0;) {
			u32 side = h->code[w] >> bit & 1;

			if (bit == 0) {
				child[side][node] = (u8)w;
			} else if (inner[side][node]) {
				node = child[side][node];
			} else {
				inner[side][node] = 1;
				child[side][node] = (u8)nodes;
				node = nodes++;
			}
		}
	}
	sc_wn(&o, child[0], nodes);
	sc_wn(&o, child[1], nodes);
	size = (nodes + 7) / 8;
	for (u32 side = 0; side < 2; side++)
		for (u32 i = 0; i < size * 8; i++)
			sc_wbit(&o, i < nodes && inner[side][i]);
	for (u32 i = 0; i < j->n; i++)
		sc_huff_write(&o, h, j->src[i]);
	sc_set32(o.p, j->n);
	o.p[4] = (u8)nodes;
	sc_offer(j, &o);
}

/* ----------- Ardy Lightfoot, runs of zeros ($80:FA6D, $80:FAC0) ----- */

/*
 * Size of the block, header included, on 32 bits. A nonzero byte is copied; a
 * zero byte is followed by the number of zeros, 0 meaning 256.
 */
#define ARDY_ZERO_HEADER 4u
#define ARDY_ZERO_RUN 255u /* the game takes 0 as 65536 in one of the cases */

void sc_ardy_zero_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 end = sc_u32(&in);

	if (end <= ARDY_ZERO_HEADER || end > j->n)
		sc_fail(j);
	while (in.pos < end) {
		u32 v = sc_u8(&in), n = 1;

		if (v == 0) {
			n = sc_u8(&in);
			if (n == 0)
				n = 256;
		}
		sc_put_run(j, v, n);
	}
	sc_done(&in);
}

void sc_ardy_zero_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, ARDY_ZERO_HEADER, 0);

	for (u32 i = 0; i < j->n;) {
		u32 n = 1;

		if (j->src[i] == 0) {
			while (n < ARDY_ZERO_RUN && i + n < j->n &&
			       j->src[i + n] == 0)
				n++;
			sc_w8(&o, 0);
			sc_w8(&o, n);
		} else {
			sc_w8(&o, j->src[i]);
		}
		i += n;
	}
	/* the game only reads 16 bits of the size */
	if (o.n > 0xffff)
		sc_fail(j);
	sc_set32(o.p, o.n);
	sc_offer(j, &o);
}

/* --------------------------- Riverse Kids (LZEXT) -------------------- */

/*
 * "LZ", decompressed and compressed (without the header) sizes on 16 bits, then
 * bits, high bit first, mixed with the bytes:
 *   1    one byte as is
 *   00   length - 2 on 2 bits, then 256 - distance on one byte
 *   01   a 16-bit word: length - 2 in the 3 high bits, then
 *        0x2000 - distance; if these 3 bits are zero, length - 2 is in one
 *        more byte, where 0 = end.
 */
#define RIVERSE_HEADER 6u

void sc_riverse_kids_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8 | SC_PRE);
	u32 v, n;

	if (sc_u8(&in) != 'L' || sc_u8(&in) != 'Z')
		sc_fail(j);
	sc_expect(j, sc_u16(&in));
	sc_u16(&in);
	for (;;) {
		if (sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
		} else if (!sc_bit(&in)) {
			n = sc_bits(&in, 2) + 2;
			sc_copy(j, 256 - sc_u8(&in), n);
		} else {
			v = sc_u16(&in);
			n = v >> 13;
			if (n == 0) {
				n = sc_u8(&in);
				if (n == 0)
					break;
			}
			sc_copy(j, 0x2000 - (v & 0x1fff), n + 2);
		}
	}
	sc_done(&in);
}

enum { LITERAL, NEAR, FAR, LONG };

static const struct sc_cmd riverse_kids_cmds[] = {
	SC_BYTES(LITERAL, 1, 1, 9, 0),
	SC_COPIES(NEAR, 2, 5, 12, 0x100),
	SC_COPIES(FAR, 3, 9, 18, 0x2000),
	SC_COPIES(LONG, 10, 257, 26, 0x2000),
};

static void riverse_kids_write(struct sc_out *o, const struct sc_plan *p,
			       const struct sc_step *c)
{
	sc_wbit(o, c->tag == LITERAL);
	if (c->tag == LITERAL) {
		sc_w8(o, p->s[c->at]);
		return;
	}
	sc_wbit(o, c->tag != NEAR);
	if (c->tag == NEAR) {
		sc_wbits(o, c->len - 2, 2);
		sc_w8(o, 256 - c->dist);
		return;
	}
	sc_w16(o,
	       (0x2000 - c->dist) | (c->tag == FAR ? (c->len - 2) << 13 : 0));
	if (c->tag == LONG)
		sc_w8(o, c->len - 2);
}

void sc_riverse_kids_encode(struct sc_job *j)
{
	struct sc_plan p;
	struct sc_out o = sc_new(j, RIVERSE_HEADER, SC_MSB8 | SC_PRE);

	sc_plan_simple(&p, j, 0, riverse_kids_cmds,
		       SC_COUNT(riverse_kids_cmds));
	sc_plan_write(&p, &o, riverse_kids_write);
	sc_wbits(&o, 1, 2);
	sc_w16(&o, 0);
	sc_w8(&o, 0);
	o.p[0] = 'L';
	o.p[1] = 'Z';
	sc_set16(o.p + 2, j->n);
	/* The game skips this size: the overflow has no effect. */
	sc_set16(o.p + 4, o.n - RIVERSE_HEADER);
	sc_offer(j, &o);
}

/* -------------- Dragon Slayer: Eiyuu Densetsu, maps ($80:F1B5) ------- */

/*
 * A sequence of 9-bit values, given here on 16 bits little-endian. The game has
 * two of them per map: tiles, then attributes. At the head, two frequent
 * values, bit 8 in the first byte. Then, for each value: "1" and the number of
 * a frequent one, or "0" and 9 bits (0x1FF = end); a 0 bit repeats it, a 1 bit
 * moves on to the next one.
 */
#define SLAYER_VALUES 0x200u
#define SLAYER_END 0x1ffu
#define SLAYER_HEADER 4u

void sc_dragon_slayer_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 usual[2], v;

	for (u32 k = 0; k < 2; k++) {
		v = sc_u16(&in);
		usual[k] = v >> 8 | (v & 0xff ? 0x100 : 0);
	}
	for (;;) {
		if (sc_bit(&in)) {
			v = usual[sc_bit(&in)];
		} else {
			v = sc_bits(&in, 9);
			if (v == SLAYER_END)
				break;
		}
		do {
			sc_put(j, v & 0xff);
			sc_put(j, v >> 8);
		} while (!sc_bit(&in));
	}
	sc_done(&in);
}

void sc_dragon_slayer_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, SLAYER_HEADER, 0);
	u32 runs[SLAYER_VALUES] = { 0 }, usual[2], last = SC_NIL;

	for (u32 i = 0; i < j->n; i += 2) {
		u32 v = j->src[i] | (u32)j->src[i + 1] << 8;

		if (v >= SLAYER_VALUES)
			sc_fail(j);
		runs[v] += v != last;
		last = v;
	}
	/*
	 * The end mark can only be a value if it is a frequent one.
	 */
	if (runs[SLAYER_END])
		runs[SLAYER_END] = SC_NIL;
	for (u32 k = 0; k < 2; k++) {
		usual[k] = 0;
		for (u32 v = 1; v < SLAYER_VALUES; v++)
			if (runs[v] > runs[usual[k]])
				usual[k] = v;
		runs[usual[k]] = 0;
		sc_set16b(o.p + 2 * k, usual[k]);
	}
	for (u32 i = 0; i < j->n;) {
		u32 v = j->src[i] | (u32)j->src[i + 1] << 8;

		if (v == usual[0] || v == usual[1])
			sc_wbits(&o, 2 | (v != usual[0]), 2);
		else
			sc_wbits(&o, v, 10);
		while ((i += 2) < j->n &&
		       (j->src[i] | (u32)j->src[i + 1] << 8) == v)
			sc_wbit(&o, 0);
		sc_wbit(&o, 1);
	}
	sc_wbits(&o, SLAYER_END, 10);
	sc_offer(j, &o);
}

/* ----------------- Secret of Mana, tiles ($C2:24F1, $C2:255E) -------- */

/*
 * One bit per byte, by groups of eight: 1 = new byte, 0 = the one from two
 * bytes earlier (0 at the start). The game knows the size; no end mark.
 */
void sc_mana_tiles_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	sc_expect_format2(j);
	while (sc_more(j)) {
		if (sc_bit(&in))
			sc_put(j, sc_u8(&in));
		else
			sc_put(j, j->size < 2 ? 0 : j->out[j->size - 2]);
	}
	sc_done(&in);
}

void sc_mana_tiles_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);

	for (u32 i = 0; i < j->n; i++) {
		u32 same = j->src[i] == (i < 2 ? 0 : j->src[i - 2]);

		sc_wbit(&o, !same);
		if (!same)
			sc_w8(&o, j->src[i]);
	}
	sc_offer(j, &o);
}

/* ---------------------- Secret of Mana, maps ($C2:A069) -------------- */

/*
 * 16-bit cells, each one deduced from the previous one (0 at the start) by
 * 2-bit codes:
 *   0  same                 1  low byte + 1               2  low byte - 1
 *   3  then a second code:
 *      0  + 0 to 63         1  - 64 to - 1
 *      2  4 attribute bits (0-7 palette; 8-15 flips and priority),
 *         then - 32 to + 31
 *      3  new cell, 16 bits, high bit first
 * The game knows the size: two layers of 768 cells.
 */
#define MANA_MAP_SIZE 0xc00u

static u32 mana_attributes(u32 v, u32 a)
{
	return a < 8 ? (v & ~0x1c00u) | a << 10 :
		       (v & ~0xe000u) | (a & 7) << 13;
}

void sc_mana_map_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 v = 0;

	sc_expect(j, j->fmt2 ? j->fmt2 : MANA_MAP_SIZE);
	while (sc_more(j)) {
		switch (sc_bits(&in, 2)) {
		case 1:
			v = (v & 0xff00) | ((v + 1) & 0xff);
			break;
		case 2:
			v = (v & 0xff00) | ((v - 1) & 0xff);
			break;
		case 3:
			switch (sc_bits(&in, 2)) {
			case 0:
				v += sc_bits(&in, 6);
				break;
			case 1:
				v += sc_bits(&in, 6) - 0x40;
				break;
			case 2:
				v = mana_attributes(v, sc_bits(&in, 4));
				v += (sc_bits(&in, 6) ^ 0x20) - 0x20;
				break;
			default:
				v = sc_bits(&in, 16);
				break;
			}
			break;
		default:
			break;
		}
		v &= 0xffff;
		sc_put(j, v & 0xff);
		sc_put(j, v >> 8);
	}
	sc_done(&in);
}

void sc_mana_map_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);
	u32 v = 0;

	/*
	 * Each code gives the same cell, so the shortest one is always the
	 * best.
	 */
	for (u32 i = 0; i < j->n; i += 2) {
		u32 w = j->src[i] | (u32)j->src[i + 1] << 8,
		    up = (w - v) & 0xffff, a;

		if (w == v) {
			sc_wbits(&o, 0, 2);
		} else if (w == ((v & 0xff00) | ((v + 1) & 0xff))) {
			sc_wbits(&o, 1, 2);
		} else if (w == ((v & 0xff00) | ((v - 1) & 0xff))) {
			sc_wbits(&o, 2, 2);
		} else if (up < 0x40 || up >= 0xffc0) {
			sc_wbits(&o, up < 0x40 ? 12 : 13, 4);
			sc_wbits(&o, up & 0x3f, 6);
		} else {
			for (a = 0; a < 16; a++) {
				up = (w - mana_attributes(v, a) + 0x20) &
				     0xffff;
				if (up < 0x40)
					break;
			}
			sc_wbits(&o, a < 16 ? 14 : 15, 4);
			if (a < 16)
				sc_wbits(&o, a << 6 | (up ^ 0x20), 10);
			else
				sc_wbits(&o, w, 16);
		}
		v = w;
	}
	sc_offer(j, &o);
}

/* ------------------ Tales of Phantasia, tilemaps ($C9:D974) ---------- */

/*
 * Size in bytes, then the low bytes of the cells by groups of four, according
 * to 2-bit codes gathered at the head:
 *   0  one byte a: a, a + 1, a + 16, a + 17 (a square of 2 x 2 tiles)
 *   1  one byte repeated        2  two bytes a, b: a, a + 1, b, b + 1
 *   3  four bytes
 * Finally come the high bytes: "value, count" runs.
 */
#define TALES_MAP_GROUP 8u /* four cells */
#define TALES_MAP_HEADER 2u
#define TALES_MAP_RUN 0xffu

static u32 tales_map_codes(u32 size)
{
	return (size / TALES_MAP_GROUP + 3) / 4;
}

void sc_tales_map_decode(struct sc_job *j)
{
	struct sc_in codes = sc_open(j, TALES_MAP_HEADER, 0),
		     in = sc_open(j, 0, 0);
	u32 size = sc_u16(&in);

	if (size == 0 || size % TALES_MAP_GROUP)
		sc_fail(j);
	sc_expect(j, size);
	in.pos += tales_map_codes(size);
	while (sc_more(j)) {
		u32 code = sc_bits(&codes, 2), a = sc_u8(&in), v[4];

		v[0] = a;
		v[1] = code == 3 ? sc_u8(&in) : a + (code != 1);
		v[2] = code >= 2 ? sc_u8(&in) : a + (code == 0 ? 16 : 0);
		v[3] = code == 3 ? sc_u8(&in) : v[2] + (code != 1);
		for (u32 k = 0; k < 4; k++) {
			sc_put(j, v[k] & 0xff);
			sc_put(j, 0);
		}
	}
	for (u32 i = 1; i < size;) {
		u32 v = sc_u8(&in), n = sc_u8(&in);

		if (n == 0 || 2 * n > size - i + 1)
			sc_fail(j);
		for (; n > 0; n--, i += 2)
			if (i < j->size)
				j->out[i] = (u8)v;
	}
	sc_done(&in);
}

void sc_tales_map_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, TALES_MAP_HEADER, 0), low = sc_new(j, 0, 0);

	for (u32 i = 0; i < j->n; i += TALES_MAP_GROUP) {
		const u8 *p = j->src + i;
		u8 a = p[0], b = p[2], c = p[4], d = p[6],
		   pairs = b == (u8)(a + 1) && d == (u8)(c + 1);
		u32 code = a == b && a == c && a == d ? 1 :
			   !pairs		      ? 3 :
			   c == (u8)(a + 16)	      ? 0 :
							2;

		sc_wbits(&o, code, 2);
		sc_w8(&low, a);
		if (code == 3)
			sc_w8(&low, b);
		if (code >= 2)
			sc_w8(&low, c);
		if (code == 3)
			sc_w8(&low, d);
	}
	sc_append(&o, &low);
	for (u32 i = 1, n; i < j->n; i += 2 * n) {
		for (n = 1; n < TALES_MAP_RUN && i + 2 * n < j->n &&
			    j->src[i + 2 * n] == j->src[i];
		     n++)
			;
		sc_w8(&o, j->src[i]);
		sc_w8(&o, n);
	}
	sc_set16(o.p, j->n);
	sc_offer(j, &o);
}

/* ------------------- Trials of Mana, sprites ($C2:397E) -------------- */

/*
 * 16-bit header: number of 4bpp tiles (bits 0 to 9), planes present (bits 13
 * and 14), and bit 15 if the encoding of Secret of Mana applies, to the present
 * bytes only. The missing planes are filled with 0, or with 0xFF according to
 * Format2: bit 0 for plane 2, bit 1 for plane 3 (the game thus chooses the
 * high half of the palette).
 */
#define SPRITE_TILES 0x3ffu
#define SPRITE_PACKED 0x8000u
#define SPRITE_SHIFT 13
#define SPRITE_2BPP 2u
#define SPRITE_3BPP 3u

/*
 * Is byte i of a tile missing? Planes 2 and 3 alternate in the second half.
 */
static int sprite_missing(u32 planes, u32 i)
{
	return (i & 16) &&
	       (planes == SPRITE_2BPP || (planes == SPRITE_3BPP && (i & 1)));
}

static u32 sprite_fill(const struct sc_job *j, u32 i)
{
	return j->fmt2 >> (i & 1) & 1 ? 0xff : 0;
}

void sc_trials_sprites_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 head = sc_u16(&in), planes = head >> SPRITE_SHIFT & 3,
	    before[2] = { 0, 0 };

	sc_expect(j, (head & SPRITE_TILES) * 32);
	for (u32 k = 0; sc_more(j);) {
		u32 v;

		if (sprite_missing(planes, j->size)) {
			sc_put(j, sprite_fill(j, j->size));
			continue;
		}
		v = !(head & SPRITE_PACKED) || sc_bit(&in) ? sc_u8(&in) :
							     before[k & 1];
		before[k++ & 1] = v;
		sc_put(j, v);
	}
	sc_done(&in);
}

void sc_trials_sprites_encode(struct sc_job *j)
{
	static const u32 kinds[] = { 0, SPRITE_3BPP, SPRITE_2BPP };

	for (u32 c = 0; c < 2 * SC_COUNT(kinds); c++) {
		u32 planes = kinds[c / 2], packed = c % 2 ? 0 : SPRITE_PACKED,
		    before[2] = { 0, 0 };
		struct sc_out o = sc_new(j, 2, 0);
		int fits = 1;

		for (u32 i = 0, k = 0; fits && i < j->n; i++) {
			u32 v = j->src[i], same;

			if (sprite_missing(planes, i)) {
				fits = v == sprite_fill(j, i);
				continue;
			}
			same = packed && v == before[k & 1];
			before[k++ & 1] = v;
			if (packed)
				sc_wbit(&o, !same);
			if (!same)
				sc_w8(&o, v);
		}
		sc_set16(o.p, j->n / 32 | planes << SPRITE_SHIFT | packed);
		if (fits)
			sc_offer(j, &o);
	}
}

/* ----------------------------- Dragon Quest V ------------------------ */

/*
 * %0nnnnnnn: n + 1 bytes as is; %1nnnnnnn: the next byte, n + 1 times (n > 0);
 * $80: end. The monsters go through another routine, where $7F copies nothing:
 * the rest is at the start of the next bank (Format2 = 1).
 */
#define DQ5_END 0x80u
#define DQ5_BANK 0x7fu
#define DQ5_MAX 0x80u

void sc_dragon_quest_5_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 c;

	while ((c = sc_u8(&in)) != DQ5_END) {
		u32 n = (c & 0x7f) + 1;

		if (c == DQ5_BANK && j->fmt2)
			sc_next_bank(&in, SC_LOROM_BANK);
		else if (c & 0x80)
			sc_put_run(j, sc_u8(&in), n);
		else
			sc_raw(&in, n);
	}
	sc_done(&in);
}

void sc_dragon_quest_5_encode(struct sc_job *j)
{
	enum { BYTES, RUN };
	struct sc_cmd cmds[] = {
		SC_BYTES(BYTES, 1, DQ5_MAX, 1, 1),
		SC_RUNS(RUN, 2, DQ5_MAX, 2),
	};
	struct sc_out o = sc_new(j, 0, 0);
	struct sc_plan p;
	struct sc_step s;

	if (j->fmt2) /* $7F is reserved */
		cmds[BYTES].max--;
	sc_plan_simple(&p, j, 0, cmds, SC_COUNT(cmds));
	while (sc_plan_next(&p, &s)) {
		if (s.tag == RUN) {
			sc_w8(&o, 0x80 | (s.len - 1));
			sc_w8(&o, p.s[s.at]);
		} else {
			sc_w8(&o, s.len - 1);
			sc_wn(&o, p.s + s.at, s.len);
		}
	}
	sc_w8(&o, DQ5_END);
	sc_offer(j, &o);
}
