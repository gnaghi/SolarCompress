/*
 * codec_sfc_huff.c - formats with Huffman (or Shannon-Fano) codes computed for
 * each block.
 *
 * The cost of a command depends on the codes, which depend on the commands
 * chosen: the encoder chooses the commands, computes the codes, and starts
 * again with their real costs as long as the result gets shorter.
 */
#include <string.h>

#include "codec/sfc_formats.h"

/* ================================================================== */
/* Common alphabet: bytes, and copy lengths */
/* ================================================================== */

#define COPY_MIN 3u
#define SYMBOLS 0x200u /* 0x100 bytes, then lengths from COPY_MIN */
#define LENGTH_SYMBOL(len) ((len) - COPY_MIN + 0x100)
#define DIST_MAX 16u
#define PATIENCE 4u /* tries without progress before giving up */
#define FORBIDDEN 0xffffu /* cost of a symbol not to be used */

struct pack {
	struct sc_job *j;
	const u8 *s; /* source */
	u32 n, longest; /* size, and longest copy */
	const struct sc_range *dist; /* distance ranges */
	u32 ndist;
	struct {
		u32 len, dist;
	} *match; /* [position * ndist + range] */
	u32 symbol_cost[SYMBOLS];
	u32 dist_cost[DIST_MAX];
	/* Best command at each position; len = 1 for a byte. */
	struct {
		u32 cost, len, dist;
	} *best;
	u32 symbol_count[SYMBOLS];
	u32 dist_count[DIST_MAX];
	u8 banned[SYMBOLS];
};

/*
 * Records the longest copy of each range. The search starts from the farthest
 * one: a near copy that is the longest there is also the longest in the
 * previous ranges.
 */
static void pack_hook(struct sc_plan *p, u32 i, void *user)
{
	struct pack *k = user;
	u32 len = 0, src = 0;

	for (u32 d = k->ndist; d-- > 0;) {
		if (d + 1 == k->ndist || (len && i - src > k->dist[d].max))
			len = sc_plan_longest(p, i, k->dist[d].max, &src);
		if (len >= COPY_MIN) {
			k->match[(i - p->start) * k->ndist + d].len =
				sc_min(len, k->longest);
			k->match[(i - p->start) * k->ndist + d].dist = i - src;
		}
	}
}

/* A lone symbol needs no bits. */
static void lone_symbol(struct sc_huff *h)
{
	if (h->n == 1)
		h->bits[h->word[0]] = 0;
}

static void huff_costs(u32 *cost, u32 n, const struct sc_huff *h, u32 absent)
{
	for (u32 i = 0; i < n; i++)
		cost[i] = h->bits[i] ? h->bits[i] : absent;
	if (h->n == 1)
		cost[h->word[0]] = h->bits[h->word[0]];
}

/* `pad` zeros precede the source; copies can draw from them. */
static struct pack *pack_new(struct sc_job *j, u32 pad, u32 longest,
			     const struct sc_range *dist, u32 ndist)
{
	static const struct sc_cmd literal = {
		.src = SC_LITERAL, .min = 1, .max = 1, .cost = 1
	};
	struct pack *k = sc_alloc(j, sizeof(*k));
	struct sc_plan p;

	k->j = j;
	k->s = j->src;
	k->n = j->n;
	k->longest = longest;
	k->dist = dist;
	k->ndist = ndist;
	k->match = sc_alloc(j, (size_t)j->n * ndist * sizeof(*k->match));
	k->best = sc_alloc(j, (j->n + 1) * sizeof(*k->best));
	sc_plan_init(&p, j, j->src, j->n, pad, 0);
	sc_plan_add(&p, &literal, 1);
	p.hook = pack_hook;
	p.user = k;
	sc_plan_solve(&p);
	return k;
}

/*
 * Starting costs for [from, to): single bytes, and `copy` bits for a length.
 */
static void pack_start(struct pack *k, u32 from, u32 to, u32 copy,
		       u32 dist_code)
{
	struct sc_huff h;

	memset(k->symbol_count, 0, sizeof(k->symbol_count));
	for (u32 i = from; i < to; i++)
		k->symbol_count[k->s[i]]++;
	sc_huff_build(k->j, &h, k->symbol_count, 0x100, SC_HUFF_BITS);
	lone_symbol(&h);
	huff_costs(k->symbol_cost, SYMBOLS, &h, copy);
	memset(k->banned, 0, sizeof(k->banned));
	for (u32 d = 0; d < k->ndist; d++)
		k->dist_cost[d] = k->dist[d].bits + dist_code;
}

/*
 * The result depends on the start: several are tried, each until PATIENCE tries
 * without progress (vain, kept up to date by the caller). Returns 0 at the end.
 */
struct search {
	u32 start, vain;
};

static int pack_again(struct pack *k, u32 from, u32 to, u32 dist_code,
		      struct search *t)
{
	static const u32 copy[] = { 18, 9 };

	if (t->start == 0 || t->vain == PATIENCE) {
		if (t->start == SC_COUNT(copy))
			return 0;
		pack_start(k, from, to, copy[t->start++], dist_code);
		t->vain = 0;
	}
	return 1;
}

/*
 * The cheapest distance among those that offer more than `done` bytes at i;
 * *top receives the length offered, 0 if there is none.
 */
static u32 cheapest_dist(const struct pack *k, u32 i, u32 most, u32 done,
			 u32 *top)
{
	const u32 *cost = k->dist_cost;
	u32 best = 0;

	*top = 0;
	for (u32 a = 0; a < k->ndist; a++) {
		u32 reach = sc_min(k->match[i * k->ndist + a].len, most);

		if (reach > done && (*top == 0 || cost[a] < cost[best] ||
				     (cost[a] == cost[best] && reach > *top))) {
			best = a;
			*top = reach;
		}
	}
	return best;
}

/*
 * Best command at i. For each length, the cheapest distance among those that
 * reach it is used up to the longest copy it offers.
 */
static void pack_step(struct pack *k, u32 i, u32 to)
{
	u32 cost = k->symbol_cost[k->s[i]] + k->best[i + 1].cost, len = 1,
	    dist = 0, done = COPY_MIN - 1, top;

	for (;;) {
		u32 d = cheapest_dist(k, i, to - i, done, &top);

		if (top == 0)
			break;
		while (done < top) {
			u32 c;

			done++;
			c = k->dist_cost[d] +
			    k->symbol_cost[LENGTH_SYMBOL(done)] +
			    k->best[i + done].cost;
			if (c < cost) {
				cost = c;
				len = done;
				dist = k->match[i * k->ndist + d].dist;
			}
		}
	}
	k->best[i].cost = cost;
	k->best[i].len = len;
	k->best[i].dist = dist;
}

/* Chooses the commands of [from, to) and counts the symbols. */
static void pack_choose(struct pack *k, u32 from, u32 to)
{
	for (u32 s = 0; s < SYMBOLS; s++)
		if (k->banned[s])
			k->symbol_cost[s] = FORBIDDEN;
	k->best[to].cost = 0;
	for (u32 i = to; i-- > from;)
		pack_step(k, i, to);
	memset(k->symbol_count, 0, sizeof(k->symbol_count));
	memset(k->dist_count, 0, sizeof(k->dist_count));
	for (u32 i = from; i < to; i += k->best[i].len) {
		const struct sc_range *d;

		if (k->best[i].len == 1) {
			k->symbol_count[k->s[i]]++;
			continue;
		}
		k->symbol_count[LENGTH_SYMBOL(k->best[i].len)]++;
		d = sc_range_of(k->dist, k->ndist, k->best[i].dist);
		k->dist_count[d - k->dist]++;
	}
}

