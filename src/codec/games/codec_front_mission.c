/*
 * codec_front_mission.c - 4bpp tiles of Front Mission.
 *
 * The block starts with the number of tiles (0 = 256), followed by a bit
 * stream. Each tile uses the shortest of six methods, and stores its 64 pixels
 * by rows or by columns. Format established from the routine of the game
 * ($C1:0650).
 */
#include <string.h>

#include "codec/sfc_formats.h"

#define PIXELS 64u
#define TILE 32u
#define SLOTS 16u

enum { RECENT, RANKS, MARKED, RUNS, STEPS, RANK_STEPS, METHODS };

/* Bits of a color number when the tile uses n colors. */
static u32 rank_bits(u32 n)
{
	return n < 2 ? 1 : sc_width(n - 1);
}

/* Is there an unused code left, which then announces a run? */
static u32 has_spare(u32 n)
{
	return n < 1u << rank_bits(n);
}

/* Shortest useful run, for the two methods that compute it. */
static u32 recent_run(u32 k, u32 bits)
{
	return (6 + bits + 3 * k - 1) / k;
}

static u32 ranks_run(u32 k)
{
	return (5 + 2 * k) / k;
}

/* Colors already seen, replaced by age (RECENT). */
struct recent {
	u8 rank[SLOTS];
	u32 age[SLOTS];
	u32 slots, clock;
};

static void recent_open(struct recent *r, u32 colors, u32 k)
{
	for (u32 i = 0; i < colors; i++)
		r->rank[i] = (u8)i; /* the rest keeps its previous contents */
	memset(r->age, 0, sizeof(r->age));
	r->slots = (1u << k) - 1;
	r->clock = 0;
}

static u32 recent_insert(struct recent *r, u32 rank)
{
	u32 oldest = 0;

	for (u32 i = 1; i < r->slots; i++)
		if (r->age[i] < r->age[oldest])
			oldest = i;
	r->rank[oldest] = (u8)rank;
	r->age[oldest] = ++r->clock;
	return oldest;
}

static u32 recent_use(struct recent *r, u32 slot)
{
	r->age[slot] = ++r->clock;
	return r->rank[slot];
}

/* ------------------------------ decoder ------------------------------ */

struct reader {
	struct sc_in in;
	struct recent recent;
	u8 color[256]; /* colors of the tile, by number */
	u8 pixel[PIXELS];
	u32 n;
};

static void put(struct reader *r, u32 color, u32 times)
{
	if (times > PIXELS - r->n)
		sc_fail(r->in.j);
	while (times-- > 0)
		r->pixel[r->n++] = color & 15;
}

/* Colors used: one bit each. */
static u32 read_colors(struct reader *r)
{
	u32 set = sc_bits(&r->in, 16), n = 0;

	memset(r->color, 0, sizeof(r->color));
	for (u32 c = 0; c < 16; c++)
		if (set >> c & 1)
			r->color[n++] = (u8)c;
	if (n == 0)
		sc_fail(r->in.j);
	return n;
}

static void read_recent(struct reader *r, u32 colors, u32 k)
{
	u32 bits = rank_bits(colors), shortest = recent_run(k, bits);

	recent_open(&r->recent, colors, k);
	while (r->n < PIXELS) {
		u32 slot = sc_bits(&r->in, k), times = 1;

		if (slot == r->recent.slots) {
			u32 rank = sc_bits(&r->in, bits);

			if (rank == (1u << bits) - 1 && has_spare(colors)) {
				times = sc_bits(&r->in, 6) + shortest;
				slot = sc_bits(&r->in, k);
			} else {
				slot = recent_insert(&r->recent, rank);
			}
		}
		put(r, r->color[recent_use(&r->recent, slot)], times);
	}
}

