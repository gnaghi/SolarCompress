/*
 * codec_sfc_tiles.c - Assault Suits Valken, Brandish and Front Mission: Gun
 * Hazard.
 *
 * The same header (method, size) and up to seven methods; the encoder tries
 * them all and keeps the shortest. Methods 1, 2, 5 and 6 work on 4bpp tiles.
 */
#include <string.h>

#include "codec/sfc_formats.h"

struct gun_hazard {
	u8 mark; /* high bits of the first byte */
	u32 methods; /* number of methods known to the game */
};

const struct gun_hazard sc_gh_valken = { 0xa0, 4 },
			sc_gh_brandish = { 0xa0, 5 },
			sc_gh_gun_hazard = { 0x20, 7 };

enum { STORED, PIXELS, PLANES, LZSS, LZ, TILES_LZSS, TILES_LZ };
#define GH_HEADER 3u
#define TILE 32u

/* ------------------------ Method 1: repeated pixels ----------------- */

/* Two equal pixels in a row are followed by the number of repetitions. */
static void pixels_read(struct sc_job *j, u32 size)
{
	struct sc_in in = sc_open(j, GH_HEADER, SC_MSB8);
	u8 *pixels = sc_alloc(j, 2 * size);
	u32 last = SC_NIL;

	if (size % TILE)
		sc_fail(j);
	for (u32 i = 0; i < 2 * size;) {
		u32 v = sc_bits(&in, 4),
		    n = v == last ? sc_bits(&in, 4) + 1 : 1;
		while (n-- > 0 && i < 2 * size)
			pixels[i++] = (u8)v;
		last = v;
	}
	sc_tiles_from_pixels(pixels, j->out, size);
	j->size = size;
	sc_done(&in);
}

static struct sc_out pixels_write(struct sc_job *j)
{
	struct sc_out o = sc_new(j, GH_HEADER, SC_MSB8);
	u8 *pixels = sc_alloc(j, 2 * j->n);

	sc_tiles_to_pixels(j->src, pixels, j->n);
	for (u32 i = 0; i < 2 * j->n;) {
		u32 v = pixels[i], n = 1;

		while (i + n < 2 * j->n && pixels[i + n] == v)
			n++;
		i += n;
		sc_wbits(&o, v, 4);
		for (n--; n > 0;) {
			u32 part = sc_min(n, 16);

			sc_wbits(&o, v << 4 | (part - 1), 8);
			n -= part;
		}
	}
	return o;
}

/* ------------------- Method 2: zero pieces of bitplanes ------------- */

/*
 * Each bitplane of a tile is cut into pieces of 1, 2 or 4 bytes; a bit tells
 * whether the piece is zero. The 16 colors can be permuted to multiply the
 * zeros.
 */
#define PERMUTED 0x80u
static const u32 plane_at[4] = { 0x00, 0x10, 0x01, 0x11 };

static void planes_read(struct sc_job *j, u32 size)
{
	struct sc_in in = sc_open(j, GH_HEADER, SC_LSB8);
	u32 conf = sc_u8(&in), chunk = conf & 0x7f;
	u8 *data = sc_alloc(j, size), *pixels, color[16];

	if (size % TILE || (chunk != 1 && chunk != 2 && chunk != 4))
		sc_fail(j);
	if (conf & PERMUTED)
		for (u32 k = 0; k < 16; k += 2) {
			u32 b = sc_u8(&in);

			color[k] = (u8)(b >> 4);
			color[k + 1] = b & 15;
		}
	for (u32 t = 0; t < size; t += TILE)
		for (u32 k = 0; k < 4; k++)
			for (u32 row = 0; row < 8; row += chunk)
				if (sc_bit(&in))
					for (u32 r = 0; r < chunk; r++)
						data[t + plane_at[k] +
						     2 * (row + r)] =
							(u8)sc_u8(&in);
	if (conf & PERMUTED) {
		pixels = sc_alloc(j, 2 * size);
		sc_tiles_to_pixels(data, pixels, size);
		for (u32 i = 0; i < 2 * size; i++)
			pixels[i] = color[pixels[i]];
		sc_tiles_from_pixels(pixels, data, size);
	}
	memcpy(j->out, data, size);
	j->size = size;
	sc_done(&in);
}

/*
 * zeros[t][set]: number of pieces of 1 << t rows that use only the colors of
 * the set. A bitplane is zero where all the colors have this bit at 0.
 */
struct colors {
	u32 *zeros[3];
	u32 size;
	u8 color[16]; /* best permutation: value written -> color */
	u32 cost, chunk;
	int moved;
};

