/*
 * codec_lz16.c - LZ16: 4bpp image 128 pixels wide, coded row by row and from
 * right to left, as runs of color, optionally following the run boundaries of
 * the previous row. Format2 = height in tiles.
 */
#include <stdlib.h>
#include <string.h>

#include "sc_internal.h"

#define WIDTH 0x80u /* pixels per row, one byte each */
#define MAX_HEIGHT 0x100u /* 32 rows of tiles */
#define BYTES_PER_ROW (WIDTH / 2) /* size of a row in 4bpp */

/* Fictitious row above the image. */
static const u8 blank[WIDTH];

enum { COPY_RUNS, NEW_RUN, SHIFT_LEFT, SHIFT_RIGHT };

/* "Negative" x (>= WIDTH after wrapping): the row is finished. */
static u32 skip_run(const u8 *row, u32 x, u8 v)
{
	while (x < WIDTH && row[x] == v)
		x--;
	return x;
}

/* ------------------------------ decoder ---------------------------- */

static u32 get_bits(struct sc_dec *d, u32 n)
{
	u32 v = 0;

	while (n-- > 0)
		v = v << 1 | sc_dec_flag_lsb(d);
	return v;
}

/*
 * Length as bits, each preceded by a 1; a 0 adds the high bit. Returns 0 if it
 * exceeds a row.
 */
static u32 read_count(struct sc_dec *d)
{
	u32 n = 0, bit = 1;

	while (sc_dec_flag_lsb(d)) {
		if (sc_dec_flag_lsb(d))
			n |= bit;
		bit <<= 1;
		if (bit > WIDTH)
			return 0;
	}
	return n | bit;
}

/*
 * The commands receive x, the current pixel, and return the next one (>= WIDTH:
 * row finished), or FAILED.
 */
#define FAILED 0x80000000u

static u32 new_run(struct sc_dec *d, u8 *row, u32 x, u32 n, u8 *palette)
{
	u32 index = get_bits(d, 3);

	if (index == 7)
		palette[7] = (u8)get_bits(d, 4);
	if (x + 1 < n)
		return FAILED;
	memset(row + x + 1 - n, palette[index], n);
	return x - n;
}

static u32 copy_runs(const u8 *row, u32 x, u32 n)
{
	for (; n > 0; n--) {
		if (x >= WIDTH)
			return FAILED;
		x = skip_run(row, x, row[x]);
	}
	return x;
}

static u32 shift_left(u8 *row, u32 x, u32 n)
{
	u8 v = row[x], left;

	x = skip_run(row, x, v);
	if (x >= WIDTH || x + 1 < n)
		return FAILED;
	left = row[x];
	memset(row + x + 1 - n, v, n);
	x -= n;
	if (x < WIDTH)
		row[x] = left;
	return x;
}

static u32 shift_right(u8 *row, u32 x, u32 n)
{
	u8 left;

	x = skip_run(row, x, row[x]);
	left = x < WIDTH ? row[x] : 0;
	x += n;
	if (x >= WIDTH)
		return FAILED;
	row[x] = left;
	return x;
}

static void decode_row(struct sc_dec *d, u8 *row, u8 *palette)
{
	u32 follow = sc_dec_flag_lsb(d), x = WIDTH - 1;

	while (d->run && x < WIDTH) {
		u32 n = read_count(d), mode;

		if (n == 0) {
			d->run = 0;
			return;
		}
		mode = follow ? get_bits(d, 2) : NEW_RUN;
		if (mode == NEW_RUN)
			x = new_run(d, row, x, n, palette);
		else if (mode == COPY_RUNS)
			x = copy_runs(row, x, n);
		else if (mode == SHIFT_LEFT)
			x = shift_left(row, x, n);
		else
			x = shift_right(row, x, n);
		if (x == FAILED)
			d->run = 0;
	}
}

void sc_lz16_decode(struct sc_dec *d)
{
	u32 height, area;
	u8 palette[8] = { 0 }, head[4] = { 0 };

	/* The unpacked image and the result share the output buffer. */
	if (d->fmt2 * 8ull * (WIDTH + BYTES_PER_ROW) > SC_BLOCK_MAX)
		return;
	height = d->fmt2 * 8;
	area = height * WIDTH;

	for (u32 i = 0; i < 4; i++)
		sc_dec_u8(d, &head[i]);
	for (u32 i = 0; i < 7; i++)
		palette[i] = head[i / 2] >> (i % 2 * 4) & 0xf;
	d->bits = head[3] >> 4;
	d->nbits = 4;

	for (u32 y = 0; y < height && d->run; y++) {
		u8 *row = d->out + y * WIDTH;

		if (y != 0)
			memcpy(row, row - WIDTH, WIDTH);
		decode_row(d, row, palette);
	}
	if (d->run) {
		SolarCreateBppMap(d->out, d->out + area, area / 64,
				  SC_GFX_4BPP_SHEET);
		d->start = area;
		d->size = area / 2;
	}
}

