/*
 * codec_mana_maps.c - maps of Secret of Mana and Trials of Mana, from the
 * routines of the games.
 *
 * A map is an assembly of rectangular pieces. Each piece is a compressed block
 * whose commands designate the cells already written, on the left or in the
 * rows above. Both games have the same kinds of commands, under different
 * codes: they share the encoder, which works from a table of map_cmd. In
 * addition, the tables of blocks of 2 x 2 tiles of Trials of Mana, at the end
 * of the file.
 */
#include "codec/sfc_formats.h"

/* -------------------------- common encoder ------------------------- */

enum {
	MAP_REPEAT, /* an earlier cell, repeated */
	MAP_CELLS, /* copy from `dist` cells back */
	MAP_ROWS, /* copy from `dist` rows above */
	MAP_UP,
	MAP_DOWN /* previous cell, increased or decreased 1 by 1 */
};

struct map_cmd {
	u8 kind;
	u8 size; /* bytes */
	u32 dist; /* maximum distance, from 1 */
	u32 min, max; /* number of cells */
};

struct map_step {
	u32 cmd; /* number of map_cmd; ncmd = literal */
	u32 dist, len;
};

struct map_format {
	const struct map_cmd *cmd;
	u32 ncmd;
	u32 mask; /* possible values of a cell */
	int near; /* copy: origin on the row above at the farthest */
	u32 (*literal)(u32 cell); /* bytes, 0 = impossible */
	void (*write)(struct sc_out *o, const struct map_step *s, u32 cell);
};

#define MAP_NEVER 0x3fffffffu

/* Matching cells from i on, for each distance and each kind. */
typedef u32 map_match[MAP_DOWN + 1];

static void map_update(map_match *match, u32 ndist, const u32 *cell, u32 i,
		       u32 w, u32 mask)
{
	u32 same = match[0][MAP_REPEAT];

	for (u32 d = 1; d <= ndist; d++) {
		u32 *m = match[d], c = cell[i], old;

		m[MAP_REPEAT] = 0;
		m[MAP_ROWS] = i >= d * w && cell[i - d * w] == c ?
				      m[MAP_ROWS] + 1 :
				      0;
		if (i < d) {
			m[MAP_CELLS] = 0;
			m[MAP_UP] = 0;
			m[MAP_DOWN] = 0;
			continue;
		}
		old = cell[i - d];
		if (old == c)
			m[MAP_REPEAT] = same;
		m[MAP_CELLS] = old == c ? m[MAP_CELLS] + 1 : 0;
		m[MAP_UP] = ((old + d) & mask) == c ? m[MAP_UP] + 1 : 0;
		m[MAP_DOWN] = ((old - d) & mask) == c ? m[MAP_DOWN] + 1 : 0;
	}
}

/* Tries command number c at i, at all its distances. */
static void map_try(const struct map_format *f, u32 c, map_match *match, u32 i,
		    u32 w, u32 *cost, struct map_step *best)
{
	const struct map_cmd *m = &f->cmd[c];
	u32 far = m->dist;

	if (f->near && m->kind <= MAP_CELLS)
		far = sc_min(far, i % w + w);
	for (u32 d = 1; d <= far; d++) {
		u32 max = sc_min(match[d][m->kind], m->max);

		for (u32 len = m->min; len <= max; len++)
			if (m->size + cost[i + len] < cost[i]) {
				cost[i] = m->size + cost[i + len];
				best[i] = (struct map_step){ c, d, len };
			}
	}
}

/* Shortest sequence of commands, starting from the last cell. */
static void map_encode(struct sc_job *j, const struct map_format *f,
		       struct sc_out *o, const u32 *cell, u32 n, u32 w)
{
	u32 *cost = sc_alloc(j, (n + 1) * sizeof(*cost)), ndist = 0;
	struct map_step *best = sc_alloc(j, n * sizeof(*best));
	map_match *match;

	for (u32 c = 0; c < f->ncmd; c++)
		ndist = sc_max(ndist, f->cmd[c].dist);
	match = sc_alloc(j, (ndist + 1) * sizeof(*match));