static int colors_try(struct colors *c, const u8 *color, int moved)
{
	/* bytes per tile */
	static const u32 without_zeros[3] = { 36, 34, 33 };
	u32 absent[4] = { 0, 0, 0, 0 };
	int better = 0;

	for (u32 k = 0; k < 16; k++)
		for (u32 plane = 0; plane < 4; plane++)
			if (!(k >> plane & 1))
				absent[plane] |= 1u << color[k];
	for (u32 t = 0; t < 3; t++) {
		u32 zeros = 0, cost;

		for (u32 plane = 0; plane < 4; plane++)
			zeros += c->zeros[t][absent[plane]];
		cost = c->size / TILE * without_zeros[t] - (zeros << t) +
		       (moved ? 8 : 0);
		if (cost < c->cost) {
			c->cost = cost;
			c->chunk = 1u << t;
			c->moved = moved;
			memcpy(c->color, color, 16);
			better = 1;
		}
	}
	return better;
}

static void count_colors(struct sc_job *j, struct colors *c, const u8 *pixels,
			 u32 *freq)
{
	for (u32 t = 0; t < 3; t++) {
		c->zeros[t] = sc_alloc(j, 0x10000 * sizeof(*c->zeros[t]));
		for (u32 i = 0; i < 2 * j->n; i += 8u << t) {
			u32 set = 0;

			for (u32 k = 0; k < 8u << t; k++)
				set |= 1u << pixels[i + k];
			c->zeros[t][set]++;
		}
		/* Adds to each set the count of its subsets. */
		for (u32 bit = 1; bit < 0x10000; bit <<= 1)
			for (u32 set = 0; set < 0x10000; set++)
				if (set & bit)
					c->zeros[t][set] +=
						c->zeros[t][set ^ bit];
	}
	memset(freq, 0, 16 * sizeof(*freq));
	for (u32 i = 0; i < 2 * j->n; i++)
		freq[pixels[i]]++;
}

static void swap_colors(u8 *a, u32 x, u32 y)
{
	u8 t = a[x];

	a[x] = a[y];
	a[y] = t;
}

/*
 * Local search: two swaps at a time, as long as it improves the result.
 */
static void choose_colors(struct colors *c, const u32 *freq)
{
	/*
	 * Start: the most frequent colors get the values with the fewest
	 * bits set.
	 */
	static const u8 rank_to_value[16] = { 0, 1,  2,	 4, 8,	3,  5,	6,
					      9, 10, 12, 7, 11, 13, 14, 15 };
	u8 color[16], sorted[16];
	int better;

	for (u32 k = 0; k < 16; k++)
		color[k] = (u8)k;
	colors_try(c, color, 0);
	for (u32 k = 0; k < 16; k++) {
		u32 a = k;

		for (; a > 0 && freq[sorted[a - 1]] < freq[k]; a--)
			sorted[a] = sorted[a - 1];
		sorted[a] = (u8)k;
	}
	for (u32 k = 0; k < 16; k++)
		color[rank_to_value[k]] = sorted[k];
	colors_try(c, color, 1);
	do {
		better = 0;
		memcpy(color, c->color, 16);
		for (u32 a = 0; a < 16; a++)
			for (u32 b = a + 1; b < 16; b++) {
				swap_colors(color, a, b);
				for (u32 x = a; x < 16; x++)
					for (u32 y = x; y < 16; y++) {
						swap_colors(color, x, y);
						better |=
							colors_try(c, color, 1);
						swap_colors(color, x, y);
					}
				swap_colors(color, a, b);
			}
	} while (better);
}

static struct sc_out planes_write(struct sc_job *j)
{
	struct sc_out o = sc_new(j, GH_HEADER, SC_LSB8);
	u8 *data = sc_alloc(j, j->n), *pixels = sc_alloc(j, 2 * j->n),
	   value[16];
	u32 freq[16];
	struct colors c;

	memset(&c, 0, sizeof(c));
	c.size = j->n;
	c.cost = SC_NIL;
	memcpy(data, j->src, j->n);
	sc_tiles_to_pixels(data, pixels, j->n);
	count_colors(j, &c, pixels, freq);
	choose_colors(&c, freq);
	sc_w8(&o, c.chunk | (c.moved ? PERMUTED : 0));
	if (c.moved) {
		for (u32 k = 0; k < 16; k++)
			value[c.color[k]] = (u8)k;
		for (u32 k = 0; k < 16; k += 2)
			sc_w8(&o, (u32)c.color[k] << 4 | c.color[k + 1]);
		for (u32 i = 0; i < 2 * j->n; i++)
			pixels[i] = value[pixels[i]];
		sc_tiles_from_pixels(pixels, data, j->n);
	}
	for (u32 t = 0; t < j->n; t += TILE)
		for (u32 k = 0; k < 4; k++)
			for (u32 row = 0; row < 8; row += c.chunk) {
				const u8 *s = data + t + plane_at[k] + 2 * row;
				u32 any = 0;

				for (u32 r = 0; r < c.chunk; r++)
					any |= s[2 * r];
				sc_wbit(&o, any != 0);
				for (u32 r = 0; any && r < c.chunk; r++)
					sc_w8(&o, s[2 * r]);
			}
	return o;
}