static void read_ranks(struct reader *r, u32 colors, u32 k)
{
	u32 spare = has_spare(colors);

	while (r->n < PIXELS) {
		u32 v = sc_bits(&r->in, k), times = 1;

		if (v == 0 && spare) {
			times = sc_bits(&r->in, 6 - k) + ranks_run(k);
			v = sc_bits(&r->in, k);
			if (v == 0)
				sc_fail(r->in.j);
		}
		put(r, r->color[v - spare], times);
	}
}

static void read_marked(struct reader *r, u32 k)
{
	u32 mark = sc_bits(&r->in, 4);

	while (r->n < PIXELS) {
		u32 c = sc_bits(&r->in, 4), times = 1;

		if (c == mark) {
			times = sc_bits(&r->in, k);
			if (times == 0) {
				times = sc_bits(&r->in, k) + 5;
				c = sc_bits(&r->in, 4);
			}
		}
		put(r, c, times);
	}
}

/* STEPS and RANK_STEPS: each value is close to the previous one. */
static void read_steps(struct reader *r, u32 k, u32 usual)
{
	u32 v = 0;

	while (r->n < PIXELS) {
		u32 step = sc_bits(&r->in, 2), times = 1;

		if (step != 3)
			v = (v + step - 1) & 0xff;
		else if (!sc_bit(&r->in))
			v = usual;
		else if (!sc_bit(&r->in))
			v = sc_bits(&r->in, 4);
		else
			times = sc_bits(&r->in, k) + 2;
		put(r, r->color[v], times);
	}
}

static int
read_tile(struct reader *r) /* returns 1 if the pixels are in columns */
{
	u32 method = sc_bits(&r->in, 3), colors = 0, columns, k, usual;

	r->n = 0;
	if (method == RECENT || method == RANKS)
		colors = read_colors(r);
	columns = sc_bit(&r->in);
	k = sc_bits(&r->in, 2);

	switch (method) {
	case RECENT:
		read_recent(r, colors, k + 1);
		break;
	case RANKS:
		read_ranks(r, colors, k + 1);
		break;
	case MARKED:
		read_marked(r, k + 2);
		break;
	case RUNS:
		while (r->n < PIXELS) {
			u32 c = sc_bits(&r->in, 4);

			put(r, c, sc_bits(&r->in, k + 2) + 1);
		}
		break;
	case STEPS:
		for (u32 i = 0; i < 256; i++)
			r->color[i] = i & 15;
		usual = sc_bits(&r->in, 4);
		read_steps(r, k + 2, usual);
		break;
	case RANK_STEPS:
		usual = sc_bits(&r->in, 4);
		colors = sc_bits(&r->in, 4);
		if (colors == 0)
			sc_fail(r->in.j);
		memset(r->color, 0, sizeof(r->color));
		for (u32 i = 0; i < colors; i++)
			r->color[i] = (u8)sc_bits(&r->in, 4);
		read_steps(r, k + 2, usual);
		break;
	default:
		sc_fail(r->in.j);
	}
	return columns != 0;
}

/* Swaps rows and columns. */
static void transpose(const u8 *from, u8 *to)
{
	for (u32 i = 0; i < PIXELS; i++)
		to[i] = from[i % 8 * 8 + i / 8];
}

void sc_front_mission_tiles_decode(struct sc_job *j)
{
	struct reader *r = sc_alloc(j, sizeof(*r));
	u8 turned[PIXELS];
	u32 count;

	r->in = sc_open(j, 0, SC_LSB8);
	count = sc_u8(&r->in);
	sc_expect(j, (count ? count : 256) * TILE);
	while (sc_more(j)) {
		int columns = read_tile(r);

		if (columns)
			transpose(r->pixel, turned);
		sc_tiles_from_pixels(columns ? turned : r->pixel,
				     j->out + j->size, TILE);
		j->size += TILE;
	}
	sc_done(&r->in);
}

/* ------------------------------ encoder ------------------------------ */

struct code { /* bits of a tile, one per byte */
	u32 n;
	u8 bit[1024];
};

