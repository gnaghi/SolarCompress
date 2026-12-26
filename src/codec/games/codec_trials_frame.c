/*
 * codec_trials_frame.c - animation frames of the sprites of Trials of Mana.
 *
 * A frame is made of 1 to 15 pieces of 16 x 16 pixels, of four tiles each. The
 * block has a header, then three streams:
 *   header     flags and number of pieces, then a byte of dimensions;
 *   pieces     v: low nibble = tiles present, bits 4-5 = position,
 *              bits 6-7 = flips. A zero low nibble announces something else:
 *              bit 7 set to 1, display condition of the next pieces; to 0, the
 *              piece of the next byte reuses the tiles of a piece already
 *              drawn;
 *   positions  0 or 1 byte, 2 if the position is absolute;
 *   tiles      16-bit words: address in the bank of the tiles, and on 5 bits
 *              the number of tiles that follow it.
 * Some frames share their pieces or their tiles with others: the header is then
 * followed by addresses in the same bank, which is why the whole bank is read.
 * The encoder shares nothing.
 *
 * Decompressed: the two bytes of the header, then 12 bytes per piece: x, y,
 * flips + step back (0 = none), condition, and four tile addresses (EMPTY =
 * missing; 0 if the tiles are reused).
 *
 * Format established from routine $FD:780F.
 */
#include <string.h>

#include "codec/sfc_core.h"
#include "codec/sfc_formats.h"

#define BANK_SIZE 0x10000u /* HiROM */
#define HEADER 2u
#define PIECE 12u
#define MAX_PIECES 15u
#define TILES 4u
#define TILE_SIZE 32u
#define EMPTY 0xffe0u
#define START_CONDITION 0x90u
#define STEP 16u /* from a piece to its neighbor */

/* Header. TILES_APART and MOVED_LINES do not leave the block. */
#define TILES_APART 0x80u /* address of the tiles comes next */
#define CONTINUED 0x40u /* completes the previous frame */
#define MOVED_LINES 0x20u /* NEW_LINE is followed by a gap */
#define KEPT_FLAGS 0x50u

enum { NEXT, NEAR, NEW_LINE, ABSOLUTE };

/* Position of the last piece, and start of the line. */
struct pen {
	u32 x, y;
	u32 line_x, line_y;
};

struct piece {
	u32 x, y;
	u32 flips, back, condition;
	u32 tiles[TILES];
};

/* Gaps from 8 to -7, one per nibble. */
static u32 near_gap(u32 code)
{
	return 8 - code;
}

static void move_pen(struct sc_in *in, struct pen *p, u32 mode, int moved_lines)
{
	u32 gap = 0;

	if (mode == ABSOLUTE) {
		p->x = sc_u8(in);
		p->y = sc_u8(in);
	} else {
		if (mode == NEAR || (mode == NEW_LINE && moved_lines))
			gap = sc_u8(in);
		else
			gap = 0x88; /* no gap */
		if (mode == NEW_LINE) {
			p->x = p->line_x;
			p->y = p->line_y + STEP;
		} else {
			p->x += STEP;
		}
		p->x += near_gap(gap >> 4);
		p->y += near_gap(gap & 15);
	}
	if (mode == NEW_LINE || mode == ABSOLUTE) {
		p->line_x = p->x;
		p->line_y = p->y;
	}
}

/* Cursor in the bank of the block; addresses are relative to it. */
static struct sc_in open_bank(struct sc_job *j)
{
	u32 header = sc_file_size() % SC_LOROM_BANK == 0x200 ? 0x200 : 0;
	u32 here = sc_tell(), start = (j->at - header) % BANK_SIZE;
	struct sc_in in = sc_open(j, 0, 0);
	u8 *bank = sc_alloc(j, BANK_SIZE);

	sc_seek(j->at - start);
	in.end = sc_read(bank, BANK_SIZE);
	sc_seek(here);
	in.p = bank;
	in.pos = start;
	return in;
}

/* Reads a piece: *control = its byte. */
static struct piece read_piece(struct sc_in *in, u32 *condition, u32 *control)
{
	struct piece p = { 0 };
	u32 v = sc_u8(in);

	while (!(v & 15) && v & 0x80) {
		*condition = v;
		v = sc_u8(in);
	}
	if (!(v & 15)) {
		p.back = (v >> 4) + 1;
		v = sc_u8(in);
	}
	p.condition = *condition;
	p.flips = v & 0xc0;
	*control = v;
	return p;
}