	for (u32 i = n; i-- > 0;) {
		u32 size = f->literal(cell[i]);

		if (i + 1 < n && cell[i + 1] == cell[i])
			match[0][MAP_REPEAT]++;
		else
			match[0][MAP_REPEAT] = 1;
		map_update(match, ndist, cell, i, w, f->mask);
		cost[i] = size ? size + cost[i + 1] : MAP_NEVER;
		best[i] = (struct map_step){ f->ncmd, 0, 1 };
		for (u32 c = 0; c < f->ncmd; c++)
			map_try(f, c, match, i, w, cost, best);
	}
	if (cost[0] >= MAP_NEVER)
		sc_fail(j);
	for (u32 i = 0; i < n; i += best[i].len)
		f->write(o, &best[i], cell[i]);
}

/* ------------------- Secret of Mana, maps ($C0:CC9D) --------------- */

/*
 * Width and height minus 1, each on the 7 high bits. If one of the two low bits
 * is 1, vignettes follow: dimensions minus 1 (height, width, on 4 bits), then
 * commands, up to a byte >= 0xF8; 0xFF ends the last one. Commands:
 *   00-BF   the cell itself
 *   C0-DF   the cell located 1-4 cells back, repeated 1-8 times
 *   E0 n    copy of 1-128 cells, 1 or 2 rows above (bit 7)
 *   E1-E7   copy of 2-8 cells, one row above
 *   E8-EF n copy of 1-128 cells, from 1-16 cells back (bit 7: low bit of the
 *   distance)
 *   F0 n    1-128 cells increased 1 by 1, or decreased (bit 7)
 *   F1-F7   2-8 cells increased 1 by 1
 *   F8-FF   vignette 0-7, put at this place once the piece is filled
 * The encoder does not use vignettes: 14 pieces out of 877 have some.
 */
#define MANA_SIDE 128u
#define MANA_HEADER 2u
#define MANA_REPEAT 0xc0u
#define MANA_ROWS 0xe0u
#define MANA_CELLS 0xe8u
#define MANA_UP 0xf0u
#define MANA_VIGNETTE 0xf8u
#define MANA_LAST 0xffu
#define MANA_PLACED 64u /* limit of the table of the game */

struct mana_place {
	u32 x, y, vignette;
};

struct mana_piece {
	u32 w, h;
	u8 *cell;
	struct mana_place *place; /* vignettes to put */
	u32 nplace;
};

/*
 * Fills `cell` (w x h cells); the vignettes met are recorded, shifted by
 * (x, y).
 */
static void mana_fill(struct sc_job *j, struct sc_in *in, struct mana_piece *m,
		      u8 *cell, u32 w, u32 h, u32 x, u32 y)
{
	u32 n = w * h, i = 0;

	while (i < n) {
		u32 c = sc_u8(in), len = (c & 7) + 1, dist = 1, step = 0, b;
		int repeat = 0;

		if (c < MANA_REPEAT) {
			cell[i++] = (u8)c;
			continue;
		}
		if (c >= MANA_VIGNETTE) {
			if (m->nplace == MANA_PLACED)
				sc_fail(j);
			m->place[m->nplace++] = (struct mana_place){ x + i % w,
								     y + i / w,
								     c & 7 };
			i++;
			continue;
		}
		if (c < MANA_ROWS) {
			dist = (c >> 3 & 3) + 1;
			repeat = 1;
		} else if (c < MANA_CELLS) {
			dist = w;
			if (c == MANA_ROWS) {
				b = sc_u8(in);
				dist = w * ((b >> 7) + 1);
				len = (b & 0x7f) + 1;
			}
		} else if (c < MANA_UP) {
			b = sc_u8(in);
			dist = ((c & 7) << 1 | b >> 7) + 1;
			len = (b & 0x7f) + 1;
		} else {
			step = 1;
			if (c == MANA_UP) {
				b = sc_u8(in);
				step = b & 0x80 ? 0xff : 1;
				len = (b & 0x7f) + 1;
			}
		}
		b = i >= dist ? cell[i - dist] : 0;
		for (; len > 0 && i < n; len--, i++) {
			if (!repeat && !step)
				b = i >= dist ? cell[i - dist] : 0;
			b = (b + step) & 0xff;
			cell[i] = (u8)b;
		}
	}
}