static void add(struct code *c, u32 v, u32 bits)
{
	while (bits-- > 0)
		c->bit[c->n++] = v >> bits & 1;
}

struct writer {
	u32 method, k, usual;
	const u8 *pixel; /* colors, in the chosen order */
	u8 rank[16]; /* number of each color */
	u8 color[16]; /* color of each number */
	u32 colors;
	struct code code, best;
};

/* A possible command: `len` pixels, any number between min and max. */
struct option {
	enum { ONE, NEAR, USUAL, ANY, REPEAT, LONG_REPEAT } kind;
	u32 min, max, cost;
};

/* Value of pixel i for the neighborhood methods: color or number. */
static u32 value(const struct writer *w, u32 i)
{
	return w->method == STEPS ? w->pixel[i] : w->rank[w->pixel[i]];
}

/* Difference with the previous value, plus 1: 0 to 2 if it can be encoded. */
static u32 step_of(const struct writer *w, u32 i)
{
	u32 step = value(w, i) - (i ? value(w, i - 1) : 0) + 1;

	return w->method == STEPS ? step & 15 : step;
}

static u32 options(const struct writer *w, u32 i, struct option *o)
{
	u32 k = w->k, n = 0;

	switch (w->method) {
	case RANKS:
		o[n++] = (struct option){ ONE, 1, 1, k };
		if (has_spare(w->colors))
			o[n++] = (struct option){ REPEAT, ranks_run(k),
						  ranks_run(k) +
							  (1u << (6 - k)) - 1,
						  6 + k };
		break;
	case MARKED:
		if (w->pixel[i] == w->usual)
			o[n++] = (struct option){ REPEAT, 1, (1u << k) - 1,
						  4 + k };
		else
			o[n++] = (struct option){ ONE, 1, 1, 4 };
		o[n++] = (struct option){ LONG_REPEAT, 5, (1u << k) + 4,
					  8 + 2 * k };
		break;
	case RUNS:
		o[n++] = (struct option){ REPEAT, 1, 1u << k, 4 + k };
		break;
	default:
		if (step_of(w, i) < 3)
			o[n++] = (struct option){ NEAR, 1, 1, 2 };
		if (value(w, i) == w->usual)
			o[n++] = (struct option){ USUAL, 1, 1, 3 };
		o[n++] = (struct option){ ANY, 1, 1, 8 };
		if (value(w, i) == (i ? value(w, i - 1) : 0))
			o[n++] = (struct option){ REPEAT, 2, (1u << k) + 1,
						  4 + k };
		break;
	}
	return n;
}

static void write_option(struct writer *w, u32 i, const struct option *o,
			 u32 len)
{
	struct code *c = &w->code;
	u32 k = w->k, color = w->pixel[i];

	switch (w->method) {
	case RANKS:
		if (o->kind == REPEAT) {
			add(c, 0, k);
			add(c, len - o->min, 6 - k);
		}
		add(c, w->rank[color] + has_spare(w->colors), k);
		break;
	case MARKED:
		if (o->kind == LONG_REPEAT) {
			add(c, w->usual, 4);
			add(c, 0, k);
			add(c, len - 5, k);
		}
		add(c, color, 4);
		if (o->kind == REPEAT)
			add(c, len, k);
		break;
	case RUNS:
		add(c, color, 4);
		add(c, len - 1, k);
		break;
	default:
		if (o->kind == NEAR) {
			add(c, step_of(w, i), 2);
		} else if (o->kind == USUAL) {
			add(c, 6, 3);
		} else if (o->kind == ANY) {
			add(c, 14, 4);
			add(c, value(w, i), 4);
		} else {
			add(c, 15, 4);
			add(c, len - 2, k);
		}
		break;
	}
}