/*
 * Like pack_choose on the whole source, with at most `limit` different symbols:
 * the least used lengths are forbidden until that is enough.
 */
static u32 pack_choose_within(struct pack *k, u32 limit)
{
	for (;;) {
		u32 used = 0;

		pack_choose(k, 0, k->n);
		for (u32 s = 0; s < SYMBOLS; s++)
			used += k->symbol_count[s] != 0;
		if (used <= limit)
			return used;
		for (; used > limit; used--) {
			u32 rare = 0;

			for (u32 s = 0x100; s < SYMBOLS; s++)
				if (k->symbol_count[s] &&
				    (!rare || k->symbol_count[s] <
						      k->symbol_count[rare]))
					rare = s;
			k->symbol_count[rare] = 0;
			k->banned[rare] = 1;
		}
	}
}

/* Writes the commands, without their variable distance codes. */
static void pack_write(const struct pack *k, struct sc_out *o,
		       const struct sc_huff *h)
{
	for (u32 i = 0; i < k->n; i += k->best[i].len) {
		if (k->best[i].len == 1) {
			sc_huff_write(o, h, k->s[i]);
		} else {
			sc_huff_write(o, h, LENGTH_SYMBOL(k->best[i].len));
			sc_wrange(o, o, k->dist, k->ndist, k->best[i].dist);
		}
	}
}

/* ================================================================== */
/* Trees transmitted branch by branch */
/* ================================================================== */

#define NODE SC_HUFF_MAX /* numbers >= NODE: nodes; others: leaves */
struct tree {
	u16 child[SC_HUFF_MAX][2];
	u32 nodes, root;
	u32 leaves;
	u16 symbol[SC_HUFF_MAX];
};

/*
 * 1 = node, followed by its two branches; 0 = leaf, followed by its symbol
 * (inline_bits).
 */
static u32 tree_branch(struct sc_in *in, struct tree *t, u32 inline_bits,
		       u32 depth)
{
	u32 node;

	if (!sc_bit(in)) {
		if (t->leaves == SC_HUFF_MAX)
			sc_fail(in->j);
		t->symbol[t->leaves] = (u16)sc_bits(in, inline_bits);
		return t->leaves++;
	}
	if (t->nodes == SC_HUFF_MAX || depth == SC_HUFF_MAX)
		sc_fail(in->j);
	node = t->nodes++;
	for (u32 b = 0; b < 2; b++)
		t->child[node][b] =
			(u16)tree_branch(in, t, inline_bits, depth + 1);
	return NODE + node;
}

static u32 tree_read(struct sc_in *in, const struct tree *t)
{
	u32 at = t->root;

	while (at >= NODE)
		at = t->child[at - NODE][sc_bit(in)];
	return t->symbol[at];
}

/* ---------------------- Gokinjo Boukentai, Bounty Sword ------------- */

static const u8 yam_signature[6] = { 'Y', 'A', 'M', 'C', 'R', 'M' };
#define GOKINJO_HEADER 16u
#define BOUNTY_HEADER 20u
enum { YAM_HUFFMAN = 1, YAM_BYTES, YAM_WORDS };

static void yam_huffman_read(struct sc_job *j, u32 at)
{
	struct sc_in in = sc_open(j, at, SC_MSB8);
	struct tree *t = sc_alloc(j, sizeof(*t));

	t->root = tree_branch(&in, t, 8, 0);
	while (sc_more(j))
		sc_put(j, tree_read(&in, t));
	sc_done(&in);
}

static struct sc_out yam_huffman_write(struct sc_job *j, u32 header)
{
	struct sc_out o = sc_new(j, header, SC_MSB8);
	u32 count[0x100];
	struct sc_huff h;

	memset(count, 0, sizeof(count));
	for (u32 i = 0; i < j->n; i++)
		count[j->src[i]]++;
	sc_huff_build(j, &h, count, 0x100, SC_HUFF_BITS);
	lone_symbol(&h);
	for (u32 k = 0; k < h.n; k++) {
		sc_huff_put_tree_code(&o, &h, k);
		sc_wbits(&o, h.word[k], 8);
	}
	for (u32 i = 0; i < j->n; i++)
		sc_huff_write(&o, &h, j->src[i]);
	memcpy(o.p, yam_signature, sizeof(yam_signature));
	return o;
}

/*
 * Runs of bytes (unit = 1) or words (2): two equal values in a row are followed
 * by the number of repetitions - 1. For bytes, 0 repetitions mark the end.
 */
static void yam_runs_read(struct sc_job *j, struct sc_in *in, u32 unit)
{
	/* size: size before the last value */
	u32 last = SC_NIL, size = 0;

	while (unit == 1 || sc_more(j)) {
		u32 v = unit == 1 ? sc_u8(in) : sc_u16(in), n = 1,
		    before = size;

		if (v == last) {
			n = sc_u8(in);
			if (n == 0 && unit == 1) {
				/* this value was only the marker */
				j->size = before;
				break;
			}
			last = SC_NIL;
		} else {
			last = v;
		}
		size = j->size;
		while (n-- > 0) {
			sc_put(j, v);
			if (unit == 2)
				sc_put(j, v >> 8);
		}
	}
	/* A lone word is written only after reading the next one. */
	if (unit == 2 && last != SC_NIL && in->end - in->pos >= 2)
		in->pos += 2;
	sc_done(in);
}

static struct sc_out yam_runs_write(struct sc_job *j, u32 unit)
{
	struct sc_out o = sc_new(j, GOKINJO_HEADER, 0);
	/* last: lone value that has just been written */
	u32 i = 0, last = SC_NIL;

	memcpy(o.p, yam_signature, sizeof(yam_signature));
	while (i + unit <= j->n) {
		u32 v = unit == 1 ? j->src[i] : sc_pair(j->src + i), n = 1;

		while (n < 0x100 && i + (n + 1) * unit <= j->n &&
		       memcmp(j->src + i, j->src + i + n * unit, unit) == 0)
			n++;
		sc_wn(&o, j->src + i, unit);
		last = v;
		if (n > 1) {
			sc_wn(&o, j->src + i, unit);
			sc_w8(&o, n - 1);
			last = SC_NIL;
		}
		i += n * unit;
	}
	if (unit == 1) {
		u32 mark = last == 0;

		sc_w8(&o, mark);
		sc_w8(&o, mark);
		sc_w8(&o, 0);
	} else if (i < j->n) {
		/* last byte, in a word different from the previous one */
		u32 v = j->src[i];

		while (v == last || v == 0)
			v += 0x100;
		sc_w16(&o, v);
		sc_w16(&o, 0);
	} else if (last != SC_NIL) {
		sc_w16(&o, last == 0);
	}
	return o;
}

static void yam_check(struct sc_job *j, u32 header)
{
	if (j->n < header ||
	    memcmp(j->src, yam_signature, sizeof(yam_signature)) != 0)
		sc_fail(j);
}

void sc_gokinjo_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);

	yam_check(j, GOKINJO_HEADER);
	sc_expect(j, sc_pair(j->src + 7));
	in.pos = GOKINJO_HEADER;
	switch (j->src[6]) {
	case YAM_HUFFMAN:
		yam_huffman_read(j, GOKINJO_HEADER);
		break;
	case YAM_BYTES:
		yam_runs_read(j, &in, 1);
		break;
	case YAM_WORDS:
		yam_runs_read(j, &in, 2);
		break;
	default:
		sc_fail(j);
	}
}