void sc_mana_piece_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	struct sc_in vignettes[8];
	u32 a = sc_u8(&in), b = sc_u8(&in), known = 0, mark;
	struct mana_piece m = { (a >> 1) + 1, (b >> 1) + 1, NULL, NULL, 0 };
	u8 *small = sc_alloc(j, 16 * 16);

	sc_expect(j, MANA_HEADER + m.w * m.h);
	m.cell = sc_alloc(j, m.w * m.h);
	m.place = sc_alloc(j, MANA_PLACED * sizeof(*m.place));
	if ((a | b) & 1)
		do {
			if (known == SC_COUNT(vignettes))
				sc_fail(j);
			vignettes[known++] = in;
			sc_u8(&in);
			do
				mark = sc_u8(&in);
			while (mark < MANA_VIGNETTE);
		} while (mark != MANA_LAST);
	mana_fill(j, &in, &m, m.cell, m.w, m.h, 0, 0);
	sc_done(&in);

	/* a vignette can contain others */
	for (u32 k = 0; k < m.nplace; k++) {
		struct mana_place p = m.place[k];
		u32 w, h;
		struct sc_in v;

		if (p.vignette >= known)
			sc_fail(j);
		v = vignettes[p.vignette];
		a = sc_u8(&v);
		w = (a & 0xf) + 1;
		h = (a >> 4) + 1;
		mana_fill(j, &v, &m, small, w, h, p.x, p.y);
		for (u32 y = 0; y < h && p.y + y < m.h; y++)
			for (u32 x = 0; x < w && p.x + x < m.w; x++)
				m.cell[(p.y + y) * m.w + p.x + x] =
					small[y * w + x];
	}
	sc_put(j, m.w);
	sc_put(j, m.h);
	for (u32 i = 0; i < m.w * m.h; i++)
		sc_put(j, m.cell[i]);
}

enum {
	MANA_CMD_REPEAT,
	MANA_CMD_ROWS,
	MANA_CMD_ROW,
	MANA_CMD_CELLS,
	MANA_CMD_UP,
	MANA_CMD_UP_SHORT,
	MANA_CMD_DOWN
};

static const struct map_cmd mana_cmds[] = {
	[MANA_CMD_REPEAT] = { MAP_REPEAT, 1, 4, 1, 8 },
	[MANA_CMD_ROWS] = { MAP_ROWS, 2, 2, 1, 128 },
	[MANA_CMD_ROW] = { MAP_ROWS, 1, 1, 2, 8 },
	[MANA_CMD_CELLS] = { MAP_CELLS, 2, 16, 1, 128 },
	[MANA_CMD_UP] = { MAP_UP, 2, 1, 1, 128 },
	[MANA_CMD_UP_SHORT] = { MAP_UP, 1, 1, 2, 8 },
	[MANA_CMD_DOWN] = { MAP_DOWN, 2, 1, 1, 128 },
};

static u32 mana_literal(u32 cell)
{
	return cell < MANA_REPEAT;
}

static void mana_write(struct sc_out *o, const struct map_step *s, u32 cell)
{
	u32 d = s->dist - 1, n = s->len - 1;

	switch (s->cmd) {
	case MANA_CMD_REPEAT:
		sc_w8(o, MANA_REPEAT | d << 3 | n);
		break;
	case MANA_CMD_ROWS:
		sc_w8(o, MANA_ROWS);
		sc_w8(o, d << 7 | n);
		break;
	case MANA_CMD_ROW:
		sc_w8(o, MANA_ROWS | n);
		break;
	case MANA_CMD_CELLS:
		sc_w8(o, MANA_CELLS | d >> 1);
		sc_w8(o, (d & 1) << 7 | n);
		break;
	case MANA_CMD_UP:
		sc_w8(o, MANA_UP);
		sc_w8(o, n);
		break;
	case MANA_CMD_UP_SHORT:
		sc_w8(o, MANA_UP | n);
		break;
	case MANA_CMD_DOWN:
		sc_w8(o, MANA_UP);
		sc_w8(o, 0x80 | n);
		break;
	default:
		sc_w8(o, cell);
		break;
	}
}