/* Tiles: current address, and number of tiles that follow it. */
struct run {
	u32 tile, left;
};

static u32 next_tile(struct sc_in *in, struct run *r)
{
	if (r->left) {
		r->left--;
		r->tile = (r->tile + TILE_SIZE) & 0xffff;
	} else {
		r->tile = sc_u16(in);
		r->left = r->tile % TILE_SIZE;
		r->tile -= r->left;
	}
	return r->tile;
}

static void put_piece(struct sc_job *j, const struct piece *p)
{
	sc_put(j, p->x & 0xff);
	sc_put(j, p->y & 0xff);
	sc_put(j, p->flips | p->back);
	sc_put(j, p->condition);
	for (u32 i = 0; i < TILES; i++) {
		sc_put(j, p->tiles[i] & 0xff);
		sc_put(j, p->tiles[i] >> 8);
	}
}

/* Moves to the pieces of another frame; returns their number. */
static u32 open_shared(struct sc_in *in)
{
	u32 other;

	in->pos = sc_u16(in);
	other = sc_u8(in);
	in->pos += other & TILES_APART ? 3 : 1;
	return other & 15;
}

void sc_trials_frame_decode(struct sc_job *j)
{
	struct sc_in in = open_bank(j), tiles;
	struct piece pieces[MAX_PIECES];
	struct pen pen = { 0 };
	struct run run = { 0 };
	u32 controls[MAX_PIECES], condition = START_CONDITION;
	u32 start = in.pos, tiles_at = 0, end = 0;
	u32 flags = sc_u8(&in), size = sc_u8(&in), n = flags & 15;

	if (flags & TILES_APART)
		tiles_at = sc_u16(&in);
	if (!n) {
		end = in.pos + 2;
		if (!(flags & TILES_APART))
			tiles_at = end;
		n = open_shared(&in);
	}
	if (!n)
		sc_fail(j);
	for (u32 i = 0; i < n; i++)
		pieces[i] = read_piece(&in, &condition, &controls[i]);
	for (u32 i = 0; i < n; i++) {
		move_pen(&in, &pen, controls[i] >> 4 & 3, flags & MOVED_LINES);
		pieces[i].x = pen.x;
		pieces[i].y = pen.y;
	}
	tiles = in;
	if (tiles_at)
		tiles.pos = tiles_at;
	if (!end)
		end = in.pos;
	for (u32 i = 0; i < n; i++)
		for (u32 t = 0; t < TILES && !pieces[i].back; t++)
			pieces[i].tiles[t] = controls[i] >> t & 1 ?
						     next_tile(&tiles, &run) :
						     EMPTY;
	if (!(flags & TILES_APART))
		end = tiles.pos;
	j->end = end - start;

	sc_expect(j, HEADER + PIECE * n);
	sc_put(j, (flags & KEPT_FLAGS) | n);
	sc_put(j, size);
	for (u32 i = 0; i < n; i++)
		put_piece(j, &pieces[i]);
}

/* ------------------------------ encoder ------------------------------ */

static struct piece get_piece(struct sc_job *j, const u8 *s)
{
	struct piece p = { s[0], s[1], s[2] & 0xc0u, s[2] & 0x3fu, s[3], { 0 } };

	if (p.back > 8 || (p.condition & 0x8f) != 0x80)
		sc_fail(j);
	for (u32 i = 0; i < TILES; i++) {
		p.tiles[i] = s[4 + 2 * i] | (u32)s[5 + 2 * i] << 8;
		if (p.back ? p.tiles[i] : p.tiles[i] % TILE_SIZE)
			sc_fail(j);
	}
	return p;
}

/* Gap from (from_x, from_y) to (x, y) on one byte, or SC_NIL if too large. */
static u32 gap_code(u32 x, u32 y, u32 from_x, u32 from_y)
{
	u32 dx = (8 - x + from_x) & 0xff, dy = (8 - y + from_y) & 0xff;

	return dx < 16 && dy < 16 ? dx << 4 | dy : SC_NIL;
}

/*
 * Shortest positions. The only memory is the piece that starts the current
 * line: cost[i][k] = bytes to place the pieces from i on, if k - 1 is this
 * piece (0: none).
 */
struct layout {
	u32 cost[MAX_PIECES + 1][MAX_PIECES + 1];
	u8 mode[MAX_PIECES][MAX_PIECES + 1];
};