void sc_gokinjo_encode(struct sc_job *j)
{
	for (u32 method = YAM_WORDS; method >= YAM_HUFFMAN; method--) {
		struct sc_out o = method == YAM_HUFFMAN ?
					  yam_huffman_write(j, GOKINJO_HEADER) :
					  yam_runs_write(j, method - 1);
		o.p[6] = (u8)method;
		sc_set16(o.p + 7, j->n);
		sc_offer(j, &o);
	}
}

void sc_bounty_sword_decode(struct sc_job *j)
{
	yam_check(j, BOUNTY_HEADER);
	sc_expect(j, sc_pair(j->src + 16));
	yam_huffman_read(j, BOUNTY_HEADER);
}

void sc_bounty_sword_encode(struct sc_job *j)
{
	struct sc_out o = yam_huffman_write(j, BOUNTY_HEADER);

	sc_set16(o.p + 16, j->n);
	sc_offer(j, &o);
}

/* ---------------------------- Royal Conquest ------------------------ */

/* Size, tree, bit 8 of each symbol, bits 0 to 7, then data. */
#define ROYAL_TREE 4u
#define ROYAL_HIGH 0x53u
#define ROYAL_LOW 0x7bu
#define ROYAL_SYMBOLS 0x13au
#define ROYAL_DATA (ROYAL_LOW + ROYAL_SYMBOLS)
static const struct sc_range royal_dist[] = {
	{ 0x0001, 0x0040, 9, 0x00 << 1, 0, 0, 0 },
	{ 0x0041, 0x0100, 10, 0x20 << 2, 0, 0, 0 },
	{ 0x0101, 0x0300, 11, 0x50 << 3, 0, 0, 0 },
	{ 0x0301, 0x0600, 12, 0x90 << 4, 0, 0, 0 },
	{ 0x0601, 0x0c00, 13, 0xc0 << 5, 0, 0, 0 },
	{ 0x0c01, 0x1000, 14, 0xf0 << 6, 0, 0, 0 },
};

#define ROYAL_DISTS SC_COUNT(royal_dist)

/* The game cannot use distance 0x1000. */
static const struct sc_range royal_used[ROYAL_DISTS] = {
	{ 0x0001, 0x0040, 9, 0x00 << 1, 0, 0, 0 },
	{ 0x0041, 0x0100, 10, 0x20 << 2, 0, 0, 0 },
	{ 0x0101, 0x0300, 11, 0x50 << 3, 0, 0, 0 },
	{ 0x0301, 0x0600, 12, 0x90 << 4, 0, 0, 0 },
	{ 0x0601, 0x0c00, 13, 0xc0 << 5, 0, 0, 0 },
	{ 0x0c01, 0x0fff, 14, 0xf0 << 6, 0, 0, 0 },
};

/* Commands of a block, common to Royal Conquest and SD Gundam X. */
static void put_symbol(struct sc_job *j, struct sc_in *in, u32 symbol,
		       const struct sc_range *dist, u32 ndist)
{
	if (symbol < 0x100)
		sc_put(j, symbol);
	else
		sc_copy(j, sc_need(in, dist, ndist), symbol - 0x100 + COPY_MIN);
}

void sc_royal_conquest_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, 0);
	struct tree *t = sc_alloc(j, sizeof(*t));

	sc_expect(j, sc_u32(&in));
	if (j->n < ROYAL_DATA)
		sc_fail(j);
	in = sc_open(j, ROYAL_TREE, SC_MSB8);
	t->root = tree_branch(&in, t, 0, 0);
	if (t->leaves > ROYAL_SYMBOLS)
		sc_fail(j);
	for (u32 k = 0; k < t->leaves; k++)
		t->symbol[k] =
			(u16)((j->src[ROYAL_HIGH + k / 8] >> (7 - k % 8) & 1)
				      << 8 |
			      j->src[ROYAL_LOW + k]);
	in = sc_open(j, ROYAL_DATA, SC_LSB8);
	j->fill = 0;
	while (sc_more(j))
		put_symbol(j, &in, tree_read(&in, t), royal_dist, ROYAL_DISTS);
	sc_done(&in);
}

void sc_royal_conquest_encode(struct sc_job *j)
{
	struct pack *k = pack_new(j, COPY_MIN + 0xff, COPY_MIN + 0xff,
				  royal_used, ROYAL_DISTS);
	struct search t = { 0, 0 };
	u32 size;

	while (pack_again(k, 0, j->n, 0, &t)) {
		struct sc_out o = sc_new(j, ROYAL_DATA, SC_LSB8),
			      tree = sc_new(j, 0, SC_MSB8);
		struct sc_huff h;

		size = j->result ? j->result_size : SC_NIL;
		pack_choose_within(k, ROYAL_SYMBOLS);
		sc_huff_build(j, &h, k->symbol_count, SYMBOLS, SC_HUFF_BITS);
		lone_symbol(&h);
		for (u32 i = 0; i < h.n; i++) {
			sc_huff_put_tree_code(&tree, &h, i);
			o.p[ROYAL_HIGH + i / 8] |=
				(u8)(h.word[i] >> 8 << (7 - i % 8));
			o.p[ROYAL_LOW + i] = (u8)h.word[i];
		}
		memcpy(o.p + ROYAL_TREE, tree.p, tree.n);
		sc_set32(o.p, j->n);
		pack_write(k, &o, &h);
		sc_offer(j, &o);
		huff_costs(k->symbol_cost, SYMBOLS, &h, h.longest);
		t.vain = j->result_size < size ? 0 : t.vain + 1;
	}
}

/* ------------------------------ SD Gundam X ------------------------- */

#define GUNDAM_X_SYMBOLS 0x180u
static const struct sc_range gundam_x_dist[] = {
	{ 0x001, 0x080, 8, 0x000, 0, 0, 0 },
	{ 0x081, 0x400, 11, 0x480, 0, 0, 0 },
};

/* Number of a branch: the one after the previous one, or a given number. */
static u32 gundam_x_child(struct sc_in *in, u32 *next, u32 words, u32 nodes)
{
	u32 v = sc_bit(in) ? sc_bits(in, 10) : *next;

	*next = v + 1;
	if (v >= words + nodes)
		sc_fail(in->j);
	return v < words ? v : NODE + v - words;
}

void sc_gundam_x_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB8);
	struct tree *t = sc_alloc(j, sizeof(*t));
	u32 next = 0;

	sc_expect(j, sc_bits(&in, 16));
	if (j->limit == 0)
		sc_fail(j);
	t->leaves = sc_bits(&in, 9);
	if (t->leaves == 0)
		sc_fail(j);
	for (u32 k = 0; k < t->leaves; k++)
		t->symbol[k] = (u16)sc_bits(&in, 9);
	t->root = 0;
	for (; t->nodes + 1 < t->leaves; t->nodes++) {
		/*
		 * A node only refers to previous nodes: the tree cannot
		 * loop.
		 */
		for (u32 b = 0; b < 2; b++)
			t->child[t->nodes][b] = (u16)gundam_x_child(
				&in, &next, t->leaves, t->nodes);
		t->root = NODE + t->nodes;
	}
	while (sc_more(j))
		put_symbol(j, &in, tree_read(&in, t), gundam_x_dist, 2);
	sc_done(&in);
}

/*
 * Numbers and writes the tree from the deepest level to the root. At each
 * level, the leaves and the nodes follow one another; starting with the kind
 * that ended the previous level avoids writing its number. The codes are
 * changed accordingly.
 */