/*
 * Width, height, then cells of `bytes` bytes: compresses the whole according to
 * `format`. *w and *h receive the dimensions.
 */
static struct sc_out piece_encode(struct sc_job *j,
				  const struct map_format *format, u32 bytes,
				  u32 max_w, u32 max_h, u32 *w, u32 *h)
{
	struct sc_out o = sc_new(j, MANA_HEADER, 0);
	u32 n, *cell;

	*w = j->src[0];
	*h = j->n > MANA_HEADER ? j->src[1] : 0;
	n = *w * *h;
	if (n == 0 || *w > max_w || *h > max_h ||
	    j->n != MANA_HEADER + bytes * n)
		sc_fail(j);
	cell = sc_alloc(j, (n + 1) * sizeof(*cell));
	for (u32 i = 0; i < n; i++) {
		const u8 *p = j->src + MANA_HEADER + bytes * i;

		cell[i] = bytes == 2 ? sc_pair(p) : *p;
	}
	map_encode(j, format, &o, cell, n, *w);
	return o;
}

void sc_mana_piece_encode(struct sc_job *j)
{
	static const struct map_format format = {
		mana_cmds, SC_COUNT(mana_cmds), 0xff,
		1,	   mana_literal,	mana_write
	};
	u32 w, h;
	struct sc_out o =
		piece_encode(j, &format, 1, MANA_SIDE, MANA_SIDE, &w, &h);

	o.p[0] = (u8)((w - 1) << 1);
	o.p[1] = (u8)((h - 1) << 1);
	sc_offer(j, &o);
}

/* ------------------- Trials of Mana, maps ($C2:4527) --------------- */

/*
 * Width and height, then 16-bit cells: block number, and flips in bits 14 and
 * 15. Commands; in "qn", q and n are 1-16, minus 1:
 *   00-F7   the cell itself, without flip
 *   F8-FA b cell b, with flips 1-3
 *   FB qn   the cell located q cells back, repeated n times
 *   FC      nothing
 *   FD qn   copy of n cells, q rows above
 *   FE qn   copy of n cells, from q cells back
 *   FF n    1-128 cells increased 1 by 1, or decreased (bit 7)
 */
#define TRIALS_WIDTH 64u /* the game reserves 128 bytes per row */
#define TRIALS_FLIP 0xf7u
#define TRIALS_REPEAT 0xfbu
#define TRIALS_NOTHING 0xfcu
#define TRIALS_ROWS 0xfdu
#define TRIALS_CELLS 0xfeu
#define TRIALS_STEP 0xffu

void sc_trials_piece_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 w = sc_u8(&in), h = sc_u8(&in), n = w * h, i = 0;
	u16 *cell = sc_alloc(j, (n + 1) * sizeof(*cell));

	if (n == 0 || w > TRIALS_WIDTH)
		sc_fail(j);
	sc_expect(j, MANA_HEADER + 2 * n);
	while (i < n) {
		u32 c = sc_u8(&in), b, len, dist = 1, step = 0, v;

		if (c <= TRIALS_FLIP) {
			cell[i++] = (u16)c;
			continue;
		}
		if (c == TRIALS_NOTHING)
			continue;
		b = sc_u8(&in);
		if (c < TRIALS_REPEAT) {
			cell[i++] = (u16)(b | (c - TRIALS_FLIP) << 14);
			continue;
		}
		len = (b & 0xf) + 1;
		if (c == TRIALS_STEP) {
			len = (b & 0x7f) + 1;
			step = b & 0x80 ? 0xffff : 1;
		} else {
			dist = ((b >> 4) + 1) * (c == TRIALS_ROWS ? w : 1);
		}
		v = i >= dist ? cell[i - dist] : 0;
		for (; len > 0 && i < n; len--, i++) {
			if (c == TRIALS_ROWS || c == TRIALS_CELLS)
				v = i >= dist ? cell[i - dist] : 0;
			v = (v + step) & 0xffff;
			cell[i] = (u16)v;
		}
	}
	sc_done(&in);
	sc_put(j, w);
	sc_put(j, h);
	for (i = 0; i < n; i++) {
		sc_put(j, cell[i] & 0xff);
		sc_put(j, cell[i] >> 8);
	}
}