/* Gap byte of the mode; SC_NIL if the mode does not fit. */
static u32 gap_of(const struct piece *p, u32 i, u32 line, u32 mode)
{
	u32 x = 0, y = 0;

	if (mode == NEW_LINE) {
		if (line) {
			x = p[line - 1].x;
			y = p[line - 1].y;
		}
		return gap_code(p[i].x, p[i].y, x, y + STEP);
	}
	if (i) {
		x = p[i - 1].x;
		y = p[i - 1].y;
	}
	return gap_code(p[i].x, p[i].y, x + STEP, y);
}

static void place_pieces(struct layout *l, const struct piece *p, u32 n,
			 u32 flags)
{
	memset(l->cost, 0, sizeof(l->cost));
	for (u32 i = n; i-- > 0;)
		for (u32 line = 0; line <= i; line++) {
			u32 best = 2 + l->cost[i + 1][i + 1], mode = ABSOLUTE;

			for (u32 m = NEXT; m < ABSOLUTE; m++) {
				u32 gap = gap_of(p, i, line, m), cost;

				/* nothing before it: unknown position */
				if (!i && !(flags & CONTINUED))
					break;
				if (gap == SC_NIL)
					continue;
				cost = m == NEAR ||
				       (m == NEW_LINE && flags & MOVED_LINES);
				if (!cost && gap != 0x88)
					continue;
				cost += l->cost[i + 1]
					       [m == NEW_LINE ? i + 1 : line];
				if (cost < best) {
					best = cost;
					mode = m;
				}
			}
			l->cost[i][line] = best;
			l->mode[i][line] = (u8)mode;
		}
}

/* Tiles present; at least one, as a zero nibble has another meaning. */
static u32 tiles_present(const struct piece *p)
{
	u32 set = 0;

	if (p->back)
		return 0;
	for (u32 i = 0; i < TILES; i++)
		set |= (u32)(p->tiles[i] != EMPTY) << i;
	return set ? set : 1;
}

static void put_tiles(struct sc_out *o, const struct piece *p, u32 n)
{
	u32 list[MAX_PIECES * TILES], count = 0;

	for (u32 i = 0; i < n; i++)
		for (u32 t = 0; t < TILES; t++)
			if (tiles_present(&p[i]) >> t & 1)
				list[count++] = p[i].tiles[t];
	for (u32 i = 0, k; i < count; i += k) {
		for (k = 1; k < TILE_SIZE && i + k < count; k++)
			if (list[i + k] != ((list[i] + k * TILE_SIZE) & 0xffff))
				break;
		sc_w16(o, list[i] | (k - 1));
	}
}

static void put_frame(struct sc_job *j, const struct piece *p, u32 n, u32 flags)
{
	struct sc_out o = sc_new(j, 0, 0), positions = sc_new(j, 0, 0);
	struct layout *l = sc_alloc(j, sizeof(*l));
	u32 condition = START_CONDITION, line = 0;

	place_pieces(l, p, n, flags);
	sc_w8(&o, flags | n);
	sc_w8(&o, j->src[1]);
	for (u32 i = 0; i < n; i++) {
		u32 mode = l->mode[i][line];

		if (p[i].condition != condition)
			sc_w8(&o, condition = p[i].condition);
		if (p[i].back)
			sc_w8(&o, (p[i].back - 1) << 4);
		sc_w8(&o, p[i].flips | mode << 4 | tiles_present(&p[i]));
		if (mode == ABSOLUTE) {
			sc_w8(&positions, p[i].x);
			sc_w8(&positions, p[i].y);
		} else if (mode == NEAR ||
			   (mode == NEW_LINE && flags & MOVED_LINES)) {
			sc_w8(&positions, gap_of(p, i, line, mode));
		}
		if (mode >= NEW_LINE)
			line = i + 1;
	}
	sc_append(&o, &positions);
	put_tiles(&o, p, n);
	sc_offer(j, &o);
}

void sc_trials_frame_encode(struct sc_job *j)
{
	struct piece p[MAX_PIECES];
	u32 n;

	if (j->n < HEADER)
		sc_fail(j);
	n = j->src[0] & 15;
	if (!n || j->src[0] & ~(KEPT_FLAGS | 15) || j->n != HEADER + PIECE * n)
		sc_fail(j);
	for (u32 i = 0; i < n; i++)
		p[i] = get_piece(j, j->src + HEADER + PIECE * i);
	put_frame(j, p, n, j->src[0] & KEPT_FLAGS);
	put_frame(j, p, n, (j->src[0] & KEPT_FLAGS) | MOVED_LINES);
}