static void gundam_x_tree(struct sc_out *o, struct sc_huff *h)
{
	u16 child[SC_HUFF_MAX][2];
	u32 code[SC_HUFF_MAX], nodes = 0, first = 0, leaf = 0, next = 0,
			       nodes_last = 0;

	for (u32 k = 0; k < h->n; k++) /* from longest to shortest */
		sc_wbits(o, h->word[h->n - 1 - k], 9);
	for (u32 depth = h->longest; depth > 0; depth--) {
		u32 leaves = h->count[depth], inner = nodes - first, item = 0,
		    below = nodes;

		if (leaves == 0 || inner == 0)
			nodes_last = leaves == 0;
		for (; item < leaves + inner; item++) {
			u32 v, second = item >= (nodes_last ? inner : leaves);

			if (nodes_last != second)
				v = h->n + first +
				    (second ? item - leaves : item);
			else
				v = leaf + (second ? item - inner : item);
			if (item % 2 == 0)
				nodes++;
			child[nodes - 1][item % 2] = (u16)v;
			sc_wbit(o, v != next);
			if (v != next)
				sc_wbits(o, v, 10);
			next = v + 1;
		}
		if (leaves && inner)
			nodes_last = !nodes_last;
		first = below;
		leaf += leaves;
	}
	code[nodes - 1] = 0;
	for (u32 k = nodes; k-- > 0;)
		for (u32 b = 0; b < 2; b++) {
			u32 v = child[k][b], c = code[k] << 1 | b;

			if (v < h->n)
				h->code[h->word[h->n - 1 - v]] = c;
			else
				code[v - h->n] = c;
		}
}

void sc_gundam_x_encode(struct sc_job *j)
{
	struct pack *k = pack_new(j, 0, COPY_MIN + 0xff, gundam_x_dist, 2);
	struct search t = { 0, 0 };
	u32 size;

	while (pack_again(k, 0, j->n, 0, &t)) {
		struct sc_out o = sc_new(j, 0, SC_MSB8);
		struct sc_huff h;

		size = j->result ? j->result_size : SC_NIL;
		/* it takes two symbols to make a tree */
		if (pack_choose_within(k, GUNDAM_X_SYMBOLS) == 1)
			k->symbol_count[0x100] = 1;
		sc_huff_build(j, &h, k->symbol_count, SYMBOLS, SC_HUFF_BITS);
		sc_wbits(&o, j->n, 16);
		sc_wbits(&o, h.n, 9);
		gundam_x_tree(&o, &h);
		pack_write(k, &o, &h);
		sc_offer(j, &o);
		huff_costs(k->symbol_cost, SYMBOLS, &h, h.longest);
		t.vain = j->result_size < size ? 0 : t.vain + 1;
	}
}

/* ------------------------ SD Gundam GX, Slayers --------------------- */

/*
 * Code of a symbol: group number (2 or 3 bits), then rank in the group, on 1 to
 * 8 bits depending on the group.
 */
#define GROUPS_MAX 8u
struct fano {
	u32 n;
	u16 word[SYMBOLS]; /* symbols, group after group */
	u32 groups; /* 4 or 8 */
	u8 bits[GROUPS_MAX];
};

static const struct sc_range gundam_gx_dist[] = {
	{ 0x001, 0x100, 9, 0x000, 0, 0, 0 },
	{ 0x101, 0x1000, 13, 0x1100, 0, 0, 0 },
};

static const struct sc_range slayers_dist[] = {
	{ 0x001, 0x200, 10, 0x000, 0, 0, 0 },
	{ 0x201, 0x2000, 14, 0x2200, 0, 0, 0 },
};

/*
 * A symbol is given by its difference from the previous one, or in full on 11
 * bits.
 */
static const struct sc_range fano_step[] = {
	{ 0x01, 0x01, 2, 0x1, 0, 0, 0 },
	{ 0x02, 0x03, 3, 0x4, 0, 0, 0 },
	{ 0x04, 0x13, 6, 0x30, 0, 0, 0 },
};

#define FANO_WHOLE 0x20u
static const struct sc_range fano_whole = {
	FANO_WHOLE, FANO_WHOLE + SYMBOLS - 1, 11, 0, 0, 0, 0
};

void sc_gundam_gx_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_MSB16);
	const struct sc_range *dist = j->param ? slayers_dist : gundam_gx_dist;
	struct sc_range step[4];
	struct fano f;
	u32 commands, last = SYMBOLS, start[GROUPS_MAX], total = 0;

	memcpy(step, fano_step, sizeof(fano_step));
	step[3] = fano_whole;
	if (j->param)
		sc_expect(j, sc_bits(&in, 16));
	f.n = sc_bits(&in, 16);
	commands = sc_bits(&in, 16);
	if (f.n > SYMBOLS)
		sc_fail(j);
	for (u32 k = 0; k < f.n; k++) {
		u32 v = sc_need(&in, step, 4);

		last = v >= FANO_WHOLE ? v - FANO_WHOLE : last + v;
		if (last >= SYMBOLS)
			sc_fail(j);
		f.word[k] = (u16)last;
	}
	f.groups = sc_bit(&in) ? 8 : 4;
	for (u32 g = 0; g < f.groups; g++) {
		f.bits[g] = (u8)(sc_bits(&in, 3) + 1);
		start[g] = total;
		total += 1u << f.bits[g];
	}
	while (commands-- > 0) {
		u32 g = sc_bits(&in, f.groups == 4 ? 2 : 3),
		    k = start[g] + sc_bits(&in, f.bits[g]);
		if (k >= f.n)
			sc_fail(j);
		put_symbol(j, &in, f.word[k], dist, 2);
	}
	sc_done(&in);
}

static u32 fano_word_cost(u32 last, u32 word)
{
	const struct sc_range *r =
		word > last ? sc_range_of(fano_step, SC_COUNT(fano_step),
					  word - last) :
			      NULL;
	return r ? r->bits : fano_whole.bits;
}

/*
 * Arranges the symbols (given from most to least frequent) by groups: those
 * with the same code length go in increasing order. Returns the cost of the
 * list.
 */
static u32 fano_sort(struct fano *f, const u16 *rank, const u16 *order)
{
	u32 at = 0, last = SYMBOLS, cost = 0;

	for (u32 g = 0; g < f->groups && at < f->n;) {
		u32 end = at, bits = f->bits[g];

		while (g < f->groups && f->bits[g] == bits)
			end += 1u << f->bits[g++];
		end = sc_min(end, f->n);
		for (u32 k = 0, from = at; k < f->n && at < end; k++)
			if (rank[order[k]] >= from && rank[order[k]] < end) {
				cost += fano_word_cost(last, order[k]);
				last = order[k];
				f->word[at++] = (u16)last;
			}
	}
	return cost;
}

/* Tries all the increasing sequences of lengths. */
struct fano_search {
	struct fano f, best;
	u32 cost;
	u16 rank[SYMBOLS]; /* symbol -> rank, from most to least frequent */
	u16 order[SYMBOLS]; /* symbols used, increasing */
	u32 total[SYMBOLS + 1]; /* cumulative frequencies, by rank */
};

static void fano_try(struct fano_search *s, u32 group, u32 covered, u32 cost)
{
	struct fano *f = &s->f;

	if (cost >= s->cost)
		return;
	if (group == f->groups || covered >= f->n) {
		if (covered < f->n || group == 0)
			return;
		for (u32 g = group; g < f->groups; g++)
			f->bits[g] = f->bits[group - 1];
		cost += fano_sort(f, s->rank, s->order);
		if (cost < s->cost) {
			s->cost = cost;
			s->best = *f;
		}
		return;
	}
	for (u32 b = group ? f->bits[group - 1] : 1; b <= 8; b++) {
		u32 end = sc_min(covered + (1u << b), f->n);

		f->bits[group] = (u8)b;
		fano_try(s, group + 1, end,
			 cost + b * (s->total[end] - s->total[covered]));
	}
}