/* Best sequence of commands, from the end to the start. */
static void write_best(struct writer *w)
{
	u32 cost[PIXELS + 1], length[PIXELS], same = 0;
	struct option chosen[PIXELS], o[4];

	cost[PIXELS] = 0;
	for (u32 i = PIXELS; i-- > 0;) {
		u32 n = options(w, i, o);

		same = i + 1 < PIXELS && w->pixel[i + 1] == w->pixel[i] ?
			       same + 1 :
			       1;
		cost[i] = SC_NIL;
		for (u32 a = 0; a < n; a++)
			for (u32 len = o[a].min; len <= sc_min(o[a].max, same);
			     len++)
				if (o[a].cost + cost[i + len] < cost[i]) {
					cost[i] = o[a].cost + cost[i + len];
					length[i] = len;
					chosen[i] = o[a];
				}
	}
	for (u32 i = 0; i < PIXELS; i += length[i])
		write_option(w, i, &chosen[i], length[i]);
}

/*
 * RECENT depends on everything that comes before: the most profitable command
 * is taken at each step.
 */
static void write_recent(struct writer *w)
{
	u32 k = w->k, bits = rank_bits(w->colors),
	    shortest = recent_run(k, bits);
	struct recent r;
	struct code *c = &w->code;

	/* unknown contents: never rely on them */
	memset(r.rank, 0xff, sizeof(r.rank));
	recent_open(&r, w->colors, k);
	for (u32 i = 0; i < PIXELS;) {
		u32 rank = w->rank[w->pixel[i]], slot = 0, len = 1;

		while (slot < r.slots && r.rank[slot] != rank)
			slot++;
		while (i + len < PIXELS && w->pixel[i + len] == w->pixel[i])
			len++;
		if (slot == r.slots) {
			add(c, slot, k);
			add(c, rank, bits);
			slot = recent_insert(&r, rank);
			len = 1;
		} else if (has_spare(w->colors) && len >= shortest &&
			   len * k > 2 * k + bits + 6) {
			len = sc_min(len, shortest + 63);
			add(c, r.slots, k);
			add(c, (1u << bits) - 1, bits);
			add(c, len - shortest, 6);
			add(c, slot, k);
		} else {
			add(c, slot, k);
			len = 1;
		}
		recent_use(&r, slot);
		i += len;
	}
}

static void try_method(struct writer *w, u32 method, u32 columns, u32 field,
		       u32 usual)
{
	struct code *c = &w->code;
	int listed = method == RECENT || method == RANKS;

	w->method = method;
	w->k = field + (listed ? 1 : 2);
	w->usual = usual;
	if (method == RANKS && w->k < rank_bits(w->colors))
		return; /* numbers too large */
	if (method == RANK_STEPS && w->colors > 15)
		return;
	c->n = 0;
	add(c, method, 3);
	if (listed) {
		u32 set = 0;

		for (u32 i = 0; i < w->colors; i++)
			set |= 1u << w->color[i];
		add(c, set, 16);
	}
	add(c, columns, 1);
	add(c, field, 2);
	if (method == MARKED || method >= STEPS)
		add(c, usual, 4);
	if (method == RANK_STEPS) {
		add(c, w->colors, 4);
		for (u32 i = 0; i < w->colors; i++)
			add(c, w->color[i], 4);
	}
	if (method == RECENT)
		write_recent(w);
	else
		write_best(w);
	if (w->best.n == 0 || c->n < w->best.n)
		w->best = *c;
}

static void set_order(struct writer *w, const u8 *order)
{
	for (u32 i = 0; i < w->colors; i++) {
		w->color[i] = order[i];
		w->rank[order[i]] = (u8)i;
	}
}

/*
 * One of the four rearrangements of colors a to b: swap of the ends, reversal,
 * or move from one end to the other.
 */
static void rearrange(const u8 *order, u8 *trial, u32 a, u32 b, u32 kind)
{
	memcpy(trial, order, 16);
	if (kind == 1) {
		for (u32 i = a; i <= b; i++)
			trial[i] = order[a + b - i];
		return;
	}
	if (kind == 2)
		memcpy(trial + a, order + a + 1, b - a);
	if (kind == 3)
		memcpy(trial + a + 1, order + a, b - a);
	if (kind != 2)
		trial[a] = order[b];
	if (kind != 3)
		trial[b] = order[a];
}