/* ------------------------------ encoder ---------------------------- */

struct bits {
	u8 data[WIDTH * 4];
	u32 size, acc, count;
};

static void put_bit(struct bits *b, u32 bit)
{
	if (b->count == 8) {
		b->data[b->size++] = (u8)b->acc;
		b->acc = 0;
		b->count = 0;
	}
	b->acc = b->acc >> 1 | (bit & 1) << 7;
	b->count++;
}

static void put_bits(struct bits *b, u32 v, u32 n)
{
	while (n-- > 0)
		put_bit(b, v >> n);
}

static void put_count(struct bits *b, u32 n)
{
	for (; n > 1; n >>= 1) {
		put_bit(b, 1);
		put_bit(b, n);
	}
	put_bit(b, 0);
}

/*
 * cur[*x] == prev[*x]: number of identical runs to copy as they are. 0 if the
 * first run does not have the same length in both rows.
 */
static u32 same_runs(const u8 *cur, const u8 *prev, u32 *px)
{
	u32 x = *px, count, mark;
	u8 v = cur[x];

	while (x < WIDTH && cur[x] == v && prev[x] == v)
		x--;
	*px = x;
	if (x >= WIDTH)
		return 1;
	if (cur[x] != prev[x])
		return cur[x] != v && prev[x] != v;

	count = 2;
	mark = x;
	v = cur[x];
	while (--x < WIDTH) {
		if (cur[x] != prev[x]) {
			if (prev[x] == v || cur[x] == v) {
				count--;
				x = mark;
			}
			break;
		}
		if (cur[x] != v) {
			count++;
			v = cur[x];
			mark = x;
		}
	}
	*px = x;
	return count;
}

/*
 * The run v is longer (SHIFT_LEFT) or shorter (SHIFT_RIGHT) than above.
 */
static u32 shift_run(const u8 *cur, u8 *prev, u32 x, u8 v, u32 *mode)
{
	u32 end;

	if (cur[x] == v) {
		u8 left = prev[x];
		*mode = SHIFT_LEFT;
		end = skip_run(cur, x - 1, v);
		if (end < WIDTH)
			prev[end] = left;
	} else {
		*mode = SHIFT_RIGHT;
		end = skip_run(prev, x - 1, v);
		prev[x] = end < WIDTH ? prev[end] : 0;
	}
	return end;
}

/*
 * Follows the row above at *x, where the two colors are equal: *mode receives
 * the command; returns its count.
 */
static u32 follow_run(const u8 *cur, u8 *prev, u32 *x, u32 *mode)
{
	u8 v = cur[*x];
	u32 runs = same_runs(cur, prev, x), end, count;

	*mode = COPY_RUNS;
	if (runs != 0)
		return runs;
	end = shift_run(cur, prev, *x, v, mode);
	count = *x - end;
	if (*mode == SHIFT_LEFT)
		*x = end;
	return count;
}

static void encode_row(struct bits *b, const u8 *cur, u8 *prev, int follow,
		       const u8 *palette)
{
	u32 x = WIDTH - 1;

	put_bit(b, (u32)follow);
	while (x < WIDTH) {
		u8 v = cur[x];
		u32 end, index = 0;

		if (follow && prev[x] == v) {
			u32 mode, count = follow_run(cur, prev, &x, &mode);

			put_count(b, count);
			put_bits(b, mode, 2);
			continue;
		}

		end = skip_run(cur, x - 1, v);
		while (index < 7 && palette[index] != v)
			index++;
		put_count(b, x - end);
		if (follow)
			put_bits(b, NEW_RUN, 2);
		put_bits(b, index, 3);
		if (index == 7)
			put_bits(b, v, 4);
		x = end;
	}
}

/*
 * The seven most useful colors first; `any` decides when there are none left.
 */