static void fano_build(struct sc_job *j, struct fano *best, const u32 *freq)
{
	struct fano_search *s = sc_alloc(j, sizeof(*s));
	u16 word[SYMBOLS];
	u32 n = 0;

	for (u32 i = 0; i < SYMBOLS; i++) {
		u32 a = n;

		if (!freq[i])
			continue;
		s->order[n++] = (u16)i;
		for (; a > 0 && freq[word[a - 1]] < freq[i]; a--)
			word[a] = word[a - 1];
		word[a] = (u16)i;
	}
	for (u32 k = 0; k < n; k++) {
		s->rank[word[k]] = (u16)k;
		s->total[k + 1] = s->total[k] + freq[word[k]];
	}
	s->cost = SC_NIL;
	s->f.n = n;
	for (u32 groups = 4; groups <= GROUPS_MAX; groups *= 2) {
		s->f.groups = groups;
		fano_try(s, 0, 0,
			 (groups == 4 ? 2 : 3) * s->total[n] + 3 * groups);
	}
	*best = s->best;
}

/* The Shannon-Fano codes, in the form expected by sc_huff_write. */
static void fano_codes(const struct fano *f, struct sc_huff *h)
{
	u32 k = 0;

	memset(h, 0, sizeof(*h));
	for (u32 g = 0; g < f->groups; g++)
		for (u32 r = 0; r < 1u << f->bits[g] && k < f->n; r++, k++) {
			h->bits[f->word[k]] =
				(u8)((f->groups == 4 ? 2 : 3) + f->bits[g]);
			h->code[f->word[k]] = g << f->bits[g] | r;
			h->longest = sc_max(h->longest, h->bits[f->word[k]]);
		}
}

void sc_gundam_gx_encode(struct sc_job *j)
{
	struct pack *k = pack_new(j, 0, COPY_MIN + 0xff,
				  j->param ? slayers_dist : gundam_gx_dist, 2);
	struct search t = { 0, 0 };
	u32 size;

	while (pack_again(k, 0, j->n, 0, &t)) {
		struct sc_out o = sc_new(j, 0, SC_MSB16);
		struct sc_huff h;
		struct fano f;
		u32 commands = 0, last = SYMBOLS;

		size = j->result ? j->result_size : SC_NIL;
		pack_choose(k, 0, j->n);
		fano_build(j, &f, k->symbol_count);
		fano_codes(&f, &h);
		for (u32 s = 0; s < SYMBOLS; s++)
			commands += k->symbol_count[s];
		if (j->param)
			sc_wbits(&o, j->n, 16);
		sc_wbits(&o, f.n, 16);
		sc_wbits(&o, commands, 16);
		for (u32 i = 0; i < f.n; last = f.word[i++]) {
			if (fano_word_cost(last, f.word[i]) == fano_whole.bits)
				sc_wbits(&o, f.word[i], fano_whole.bits);
			else
				sc_wrange(&o, &o, fano_step,
					  SC_COUNT(fano_step),
					  f.word[i] - last);
		}
		sc_wbit(&o, f.groups == 8);
		for (u32 g = 0; g < f.groups; g++)
			sc_wbits(&o, f.bits[g] - 1u, 3);
		pack_write(k, &o, &h);
		sc_offer(j, &o);
		huff_costs(k->symbol_cost, SYMBOLS, &h, h.longest + 1);
		t.vain = j->result_size < size ? 0 : t.vain + 1;
	}
}

/* ================================================================== */
/* LHA (-lh5-) and its variants */
/* ================================================================== */

/*
 * The block is cut into chunks; each gives its number of commands, then three
 * Huffman codes: lengths of the second one, symbols, and distance ranges.
 */
enum { LHA_BARE, LHA_FILE, LHA_SIZE, LHA_SIZE_WORDS, LHA_CRC };
enum { LHA_NEVER, LHA_ALWAYS, LHA_SAFE };
struct lha {
	u32 header; /* form of the header */
	u32 chunk; /* bytes per chunk */
	u32 ndist; /* distance ranges: up to 1 << (ndist - 1) */
	/* maximum length of the codes: symbols, distances, lengths */
	u32 limit[3];
	u32 lone; /* can a lone symbol be coded on 0 bits? */
};

const struct lha sc_lha_doraemon = { LHA_FILE,
				     0x8000,
				     14,
				     { 16, 16, 16 },
				     LHA_SAFE };
const struct lha sc_lha_olivia = { LHA_BARE,
				   0x8000,
				   14,
				   { 16, 16, 16 },
				   LHA_ALWAYS };
const struct lha sc_lha_shima = { LHA_SIZE,
				  0x8000,
				  15,
				  { 12, 16, 16 },
				  LHA_ALWAYS };
const struct lha sc_lha_yatterman = { LHA_SIZE_WORDS,
				      0x8000,
				      15,
				      { 13, 8, 15 },
				      LHA_NEVER };
const struct lha sc_lha_time_cop = { LHA_CRC,
				     0x7fff,
				     14,
				     { 16, 16, 16 },
				     LHA_NEVER };

#define LHA_LONGEST 0x100u
#define LHA_SYMBOLS (LENGTH_SYMBOL(LHA_LONGEST) + 1)
#define LHA_LENGTHS 0x13u /* 3 kinds of zeros, then lengths 0 to 16 */

/*
 * Distances: the code gives the range, and `bits` bits the position in it.
 */
#define POWER(k) { (1u << ((k) - 1)) + 1, 1u << (k), (k) - 1, 0, 0, 0, 0 }
static const struct sc_range power_dist[] = {
	{ 1, 1, 0, 0, 0, 0, 0 },
	POWER(1),
	POWER(2),
	POWER(3),
	POWER(4),
	POWER(5),
	POWER(6),
	POWER(7),
	POWER(8),
	POWER(9),
	POWER(10),
	POWER(11),
	POWER(12),
	POWER(13),
	POWER(14),
	POWER(15),
};

#undef POWER

struct lha_code {
	struct sc_huff h;
	int fixed; /* a single symbol, on 0 bits */
	u32 symbol;
};

static u32 lha_read(struct sc_in *in, const struct lha_code *c)
{
	return c->fixed ? c->symbol : sc_huff_read(in, &c->h);
}

/*
 * Empty table: a lone symbol, if the format allows it. Returns 1 in that case.
 */
static int lha_lone(struct sc_in *in, const struct lha *f, struct lha_code *c,
		    u32 width, u32 n)
{
	memset(c, 0, sizeof(*c));
	if (n)
		return 0;
	if (f->lone != LHA_NEVER) {
		c->fixed = 1;
		c->symbol = sc_bits(in, width);
	}
	return 1;
}

/*
 * Lengths written directly; after the `skip`-th one, a count of zeros on 2
 * bits.
 */
static void lha_read_plain(struct sc_in *in, const struct lha *f,
			   struct lha_code *c, u32 width, u32 skip)
{
	u32 n = sc_bits(in, width);

	if (lha_lone(in, f, c, width, n))
		return;
	for (u32 i = 0; i < n;) {
		u32 bits = sc_bits(in, 3);

		if (bits == 7)
			while (sc_bit(in))
				if (++bits > SC_HUFF_BITS)
					sc_fail(in->j);
		c->h.bits[i++] = (u8)bits;
		if (i == skip)
			i += sc_bits(in, 2);
	}
	sc_huff_codes(in->j, &c->h, n);
}