/* ------------------- Method 4: three forms of copies ---------------- */

static void lz_read(struct sc_job *j)
{
	struct sc_in in = sc_open(j, GH_HEADER, SC_LSB8);

	while (sc_more(j)) {
		u32 n, b, dist;

		if (sc_bit(&in)) {
			sc_put(j, sc_u8(&in));
		} else if (!sc_bit(&in)) {
			n = sc_bits(&in, 2) + 3;
			sc_copy(j, sc_u8(&in), n);
		} else {
			dist = sc_u8(&in);
			b = sc_u8(&in);
			dist |= (b >> 3) << 8;
			sc_copy(j, dist, b & 7 ? (b & 7) + 2 : sc_u8(&in) + 1);
		}
	}
	sc_done(&in);
}

static struct sc_out lz_write(struct sc_job *j)
{
	enum { LITERAL, NEAR, FAR, LONG };
	static const struct sc_cmd cmds[] = {
		SC_BYTES(LITERAL, 1, 1, 9, 0),
		SC_COPIES(NEAR, 3, 6, 12, 0xff),
		SC_COPIES(FAR, 3, 9, 18, 0x1fff),
		SC_COPIES(LONG, 1, 0x100, 26, 0x1fff),
	};
	struct sc_out o = sc_new(j, GH_HEADER, SC_LSB8);
	struct sc_plan p;
	struct sc_step c;

	sc_plan_simple(&p, j, 0, cmds, SC_COUNT(cmds));
	while (sc_plan_next(&p, &c)) {
		sc_wbit(&o, c.tag == LITERAL);
		if (c.tag == LITERAL) {
			sc_w8(&o, p.s[c.at]);
		} else if (c.tag == NEAR) {
			sc_wbits(&o, c.len - 3, 3);
			sc_w8(&o, c.dist);
		} else {
			sc_wbit(&o, 1);
			sc_w8(&o, c.dist);
			sc_w8(&o, (c.dist >> 8) << 3 |
					  (c.tag == FAR ? c.len - 2 : 0));
			if (c.tag == LONG)
				sc_w8(&o, c.len - 1);
		}
	}
	return o;
}

/* --------------------------------- choice --------------------------- */

void sc_gun_hazard_decode(struct sc_job *j)
{
	const struct gun_hazard *f = j->param;
	struct sc_in in = sc_open(j, 0, 0);
	u32 method = sc_u8(&in) & 0x1f, size = sc_u16(&in);

	if (method >= f->methods)
		sc_fail(j);
	sc_expect16(j, size);
	switch (method) {
	case STORED:
		sc_raw(&in, j->limit);
		sc_done(&in);
		break;
	case PIXELS:
		pixels_read(j, j->limit);
		break;
	case PLANES:
		planes_read(j, j->limit);
		break;
	case LZSS:
	case TILES_LZSS:
		j->param = &sc_gun_hazard_3;
		sc_lzss_decode(j);
		break;
	default:
		lz_read(j);
		break;
	}
	if (method == TILES_LZSS || method == TILES_LZ)
		sc_tiles_unpack(j->out, j->size, SC_TILE_ROWS);
}

static void offer(struct sc_job *j, struct sc_out o, u32 method)
{
	const struct gun_hazard *f = j->param;

	o.p[0] = (u8)(f->mark | method);
	sc_set16(o.p + 1, j->n);
	sc_offer(j, &o);
}

void sc_gun_hazard_encode(struct sc_job *j)
{
	const struct gun_hazard *f = j->param;
	int tiles = j->n % TILE == 0;
	struct sc_out o = sc_new(j, GH_HEADER, 0);
	u8 *packed;

	sc_wn(&o, j->src, j->n);
	offer(j, o, STORED);
	if (tiles) {
		offer(j, pixels_write(j), PIXELS);
		offer(j, planes_write(j), PLANES);
	}
	offer(j, sc_lzss_pack(j, &sc_gun_hazard_3), LZSS);
	if (f->methods > LZ)
		offer(j, lz_write(j), LZ);
	if (f->methods > TILES_LZ && tiles) {
		packed = sc_alloc(j, j->n);
		sc_tiles_pack(j->src, packed, j->n, SC_TILE_ROWS);
		j->src = packed;
		offer(j, sc_lzss_pack(j, &sc_gun_hazard_3), TILES_LZSS);
		offer(j, lz_write(j), TILES_LZ);
	}
}