static void pick_palette(u8 *palette, u32 *useful, u32 *any)
{
	for (u32 i = 0; i < 7; i++) {
		u32 best = 0, color = 0;
		const u32 *table = useful;

		for (u32 pass = 0; pass < 2 && best == 0; pass++, table = any) {
			for (u32 c = 0; c < 16; c++) {
				if (table[c] > best) {
					best = table[c];
					color = c;
				}
			}
		}
		palette[i] = (u8)color;
		useful[color] = 0;
		any[color] = 0;
	}
}

/* First estimate: runs of at least two pixels that differ from above. */
static void count_runs(const u8 *cur, const u8 *above, int precise, u32 *useful,
		       u32 *any)
{
	u32 x = WIDTH - 1;

	while (x < WIDTH) {
		u8 v = cur[x];
		int same = above[x] == v;

		any[v]++;
		x--;
		if (same) {
			x = skip_run(cur, x, v);
		} else if (!precise && x < WIDTH && cur[x] == v) {
			useful[v]++;
			x = skip_run(cur, x, v);
		}
	}
}

/* Exact count of the runs that encode_row will emit with their color. */
static void count_new_runs(const u8 *cur, const u8 *above, u32 *useful)
{
	u8 prev[WIDTH];
	u32 x = WIDTH - 1, mode;

	memcpy(prev, above, WIDTH);
	while (x < WIDTH) {
		u8 v = cur[x];

		if (prev[x] == v) {
			follow_run(cur, prev, &x, &mode);
		} else {
			x = skip_run(cur, x - 1, v);
			useful[v]++;
		}
	}
}

static void choose_palette(const u8 *image, u32 height, int precise,
			   u8 *palette)
{
	u32 useful[16] = { 0 }, any[16] = { 0 };

	for (u32 y = 0; y < height; y++) {
		const u8 *cur = image + y * WIDTH,
			 *above = y ? cur - WIDTH : blank;

		count_runs(cur, above, precise, useful, any);
		if (precise)
			count_new_runs(cur, above, useful);
	}
	pick_palette(palette, useful, any);
}

static void encode_image(struct sc_enc *e, const u8 *image, u32 height,
			 int precise)
{
	u8 palette[8] = { 0 };
	u32 acc, count = 4;

	choose_palette(image, height, precise, palette);
	e->size = 0;
	e->ok = 1;
	for (u32 i = 0; i < 6; i += 2)
		sc_enc_put(e, palette[i] | (u32)palette[i + 1] << 4);
	acc = (u32)palette[6] << 4;

	for (u32 y = 0; y < height && e->ok; y++) {
		const u8 *cur = image + y * WIDTH,
			 *above = y ? cur - WIDTH : blank;
		struct bits b[2];
		u32 best;

		for (int follow = 0; follow < 2; follow++) {
			u8 prev[WIDTH];

			memcpy(prev, above, WIDTH);
			b[follow].size = 0;
			b[follow].acc = acc;
			b[follow].count = count;
			encode_row(&b[follow], cur, prev, follow, palette);
		}
		best = b[0].size * 8 + b[0].count >= b[1].size * 8 + b[1].count;
		sc_enc_block(e, b[best].data, b[best].size);
		acc = b[best].acc;
		count = b[best].count;
	}
	sc_enc_put(e, acc >> (8 - count));
}

/* The two ways to choose the palette; if equal, the second one. */
static void encode_both(struct sc_enc *e, const u8 *image, u32 height,
			u8 *first)
{
	u32 first_size;

	encode_image(e, image, height, 0);
	if (!e->ok)
		return;
	first_size = e->size;
	memcpy(first, e->out, first_size);
	encode_image(e, image, height, 1);
	if (e->ok && first_size < e->size) {
		memcpy(e->out, first, first_size);
		e->size = first_size;
	}
}

void sc_lz16_encode(struct sc_enc *e)
{
	u32 height = e->fmt2 ? e->fmt2 * 8 : e->n / BYTES_PER_ROW,
	    area = height * WIDTH;
	u8 *src, *image, *first;

	if (e->fmt2 > MAX_HEIGHT / 8 || height > MAX_HEIGHT) {
		e->ok = 0;
		return;
	}
	src = sc_enc_padded_source(e, area / 2);
	image = calloc(1, MAX_HEIGHT * WIDTH);
	first = malloc(SC_BLOCK_MAX);
	if (!src || !image || !first) {
		e->ok = 0;
	} else {
		SolarCreatePixelMap(src, image, area / 64, SC_GFX_4BPP_SHEET);
		encode_both(e, image, height, first);
	}
	free(src);
	free(image);
	free(first);
}