/* Lengths of the symbols, themselves coded. */
static void lha_read_symbols(struct sc_in *in, const struct lha *f,
			     const struct lha_code *lengths, struct lha_code *c)
{
	u32 n = sc_bits(in, 9);

	if (lha_lone(in, f, c, 9, n))
		return;
	for (u32 i = 0; i < n;) {
		u32 v = lha_read(in, lengths);

		switch (v) {
		case 0:
			i++;
			break;
		case 1:
			i += 3 + sc_bits(in, 4);
			break;
		case 2:
			i += 20 + sc_bits(in, 9);
			break;
		default:
			c->h.bits[i++] = (u8)(v - 2);
			break;
		}
	}
	sc_huff_codes(in->j, &c->h, n);
}

static void lha_read_chunk(struct sc_job *j, struct sc_in *in,
			   const struct lha *f)
{
	struct lha_code *c = sc_alloc(j, 3 * sizeof(*c)), *symbols = c,
			*dists = c + 1, *lengths = c + 2;
	u32 commands = sc_bits(in, 16);

	lha_read_plain(in, f, lengths, 5, 3);
	lha_read_symbols(in, f, lengths, symbols);
	lha_read_plain(in, f, dists, 4, SC_NIL);
	if (commands == 0)
		commands = 0x10000;
	while (commands-- > 0 && sc_more(j)) {
		u32 v = lha_read(in, symbols), k;

		if (v < 0x100) {
			sc_put(j, v);
			continue;
		}
		k = lha_read(in, dists);
		if (k >= SC_COUNT(power_dist))
			sc_fail(j);
		sc_copy(j, power_dist[k].min + sc_bits(in, power_dist[k].bits),
			v - 0x100 + COPY_MIN);
	}
}

#define LHA_FILE_NAME "a.bin" /* name of no importance */
#define LHA_FILE_HEADER 0x20u /* level 1 header with this name */

/*
 * Header of an LHA archive: returns the position of the data, `*end` its end.
 */
static u32 lha_file_header(struct sc_job *j, u32 *end, int *stored)
{
	struct sc_in in = sc_open(j, 0, 0);
	u32 at = sc_u8(&in) + 2, packed;

	if (j->n < at || at < 0x18 || memcmp(j->src + 2, "-lh", 3) != 0 ||
	    j->src[6] != '-' ||
	    (j->src[5] != '0' && j->src[5] != '4' && j->src[5] != '5'))
		sc_fail(j);
	*stored = j->src[5] == '0';
	in.pos = 7;
	packed = sc_u32(&in);
	sc_expect(j, sc_u32(&in));
	if (packed > j->n - at)
		sc_fail(j);
	*end = at + packed;
	return at;
}

void sc_lha_decode(struct sc_job *j)
{
	const struct lha *f = j->param;
	struct sc_in in = sc_open(j, 0, 0);
	u32 at = 0, end = 0, size;
	int stored = 0;

	switch (f->header) {
	case LHA_BARE:
		sc_expect_format2(j);
		break;
	case LHA_FILE:
		at = lha_file_header(j, &end, &stored);
		break;
	case LHA_CRC:
		/* the high word may not be that of the size */
		size = sc_u32(&in);
		if (size > SC_BLOCK_MAX)
			size &= 0xffff;
		sc_expect(j, size);
		at = 6;
		break;
	default:
		sc_expect16(j, sc_u16(&in));
		at = 2;
		break;
	}
	if (stored) {
		in.pos = at;
		sc_raw(&in, sc_min(j->limit, end - at));
	} else {
		in = sc_open(j, at,
			     f->header == LHA_SIZE_WORDS ? SC_MSB16 : SC_MSB8);
		while (sc_more(j))
			lha_read_chunk(j, &in, f);
		sc_done(&in);
	}
	if (f->header == LHA_FILE)
		j->end = end;
}

/* A single-symbol code fits in 0 bits if the format allows it, else 1. */
static void lha_build(struct sc_job *j, const struct lha *f, struct lha_code *c,
		      const u32 *freq, u32 n, u32 limit, int is_symbols)
{
	memset(c, 0, sizeof(*c));
	sc_huff_build(j, &c->h, freq, n, limit);
	if (c->h.n == 1 &&
	    (f->lone == LHA_ALWAYS ||
	     (f->lone == LHA_SAFE && (!is_symbols || c->h.word[0] == 0)))) {
		c->fixed = 1;
		c->symbol = c->h.word[0];
		c->h.bits[c->symbol] = 0;
	}
}

static u32 table_size(const struct sc_huff *h, u32 n)
{
	while (n > 0 && h->bits[n - 1] == 0)
		n--;
	return n;
}

static void lha_write_plain(struct sc_out *o, const struct lha *f,
			    const struct lha_code *c, u32 count, u32 width,
			    u32 skip)
{
	u32 n = table_size(&c->h, count);

	if (c->fixed) {
		sc_wbits(o, 0, width);
		sc_wbits(o, c->symbol, width);
		return;
	}
	/* unused code: one zero length */
	if (n == 0 && f->header != LHA_SIZE_WORDS) {
		sc_wbits(o, 1, width);
		sc_wbits(o, 0, 3);
		return;
	}
	sc_wbits(o, n, width);
	for (u32 i = 0; i < n;) {
		u32 bits = c->h.bits[i++];

		sc_wbits(o, sc_min(bits, 7), 3);
		if (bits >= 7) {
			for (u32 k = 7; k < bits; k++)
				sc_wbit(o, 1);
			sc_wbit(o, 0);
		}
		if (i == skip) {
			u32 zeros = 0;

			while (zeros < 3 && i < n && c->h.bits[i] == 0) {
				zeros++;
				i++;
			}
			sc_wbits(o, zeros, 2);
		}
	}
}

/* Walks the symbol lengths: counts them (o == NULL) or writes them. */
static void lha_lengths(struct sc_out *o, const struct sc_huff *h,
			const struct lha_code *lengths, u32 *freq)
{
	static const struct {
		u32 min, max, bits;
	} zeros[3] = {
		{ 1, 1, 0 },
		{ 3, 18, 4 },
		{ 20, 531, 9 },
	};
	u32 n = table_size(h, LHA_SYMBOLS);

	for (u32 i = 0; i < n;) {
		u32 run = 0, k = 2;

		while (h->bits[i + run] == 0)
			run++;
		i += run;
		while (run > 0) {
			u32 part;

			while (run < zeros[k].min)
				k--;
			part = sc_min(run, zeros[k].max);
			if (o) {
				sc_huff_write(o, &lengths->h, k);
				sc_wbits(o, part - zeros[k].min, zeros[k].bits);
			} else {
				freq[k]++;
			}
			run -= part;
		}
		if (o)
			sc_huff_write(o, &lengths->h, h->bits[i] + 2u);
		else
			freq[h->bits[i] + 2]++;
		i++;
	}
}

static void lha_write_chunk(struct sc_out *o, const struct lha *f,
			    const struct pack *k, u32 from, u32 to)
{
	struct sc_job *j = o->j;
	struct lha_code *c = sc_alloc(j, 3 * sizeof(*c)), *symbols = c,
			*dists = c + 1, *lengths = c + 2;
	u32 freq[LHA_LENGTHS], commands = 0;

	lha_build(j, f, symbols, k->symbol_count, LHA_SYMBOLS, f->limit[0], 1);
	lha_build(j, f, dists, k->dist_count, k->ndist, f->limit[1], 0);
	memset(freq, 0, sizeof(freq));
	if (!symbols->fixed)
		lha_lengths(NULL, &symbols->h, NULL, freq);
	lha_build(j, f, lengths, freq, LHA_LENGTHS, f->limit[2], 0);
	for (u32 s = 0; s < SYMBOLS; s++)
		commands += k->symbol_count[s];

	sc_wbits(o, commands, 16);
	lha_write_plain(o, f, lengths, LHA_LENGTHS, 5, 3);
	if (symbols->fixed) {
		sc_wbits(o, 0, 9);
		sc_wbits(o, symbols->symbol, 9);
	} else {
		sc_wbits(o, table_size(&symbols->h, LHA_SYMBOLS), 9);
		lha_lengths(o, &symbols->h, lengths, NULL);
	}
	lha_write_plain(o, f, dists, k->ndist, 4, SC_NIL);
	for (u32 i = from; i < to; i += k->best[i].len) {
		if (k->best[i].len == 1) {
			sc_huff_write(o, &symbols->h, k->s[i]);
		} else {
			const struct sc_range *d =
				sc_range_of(k->dist, k->ndist, k->best[i].dist);
			sc_huff_write(o, &symbols->h,
				      LENGTH_SYMBOL(k->best[i].len));
			sc_huff_write(o, &dists->h, (u32)(d - k->dist));
			sc_wbits(o, k->best[i].dist - d->min, d->bits);
		}
	}
}