enum {
	TRIALS_CMD_REPEAT,
	TRIALS_CMD_ROWS,
	TRIALS_CMD_CELLS,
	TRIALS_CMD_UP,
	TRIALS_CMD_DOWN
};

static const struct map_cmd trials_cmds[] = {
	[TRIALS_CMD_REPEAT] = { MAP_REPEAT, 2, 16, 1, 16 },
	[TRIALS_CMD_ROWS] = { MAP_ROWS, 2, 16, 1, 16 },
	[TRIALS_CMD_CELLS] = { MAP_CELLS, 2, 16, 1, 16 },
	[TRIALS_CMD_UP] = { MAP_UP, 2, 1, 1, 128 },
	[TRIALS_CMD_DOWN] = { MAP_DOWN, 2, 1, 1, 128 },
};

static u32 trials_literal(u32 cell)
{
	if (cell <= TRIALS_FLIP)
		return 1;
	return cell >> 14 && (cell & 0x3f00) == 0 ? 2 : 0;
}

static void trials_write(struct sc_out *o, const struct map_step *s, u32 cell)
{
	u32 args = (s->dist - 1) << 4 | (s->len - 1);

	switch (s->cmd) {
	case TRIALS_CMD_REPEAT:
		sc_w8(o, TRIALS_REPEAT);
		sc_w8(o, args);
		break;
	case TRIALS_CMD_ROWS:
		sc_w8(o, TRIALS_ROWS);
		sc_w8(o, args);
		break;
	case TRIALS_CMD_CELLS:
		sc_w8(o, TRIALS_CELLS);
		sc_w8(o, args);
		break;
	case TRIALS_CMD_UP:
		sc_w8(o, TRIALS_STEP);
		sc_w8(o, s->len - 1);
		break;
	case TRIALS_CMD_DOWN:
		sc_w8(o, TRIALS_STEP);
		sc_w8(o, 0x80 | (s->len - 1));
		break;
	default:
		if (cell >> 14)
			sc_w8(o, TRIALS_FLIP + (cell >> 14));
		sc_w8(o, cell & 0xff);
		break;
	}
}

void sc_trials_piece_encode(struct sc_job *j)
{
	static const struct map_format format = {
		trials_cmds, SC_COUNT(trials_cmds), 0xffff,
		0,	     trials_literal,	    trials_write
	};
	u32 w, h;
	struct sc_out o =
		piece_encode(j, &format, 2, TRIALS_WIDTH, 0xff, &w, &h);

	o.p[0] = (u8)w;
	o.p[1] = (u8)h;
	sc_offer(j, &o);
}

/* --------------- Trials of Mana, block tables ($C2:418D) ----------- */

/*
 * 256 blocks of 2 x 2 tiles, that is 1024 cells in the format of the console.
 * First come the tile numbers; the first byte of a block gives its form (bits 2
 * and 3):
 *   0  high bits of the four numbers (2 bits each), then their low bytes
 *   1  10-bit number (high bits in bits 0 and 1), then three signed
 *      differences
 *   2, 3  10-bit number, then differences of one of the 16 patterns (bits 4 to
 *         7)
 * Then the attributes, in bits 2 to 7 of a byte, for 1, 2, 4 or 8 cells (bits 0
 * and 1).
 */
#define BLOCKS 256u
#define BLOCK_CELLS 1024u
#define BLOCK_DELTAS 4u
#define BLOCK_MOTIF 8u

static const short block_motifs[32][3] = {
	/* $CF:FF80, then $CF:FF00 */
	{ 33, 16, 49 },	  { -31, 16, -15 },  { 1, -14, -13 }, { 1, 32, 33 },
	{ 1, 12, 13 },	  { -3, 16, 13 },    { 16, 0, 16 },   { 1, 14, 15 },
	{ 1, 1, 2 },	  { 145, 160, 161 }, { -1, 2, 1 },    { 1, 6, 7 },
	{ -146, 16, 17 }, { 1, 1, 0 },	     { 1, 7, 8 },     { 3, 16, 19 },
	{ 1, 16, 17 },	  { 0, 0, 0 },	     { 1, 2, 3 },     { 1, 4, 5 },
	{ -1, 16, 15 },	  { 0, 16, 16 },     { 1, 0, 1 },     { 1, -38, -37 },
	{ 0, 1, 1 },	  { 1, 18, 19 },     { 5, 16, 21 },   { -5, 16, 11 },
	{ 1, 8, 9 },	  { 1, -16, -15 },   { 1, -4, -3 },   { 1, -18, -17 },
};