/*
 * Number of neighboring colors, in the tile, that are also neighbors in this
 * order.
 */
static u32 neighbours(u32 pairs[16][16], const u8 *order, u32 n)
{
	u32 sum = 0;

	for (u32 i = 1; i < n; i++)
		sum += pairs[order[i - 1]][order[i]];
	return sum;
}

/*
 * RANK_STEPS transmits its colors in a free order, and moves by one rank in it
 * at low cost: two colors that often follow each other in the tile are better
 * off as neighbors. The order is improved by swaps, reversals and moves, as
 * long as this increases the number of neighbors.
 */
static void order_colors(const struct writer *w, u8 *order)
{
	u32 pairs[16][16] = { { 0 } }, n = w->colors, best;
	int better = 1;

	for (u32 i = 1; i < PIXELS; i++)
		if (w->pixel[i] != w->pixel[i - 1]) {
			pairs[w->pixel[i]][w->pixel[i - 1]]++;
			pairs[w->pixel[i - 1]][w->pixel[i]]++;
		}
	best = neighbours(pairs, order, n);
	while (better) {
		better = 0;
		/* Each pair a < b, with each of the four rearrangements. */
		for (u32 k = 0; k < 4 * n * n; k++) {
			u32 a = k / (4 * n), b = k / 4 % n, sum;
			u8 trial[16];

			if (a >= b)
				continue;
			rearrange(order, trial, a, b, k % 4);
			sum = neighbours(pairs, trial, n);
			if (sum > best) {
				best = sum;
				memcpy(order, trial, sizeof(trial));
				better = 1;
			}
		}
	}
}

static void write_tile(struct writer *w, const u8 *pixel)
{
	u8 turned[PIXELS], used[16] = { 0 }, plain[16] = { 0 }, order[16];

	for (u32 i = 0; i < PIXELS; i++)
		used[pixel[i]] = 1;
	w->colors = 0;
	for (u32 c = 0; c < 16; c++)
		if (used[c]) {
			plain[w->colors] = (u8)c;
			w->color[w->colors] = (u8)c;
			w->rank[c] = (u8)w->colors++;
		}
	transpose(pixel, turned);
	w->best.n = 0;
	for (u32 columns = 0; columns < 2; columns++) {
		w->pixel = columns ? turned : pixel;
		for (u32 field = 0; field < 4; field++) {
			try_method(w, RECENT, columns, field, 0);
			try_method(w, RANKS, columns, field, 0);
			try_method(w, RUNS, columns, field, 0);
			for (u32 i = 0; i < w->colors; i++) {
				try_method(w, MARKED, columns, field,
					   w->color[i]);
				try_method(w, STEPS, columns, field,
					   w->color[i]);
				try_method(w, RANK_STEPS, columns, field, i);
			}
		}
		memcpy(order, plain, sizeof(order));
		order_colors(w, order);
		set_order(w, order);
		for (u32 field = 0; field < 4; field++)
			for (u32 i = 0; i < w->colors; i++)
				try_method(w, RANK_STEPS, columns, field, i);
		set_order(w, plain);
	}
}

void sc_front_mission_tiles_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, 0, SC_LSB8);
	struct writer *w = sc_alloc(j, sizeof(*w));
	u8 pixel[PIXELS];

	sc_w8(&o, j->n / TILE); /* 256 is written 0 */
	for (u32 at = 0; at < j->n; at += TILE) {
		sc_tiles_to_pixels(j->src + at, pixel, TILE);
		write_tile(w, pixel);
		for (u32 i = 0; i < w->best.n; i++)
			sc_wbit(&o, w->best.bit[i]);
	}
	sc_offer(j, &o);
}