static void lha_costs(struct sc_job *j, const struct lha *f, struct pack *k)
{
	struct lha_code c;

	lha_build(j, f, &c, k->symbol_count, LHA_SYMBOLS, f->limit[0], 1);
	huff_costs(k->symbol_cost, SYMBOLS, &c.h, c.h.longest + 1);
	lha_build(j, f, &c, k->dist_count, k->ndist, f->limit[1], 0);
	huff_costs(k->dist_cost, k->ndist, &c.h, c.h.longest + 1);
	for (u32 d = 0; d < k->ndist; d++)
		k->dist_cost[d] += k->dist[d].bits;
}

static u32 bit_size(const struct sc_out *o)
{
	return 8 * o->n - o->left;
}

/* Best division of [from, to); `kept` keeps its commands. */
static void lha_best_chunk(struct sc_job *j, const struct lha *f,
			   struct pack *k, u32 from, u32 to, struct pack *best,
			   void *kept)
{
	const size_t bytes = (j->n + 1) * sizeof(*k->best);
	struct search t = { 0, 0 };
	u32 size = SC_NIL;

	while (pack_again(k, from, to, 4, &t)) {
		struct sc_out draft = sc_new(j, 0, SC_MSB8);

		pack_choose(k, from, to);
		lha_write_chunk(&draft, f, k, from, to);
		if (bit_size(&draft) < size) {
			size = bit_size(&draft);
			*best = *k;
			memcpy(kept, k->best, bytes);
			t.vain = 0;
		} else {
			t.vain++;
		}
		lha_costs(j, f, k);
	}
	best->best = kept;
}

/* Level 1 .lzh file header; the data stays raw if needed. */
static void lha_put_file_header(struct sc_job *j, struct sc_out *o)
{
	u32 sum = 0;

	if (j->n <= o->n - LHA_FILE_HEADER) {
		o->n = LHA_FILE_HEADER;
		sc_wn(o, j->src, j->n);
	}
	o->p[0] = LHA_FILE_HEADER - 2;
	memcpy(o->p + 2, o->n - LHA_FILE_HEADER == j->n ? "-lh0-" : "-lh5-", 5);
	sc_set32(o->p + 7, o->n - LHA_FILE_HEADER);
	sc_set32(o->p + 11, j->n);
	o->p[19] = 0x20; /* attribute, then header level */
	o->p[20] = 1;
	o->p[21] = sizeof(LHA_FILE_NAME) - 1;
	memcpy(o->p + 22, LHA_FILE_NAME, sizeof(LHA_FILE_NAME) - 1);
	sc_set16(o->p + 27, sc_crc16(j->src, j->n));
	o->p[29] = 'M'; /* system of origin */
	for (u32 i = 2; i < LHA_FILE_HEADER; i++)
		sum += o->p[i];
	o->p[1] = (u8)sum;
}

void sc_lha_encode(struct sc_job *j)
{
	const struct lha *f = j->param;
	static const u32 headers[] = { 0, LHA_FILE_HEADER, 2, 2, 6 };
	struct pack *k = pack_new(j, 0, LHA_LONGEST, power_dist, f->ndist);
	struct pack *best = sc_alloc(j, sizeof(*best));
	struct sc_out o =
		sc_new(j, headers[f->header],
		       f->header == LHA_SIZE_WORDS ? SC_MSB16 : SC_MSB8);
	void *kept = sc_alloc(j, (j->n + 1) * sizeof(*k->best));

	for (u32 from = 0; from < j->n;) {
		u32 to = from + sc_min(f->chunk, j->n - from);

		lha_best_chunk(j, f, k, from, to, best, kept);
		lha_write_chunk(&o, f, best, from, to);
		from = to;
	}

	if (f->header == LHA_FILE) {
		lha_put_file_header(j, &o);
	} else if (f->header == LHA_SIZE || f->header == LHA_SIZE_WORDS) {
		sc_set16(o.p, j->n);
	} else if (f->header == LHA_CRC) {
		sc_set32(o.p, j->n);
		sc_set16(o.p + 4, sc_crc16(j->src, j->n));
	}
	sc_offer(j, &o);
}

/* ================================================================== */
/* Rob Northen, method 1 */
/* ================================================================== */

/*
 * Raw bytes and copies alternate, starting and ending with the bytes. Three
 * codes: number of raw bytes, distance, length. All of them give a power of
 * two, completed by bits read from the lowest one up.
 */
#define RNC1_SIGNATURE 0x524e4301u /* "RNC", 1 */
#define RNC1_HEADER 18u
#define RNC1_CLASSES 16u
#define RNC1_BITS 15u
#define RNC1_CHUNK 0x7fffu /* any piece fits in a sequence of bytes */
#define RNC1_MIN 2u
enum { RNC1_COUNT, RNC1_DIST, RNC1_LEN, RNC1_CODES };

/* Value 0, then ranges [1 << (k - 1), (1 << k) - 1]. */
static u32 rnc1_read_value(struct sc_in *in, const struct sc_huff *h)
{
	u32 k = sc_huff_read(in, h);

	return k ? (1u << (k - 1)) + sc_bits_low(in, k - 1) : 0;
}

static void rnc1_write_value(struct sc_out *o, const struct sc_huff *h, u32 v)
{
	u32 k = sc_width(v);

	sc_huff_write(o, h, k);
	if (k)
		sc_wbits_low(o, v, k - 1);
}

void sc_rnc_1_decode(struct sc_job *j)
{
	struct sc_in in = sc_open(j, 0, SC_LSB16 | SC_CUT);
	struct sc_huff *h = sc_alloc(j, RNC1_CODES * sizeof(*h));
	u32 chunks, packed;

	if (sc_u32b(&in) != RNC1_SIGNATURE)
		sc_fail(j);
	sc_expect(j, sc_u32b(&in));
	packed = sc_u32b(&in);
	in.pos = RNC1_HEADER - 1;
	chunks = sc_u8(&in);
	if (sc_bits_low(&in, 2)) /* protected or encrypted */
		sc_fail(j);
	while (chunks-- > 0) {
		for (u32 t = 0; t < RNC1_CODES; t++) {
			u32 n = sc_bits_low(&in, 5);

			memset(&h[t], 0, sizeof(h[t]));
			for (u32 i = 0; i < n; i++)
				h[t].bits[i] = (u8)sc_bits_low(&in, 4);
			sc_huff_codes(j, &h[t], n);
		}
		for (u32 commands = sc_bits_low(&in, 16); commands > 0;
		     commands--) {
			u32 dist;

			sc_raw(&in, rnc1_read_value(&in, &h[RNC1_COUNT]));
			if (commands == 1)
				break;
			dist = rnc1_read_value(&in, &h[RNC1_DIST]) + 1;
			sc_copy(j, dist,
				rnc1_read_value(&in, &h[RNC1_LEN]) + RNC1_MIN);
		}
	}
	/*
	 * The original compressor writes only half of the last word of bits
	 * if that is enough: the other byte does not belong to the block.
	 */
	if (in.pos - RNC1_HEADER == packed + 1 && in.left >= 8)
		in.pos--;
	sc_done(&in);
}