void sc_trials_blocks_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 *cell = sc_alloc(j, BLOCK_CELLS * sizeof(*cell));

	sc_expect(j, 2 * BLOCK_CELLS);
	for (u32 b = 0; b < BLOCKS; b++) {
		u32 head = sc_u8(&in), *c = cell + 4 * b, form = head & 0xc,
		    v = sc_u8(&in);

		if (form == 0) {
			for (u32 k = 0; k < 4; k++)
				c[k] = sc_u8(&in) | (v >> (6 - 2 * k) & 3) << 8;
			continue;
		}
		c[0] = v | (head & 3) << 8;
		for (u32 k = 1; k < 4; k++) {
			u32 d = form == BLOCK_DELTAS ?
					(sc_u8(&in) ^ 0x80) - 0x80 :
					(u32)block_motifs[(form & 4) * 4 +
							  (head >> 4)][k - 1];
			c[k] = (c[0] + d) & 0xffff;
		}
	}
	for (u32 i = 0; i < BLOCK_CELLS;) {
		u32 v = sc_u8(&in);

		for (u32 n = 1u << (v & 3); n > 0 && i < BLOCK_CELLS; n--)
			cell[i++] |= (v & 0xfc) << 8;
	}
	sc_done(&in);
	for (u32 i = 0; i < BLOCK_CELLS; i++) {
		sc_put(j, cell[i] & 0xff);
		sc_put(j, cell[i] >> 8);
	}
}

/*
 * The numbers without their attributes: a difference that would go out of the
 * 10 bits is discarded.
 */
static void block_write(struct sc_out *o, const u32 *t)
{
	u32 head = t[0] >> 8, k;

	for (u32 m = 0; m < SC_COUNT(block_motifs); m++) {
		for (k = 1; k < 4 && t[0] + (u32)block_motifs[m][k - 1] == t[k];
		     k++)
			;
		if (k == 4) {
			sc_w8(o, (m & 15) << 4 | BLOCK_MOTIF | (m >> 4) << 2 |
					 head);
			sc_w8(o, t[0] & 0xff);
			return;
		}
	}
	for (k = 1; k < 4 && t[k] - t[0] + 0x80 < 0x100; k++)
		;
	if (k == 4) {
		sc_w8(o, BLOCK_DELTAS | head);
		sc_w8(o, t[0] & 0xff);
		for (k = 1; k < 4; k++)
			sc_w8(o, (t[k] - t[0]) & 0xff);
		return;
	}
	sc_w8(o, 0);
	sc_w8(o, (t[0] >> 8) << 6 | (t[1] >> 8) << 4 | (t[2] >> 8) << 2 |
			 t[3] >> 8);
	for (k = 0; k < 4; k++)
		sc_w8(o, t[k] & 0xff);
}

void sc_trials_blocks_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, 0);

	for (u32 b = 0; b < BLOCKS; b++) {
		u32 t[4];

		for (u32 k = 0; k < 4; k++)
			t[k] = j->src[8 * b + 2 * k] |
			       (j->src[8 * b + 2 * k + 1] & 3u) << 8;
		block_write(&o, t);
	}
	for (u32 i = 0, n; i < BLOCK_CELLS; i += n) {
		u32 v = j->src[2 * i + 1] & 0xfc, code = 3;

		for (n = 1; n < 8 && i + n < BLOCK_CELLS &&
			    (j->src[2 * (i + n) + 1] & 0xfc) == v;
		     n++)
			;
		while (1u << code > n)
			code--;
		n = 1u << code;
		sc_w8(&o, v | code);
	}
	sc_offer(j, &o);
}