enum { RNC1_BYTES, RNC1_COPY }; /* commands */
enum { AFTER_BYTES, AFTER_COPY }; /* states */

struct rnc1 {
	u32 cost[RNC1_CODES][RNC1_CLASSES]; /* code and bits completing it */
	u32 count[RNC1_CODES][RNC1_CLASSES];
	struct sc_huff h[RNC1_CODES];
};

static void rnc1_choose(struct sc_plan *p, const struct rnc1 *r)
{
	struct sc_range dist[RNC1_CLASSES], len[RNC1_CLASSES];
	struct sc_cmd copy = { .tag = RNC1_COPY,
			       .src = SC_COPY,
			       .from = AFTER_BYTES,
			       .to = AFTER_COPY };
	struct sc_cmd none = { .tag = RNC1_BYTES,
			       .src = SC_NOTHING,
			       .from = AFTER_COPY,
			       .to = AFTER_BYTES };

	sc_plan_clear(p);
	none.cost = r->cost[RNC1_COUNT][0];
	sc_plan_add(p, &none, 1);
	for (u32 k = 0; k < RNC1_CLASSES; k++) {
		u32 low = k ? 1u << (k - 1) : 0, high = (1u << k) - 1;
		struct sc_cmd bytes = { .tag = RNC1_BYTES,
					.src = SC_LITERAL,
					.from = AFTER_COPY,
					.to = AFTER_BYTES,
					.per = 8 };
		dist[k] = (struct sc_range){
			low + 1, high + 1, r->cost[RNC1_DIST][k], 0, 0, 0, 0
		};
		len[k] = (struct sc_range){ low + RNC1_MIN,
					    high + RNC1_MIN,
					    r->cost[RNC1_LEN][k],
					    0,
					    0,
					    0,
					    0 };
		if (k == 0)
			continue;
		bytes.min = low;
		bytes.max = high;
		bytes.cost = r->cost[RNC1_COUNT][k];
		sc_plan_add(p, &bytes, 1);
	}
	sc_plan_ranges(p, copy, dist, RNC1_CLASSES, len, RNC1_CLASSES);
	sc_plan_solve(p);
}

/* Computes the codes of the selected sequence of commands. */
static void rnc1_build(struct sc_plan *p, struct rnc1 *r)
{
	struct sc_step c;

	memset(r->count, 0, sizeof(r->count));
	sc_plan_rewind(p);
	while (sc_plan_next(p, &c)) {
		if (c.tag == RNC1_BYTES) {
			r->count[RNC1_COUNT][sc_width(c.len)]++;
		} else {
			r->count[RNC1_DIST][sc_width(c.dist - 1)]++;
			r->count[RNC1_LEN][sc_width(c.len - RNC1_MIN)]++;
			if (c.at + c.len ==
			    p->n) /* the block always ends with bytes */
				r->count[RNC1_COUNT][0]++;
		}
	}
	for (u32 t = 0; t < RNC1_CODES; t++)
		sc_huff_build(p->j, &r->h[t], r->count[t], RNC1_CLASSES,
			      RNC1_BITS);
}

/* `*ahead`: largest lead of the writing over the reading */
static void rnc1_write(struct sc_out *o, struct sc_plan *p,
		       const struct rnc1 *r, int *ahead)
{
	u32 commands = 0;
	struct sc_step c;

	for (u32 t = 0; t < RNC1_CODES; t++) {
		u32 n = table_size(&r->h[t], RNC1_CLASSES);

		sc_wbits_low(o, n, 5);
		for (u32 k = 0; k < n; k++)
			sc_wbits_low(o, r->h[t].bits[k], 4);
	}
	for (u32 k = 0; k < RNC1_CLASSES; k++)
		commands += r->count[RNC1_COUNT][k];
	sc_wbits_low(o, commands, 16);
	sc_plan_rewind(p);
	while (sc_plan_next(p, &c)) {
		if (c.tag == RNC1_BYTES) {
			rnc1_write_value(o, &r->h[RNC1_COUNT], c.len);
			sc_wn(o, p->s + c.at, c.len);
		} else {
			rnc1_write_value(o, &r->h[RNC1_DIST], c.dist - 1);
			rnc1_write_value(o, &r->h[RNC1_LEN], c.len - RNC1_MIN);
			if (c.at + c.len == p->n)
				rnc1_write_value(o, &r->h[RNC1_COUNT], 0);
		}
		if ((int)(c.at + c.len - (o->n - RNC1_HEADER)) > *ahead)
			*ahead = (int)(c.at + c.len - (o->n - RNC1_HEADER));
	}
}

static void rnc1_costs(struct rnc1 *r)
{
	for (u32 t = 0; t < RNC1_CODES; t++) {
		huff_costs(r->cost[t], RNC1_CLASSES, &r->h[t],
			   r->h[t].longest + 1);
		for (u32 k = 1; k < RNC1_CLASSES; k++)
			r->cost[t][k] += k - 1;
	}
}

void sc_rnc_1_encode(struct sc_job *j)
{
	struct sc_out o = sc_new(j, RNC1_HEADER, SC_LSB16);
	u32 chunks = 0;
	int ahead = 0, unused = 0;

	sc_wbits(&o, 0, 2);
	for (u32 from = 0, n; from < j->n; from += n, chunks++) {
		struct rnc1 *r = sc_alloc(j, 2 * sizeof(*r)), *best = r + 1;
		u32 size = SC_NIL;
		struct sc_plan p;

		n = sc_min(RNC1_CHUNK, j->n - from);
		sc_plan_init(&p, j, j->src + from, n, from, 0);
		memcpy(p.s, j->src, from);
		p.states = 2;
		p.first = AFTER_COPY;
		for (u32 k = 0; k < RNC1_CLASSES; k++) {
			u32 more = k ? k - 1 : 0;

			r->cost[RNC1_COUNT][k] = k + 1 + more;
			r->cost[RNC1_LEN][k] = k + 1 + more;
			r->cost[RNC1_DIST][k] = 4 + more;
		}
		for (u32 vain = 0; vain < PATIENCE; vain++) {
			struct sc_out draft = sc_new(j, 0, SC_LSB16);

			rnc1_choose(&p, r);
			rnc1_build(&p, r);
			rnc1_write(&draft, &p, r, &unused);
			if (bit_size(&draft) < size) {
				size = bit_size(&draft);
				/*
				 * codes, and costs that led to these commands
				 */
				*best = *r;
				vain = 0;
			}
			rnc1_costs(r);
		}
		rnc1_choose(&p, best);
		rnc1_write(&o, &p, best, &ahead);
	}
	sc_set32b(o.p, RNC1_SIGNATURE);
	sc_set32b(o.p + 4, j->n);
	sc_set32b(o.p + 8, o.n - RNC1_HEADER);
	sc_set16b(o.p + 12, sc_crc16(j->src, j->n));
	sc_set16b(o.p + 14, sc_crc16(o.p + RNC1_HEADER, o.n - RNC1_HEADER));
	o.p[16] = sc_rnc_margin(ahead, j->n, o.n - RNC1_HEADER);
	o.p[17] = (u8)chunks;
	sc_offer(j, &o);
}
