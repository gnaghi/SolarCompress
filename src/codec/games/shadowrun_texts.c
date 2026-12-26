/*
 * shadowrun_texts.c - all the texts of Shadowrun, with a Huffman tree made for
 * them (the format is described in codec_dict.c).
 *
 *  1. Which leaves? Every pair of characters may have one, at the price of a
 *     node of 4 bytes. Pairs are added and removed at random, for a long time.
 *  2. Which bits? Codes of the same length can be exchanged at no cost.
 *  3. In what order? A text starts on a byte and rarely fills its last one: the
 *     next one can start there, or before, if the bits are the same.
 *     The codes are exchanged to make this possible as often as possible.
 */
#include <stdlib.h>
#include <string.h>

#include "sc_internal.h"

#define END 0x0au
#define CHARS 0x80u
#define SYMBOLS (CHARS * CHARS) /* first character * 128 + second, or 0 */
#define BANK 0x8000u /* a text does not cross it */
#define NODE 4u
#define NODE_BITS (8 * NODE)
#define LEAF 0x8000u
#define NOWHERE 0xffffffffu
#define TEXT_MAX 0x40000u /* characters */
#define TRIES 50u /* for each pair */
#define LOSS 64u /* accepted at the start, in bits */
#define RARE 2u /* a pair seen that few times never has a leaf */
#define COMMON 20u /* above, it has one at the start */
#define SWAPS 60000u /* of codes */
#define LONGEST 32u /* code, in bits */
#define LONELY 40u
#define LEAVES 2048u

struct text {
	u32 at, chars; /* characters */
	u32 first, end; /* in packer.coded */
	u32 size, bytes; /* compressed: in bits, and in bytes */
	u32 start; /* in the result */
	u32 same; /* number of the first identical text, perhaps its own */
	u32 next; /* text that starts in the last bytes of this one, or NOWHERE */
	u32 chain; /* leads to the last text of the chain */
	u32 shared; /* bytes it has in common with the previous one */
};

/* A node of the tree; the leaves have a symbol instead of children. */
struct node {
	u32 child[2], symbol, depth;
};

struct leaf {
	u32 freq, symbol;
};

struct packer {
	const u8 *s; /* characters of the texts that are different */
	u32 n;
	struct text *texts;
	u32 count;
	/* for each symbol */
	u32 *freq;
	u8 *len, *best_len; /* of its code; 0: it has none */
	u32 *codes;
	u16 *place; /* in `symbols`; 0 if it is not a pair of this list */
	/* the symbols that may have a leaf: the characters, then the pairs */
	u16 *symbols;
	u32 num_symbols, num_single;
	/*
	 * The texts where a pair appears: uses[first_use[k]] and after. There
	 * is room for all its uses, and NOWHERE after the last text.
	 */
	u32 *uses, *first_use;
	/* the Huffman tree being tried: see make_huffman */
	struct leaf *leaves;
	u32 *weight, *up;
	u8 *pair; /* for each character: is a pair read here? */
	u16 *coded; /* the texts, once split */
	struct node *nodes; /* the final tree; the root comes first */
	u32 num_nodes;
};

static int is_copy(const struct packer *p, u32 i)
{
	return p->texts[i].same != i;
}

/* xorshift: always the same numbers, for results that can be repeated */
static u32 next_random(u32 *state)
{
	*state ^= *state << 13;
	*state ^= *state >> 17;
	*state ^= *state << 5;
	return *state;
}

/* -------------------------------- leaves ------------------------------ */

static u32 symbol_at(const struct packer *p, u32 i, int pair)
{
	return p->s[i] * CHARS + (pair ? p->s[i + 1] : 0);
}

/* Adds `change` to the count of the symbols of a text. */
static void count_symbols(struct packer *p, const struct text *t, u32 change)
{
	for (u32 i = t->at; i < t->at + t->chars; i += 1 + p->pair[i])
		p->freq[symbol_at(p, i, p->pair[i])] += change;
}

/* The cheapest way to write a text with these lengths of codes. */
static void split(struct packer *p, const struct text *t)
{
	u32 next = 0, after = 0; /* cost from the next characters on */

	for (u32 i = t->at + t->chars; i-- > t->at;) {
		u32 cost = p->len[symbol_at(p, i, 0)], two = 0;

		/* a character without a leaf: what a new one would cost */
		cost = next + (cost ? cost : LONELY);
		p->pair[i] = 0;
		if (i + 1 < t->at + t->chars)
			two = p->len[symbol_at(p, i, 1)];
		if (two && two + after < cost) {
			cost = two + after;
			p->pair[i] = 1;
		}
		after = next;
		next = cost;
	}
}

static void split_all(struct packer *p)
{
	for (u32 i = 0; i < p->num_symbols; i++)
		p->freq[p->symbols[i]] = 0;
	for (u32 i = 0; i < p->count; i++) {
		if (is_copy(p, i))
			continue;
		split(p, &p->texts[i]);
		count_symbols(p, &p->texts[i], 1);
	}
}

/*
 * Sorts the leaves by frequency, those that are not used first. Few of them
 * change from one time to the next: each one only has to move a little.
 * Returns the number of those that are used, and the first one.
 */
static u32 sort_leaves(struct packer *p, const struct leaf **first)
{
	struct leaf *l = p->leaves;
	u32 unused = 0;

	for (u32 i = 0; i < p->num_symbols; i++) {
		struct leaf now = { p->freq[l[i].symbol], l[i].symbol };
		u32 at = i;

		for (; at > 0 && l[at - 1].freq > now.freq; at--)
			l[at] = l[at - 1];
		l[at] = now;
		unused += now.freq == 0;
	}
	*first = l + unused;
	return p->num_symbols - unused;
}

/*
 * Huffman tree of the current counts, in two queues: the sorted leaves, and the
 * nodes, which come in increasing order. p->up receives the parent of each leaf
 * then of each node. Returns the size of the tree and of the texts, in bits.
 */
static u32 make_huffman(struct packer *p, u32 *leaves)
{
	const struct leaf *sorted;
	const u32 n = sort_leaves(p, &sorted);
	u32 leaf = 0, node = 0, total = (n - 1) * NODE_BITS;

	*leaves = n;
	for (u32 k = 0; k < n - 1; k++) {
		p->weight[k] = 0;
		for (u32 child = 0; child < 2; child++) {
			if (leaf < n &&
			    (node >= k ||
			     sorted[leaf].freq <= p->weight[node])) {
				p->weight[k] += sorted[leaf].freq;
				p->up[leaf++] = n + k;
			} else {
				p->weight[k] += p->weight[node];
				p->up[n + node++] = n + k;
			}
		}
		total += p->weight[k];
	}
	return total;
}

/* Lengths of the codes of this tree. */
static void take_lengths(struct packer *p, u32 n)
{
	u32 *depth = p->weight; /* no longer needed */

	for (u32 i = 0; i < p->num_symbols; i++)
		p->len[p->symbols[i]] = 0;
	depth[2 * n - 2] = 0;
	for (u32 k = 2 * n - 2; k-- > 0;) {
		depth[k] = depth[p->up[k]] + 1;
		if (k < n)
			p->len[p->leaves[p->num_symbols - n + k].symbol] =
				(u8)depth[k];
	}
}

/* Splits all the texts again until it no longer helps. */
static u32 settle(struct packer *p)
{
	u32 size = NOWHERE, before, n;

	do {
		before = size;
		split_all(p);
		size = make_huffman(p, &n);
		take_lengths(p, n);
	} while (size < before);
	return size;
}

/* The texts that have this symbol, split with or without it. */
static void split_some(struct packer *p, u32 symbol)
{
	for (u32 i = p->first_use[symbol]; i < p->first_use[symbol + 1]; i++) {
		const struct text *t;

		if (p->uses[i] == NOWHERE)
			break;
		t = &p->texts[p->uses[i]];
		count_symbols(p, t, NOWHERE); /* minus one */
		split(p, t);
		count_symbols(p, t, 1);
	}
}

/* Length to expect from the number of times that the symbol appears. */
static u32 guess_length(const struct packer *p, u32 symbol)
{
	u32 count = p->first_use[symbol + 1] - p->first_use[symbol], len = 1;

	while (len < 16 && count << len < p->n)
		len++;
	return len;
}

/*
 * Gives a leaf to a pair, or takes it away. The change is kept if the result
 * does not grow by more than `allowed` bits.
 */
static u32 try_pair(struct packer *p, u32 symbol, u32 size, u32 allowed)
{
	u32 old = p->len[symbol], n, now;

	p->len[symbol] = (u8)(old ? 0 : guess_length(p, symbol));
	split_some(p, symbol);
	now = make_huffman(p, &n);
	if (now <= size + allowed) {
		take_lengths(p, n);
		return now;
	}
	p->len[symbol] = (u8)old;
	split_some(p, symbol);
	return size;
}

/* The best lengths found, kept aside. */
static void keep_best(struct packer *p)
{
	memcpy(p->best_len, p->len, SYMBOLS);
}

/*
 * Tries pairs at random. Accepting small losses, smaller and smaller, avoids
 * staying with the first set that no single change improves.
 */
static void choose_leaves(struct packer *p)
{
	const u32 pairs = p->num_symbols - p->num_single, tries = TRIES * pairs;
	u32 random = 1, size = settle(p), best = size;

	keep_best(p);
	for (u32 i = 0; i < tries; i++) {
		u32 k = p->symbols[p->num_single + next_random(&random) % pairs];

		size = try_pair(p, k, size, LOSS - i / (tries / LOSS + 1));
		if (i % 1024 == 1023)
			size = settle(p);
		if (size < best) {
			best = size;
			keep_best(p);
		}
	}
	memcpy(p->len, p->best_len, SYMBOLS);
	settle(p);
}

static u32 count_pairs(const struct packer *p, u32 rare)
{
	u32 n = 0;

	for (u32 k = 0; k < SYMBOLS; k++)
		n += k % CHARS && p->freq[k] > rare;
	return n;
}

/*
 * The characters of the texts, then the pairs that appear several times: the
 * most frequent ones if there are too many. Also reserves the room for the list
 * of their uses.
 */
static void list_symbols(struct packer *p)
{
	u32 rare = RARE, at = 0;

	for (u32 i = 0; i < p->n; i++) {
		p->freq[symbol_at(p, i, 0)]++;
		if (p->s[i] != END)
			p->freq[symbol_at(p, i, 1)]++;
	}
	while (count_pairs(p, rare) > LEAVES - CHARS)
		rare++;
	for (u32 k = 0; k < SYMBOLS; k += CHARS)
		if (p->freq[k])
			p->symbols[p->num_symbols++] = (u16)k;
	p->num_single = p->num_symbols;
	for (u32 k = 0; k < SYMBOLS; k++) {
		p->first_use[k] = at;
		if (k % CHARS && p->freq[k] > rare) {
			p->symbols[p->num_symbols++] = (u16)k;
			at += p->freq[k];
		}
	}
	p->first_use[SYMBOLS] = at;
}

static void list_uses(struct packer *p)
{
	u32 *next = p->up; /* not used yet */

	for (u32 i = 0; i < p->n; i++)
		p->uses[i] = NOWHERE;

	for (u32 i = p->num_single; i < p->num_symbols; i++)
		next[i] = p->first_use[p->symbols[i]];
	for (u32 i = p->num_single; i < p->num_symbols; i++)
		p->place[p->symbols[i]] = (u16)i;
	for (u32 i = 0; i < p->count; i++) {
		const struct text *t = &p->texts[i];

		if (is_copy(p, i))
			continue;
		for (u32 at = t->at; at + 1 < t->at + t->chars; at++) {
			u32 k = p->place[symbol_at(p, at, 1)];

			if (k && (next[k] == p->first_use[p->symbols[k]] ||
				  p->uses[next[k] - 1] != i))
				p->uses[next[k]++] = i;
		}
	}
}

/* Lengths to start with. */
static void guess_lengths(struct packer *p)
{
	for (u32 i = 0; i < p->num_symbols; i++) {
		u32 k = p->symbols[i];

		p->leaves[i].symbol = k;
		if (i < p->num_single)
			p->len[k] = 8;
		else if (p->freq[k] > COMMON)
			p->len[k] = (u8)guess_length(p, k);
	}
}

/* --------------------------------- tree ------------------------------- */

/* Nodes by depth: those of a level that are not leaves have two children. */
static void make_tree(struct packer *p)
{
	u32 level = 0, end = 1;

	p->num_nodes = 1;
	for (u32 depth = 0; level < end; depth++) {
		u32 at = level;

		for (u32 k = 0; k < SYMBOLS; k++)
			if (p->len[k] == depth && depth) {
				p->nodes[at].symbol = k;
				p->nodes[at++].depth = depth;
			}
		for (; at < end; at++) {
			p->nodes[at].symbol = NOWHERE;
			p->nodes[at].depth = depth;
			p->nodes[at].child[0] = p->num_nodes++;
			p->nodes[at].child[1] = p->num_nodes++;
		}
		level = end;
		end = p->num_nodes;
	}
}

static void find_codes(struct packer *p)
{
	u32 stack[2 * LONGEST + 2][2], used = 1;

	stack[0][0] = 0;
	stack[0][1] = 0;
	while (used > 0) {
		const struct node *n = &p->nodes[stack[--used][0]];
		u32 code = stack[used][1];

		if (n->symbol != NOWHERE) {
			p->codes[n->symbol] = code;
			continue;
		}
		for (u32 bit = 0; bit < 2; bit++) {
			stack[used][0] = n->child[bit];
			stack[used++][1] = code << 1 | bit;
		}
	}
}

/* First byte of a text of `size` bits at least 8; zeros follow if shorter. */
static u32 first_byte(const struct packer *p, const struct text *t)
{
	u64 v = 0;
	u32 have = 0;

	for (u32 i = t->first; have < 8 && i < t->end; i++) {
		v = v << p->len[p->coded[i]] | p->codes[p->coded[i]];
		have += p->len[p->coded[i]];
	}
	return (u32)(have < 8 ? v << (8 - have) : v >> (have - 8)) & 0xff;
}

/* Bits used in the last byte: 1 to 8. */
static u32 tail_size(const struct text *t)
{
	return (t->size - 1) % 8 + 1;
}

/* These bits. */
static u32 tail(const struct packer *p, const struct text *t)
{
	u32 size = tail_size(t), have = 0;
	u64 v = 0;

	for (u32 i = t->end; have < size;) {
		u32 k = p->coded[--i];

		v |= (u64)p->codes[k] << have;
		have += p->len[k];
	}
	return (u32)v & ((1u << size) - 1);
}

/* A text of one byte does not start in another: it would end there too. */
static int can_follow(const struct text *t)
{
	return t->size > 8;
}

/*
 * Number of texts that can start in the last byte of another. The bits that end
 * a text accept the bytes that start with them: two such sets are separate, or
 * one holds the other. Serving the smallest sets first is therefore the best.
 */
static u32 count_links(const struct packer *p)
{
	u32 heads[256] = { 0 }, tails[9][256] = { { 0 } }, links = 0;

	for (u32 i = 0; i < p->count; i++) {
		const struct text *t = &p->texts[i];

		if (is_copy(p, i))
			continue;
		if (can_follow(t))
			heads[first_byte(p, t)]++;
		tails[tail_size(t)][tail(p, t)]++;
	}
	for (u32 size = 8; size > 0; size--)
		for (u32 k = 0; k < 1u << size; k++) {
			u32 n = sc_min(heads[k], tails[size][k]);

			links += n;
			heads[k] -= n;
			if (k & 1)
				heads[k / 2] = heads[k - 1] + heads[k];
		}
	return links;
}

/* Exchanges two parts of the tree that start at the same depth. */
static void swap_nodes(struct packer *p, u32 a, u32 b)
{
	struct node n = p->nodes[a];

	p->nodes[a] = p->nodes[b];
	p->nodes[b] = n;
}

/* Exchanges codes as long as it does not lower the number of links. */
static void choose_codes(struct packer *p)
{
	u32 random = 1, best;

	make_tree(p);
	find_codes(p);
	best = count_links(p);
	for (u32 i = 0; i < SWAPS; i++) {
		u32 a = next_random(&random) % p->num_nodes,
		    b = next_random(&random) % p->num_nodes, links;

		if (a == b || p->nodes[a].depth != p->nodes[b].depth)
			continue;
		swap_nodes(p, a, b);
		find_codes(p);
		links = count_links(p);
		if (links >= best) {
			best = links;
		} else {
			swap_nodes(p, a, b);
		}
	}
	find_codes(p);
}

/* --------------------------------- order ------------------------------ */

static u32 chain_end(struct packer *p, u32 i)
{
	while (p->texts[i].chain != i) {
		p->texts[i].chain = p->texts[p->texts[i].chain].chain;
		i = p->texts[i].chain;
	}
	return i;
}

/* The first 64 bits of a text; zeros follow if it is shorter. */
static u64 first_bits(const struct packer *p, const struct text *t)
{
	u64 v = 0;
	u32 have = 0;

	for (u32 i = t->first; have < 64 && i < t->end; i++) {
		u32 len = p->len[p->coded[i]], code = p->codes[p->coded[i]];

		have += len;
		v |= have > 64 ? (u64)code >> (have - 64) :
				 (u64)code << (64 - have);
	}
	return v;
}

/* The last 64 bits; undefined ones come first if it is shorter. */
static u64 last_bits(const struct packer *p, const struct text *t)
{
	u64 v = 0;
	u32 have = 0;

	for (u32 i = t->end; have < 64 && i > t->first;) {
		u32 k = p->coded[--i];

		v |= (u64)p->codes[k] << have;
		have += p->len[k];
	}
	return v;
}

struct head {
	u64 bits;
	u32 text;
};

static int by_bits(const void *a, const void *b)
{
	const struct head *x = a, *y = b;

	if (x->bits != y->bits)
		return x->bits < y->bits ? -1 : 1;
	return (x->text > y->text) - (x->text < y->text);
}

/*
 * Makes a text start in the last `shared` bytes of text i, of which `size` bits
 * are used, if one starts with these bits.
 */
static void link_text(struct packer *p, const struct head *heads, u32 count,
		      u32 i, u32 shared, u32 size)
{
	struct text *t = &p->texts[i];
	u64 key = last_bits(p, t) << (64 - size);
	u32 low = 0, high = count;

	while (low < high) {
		u32 middle = (low + high) / 2;

		if (heads[middle].bits < key)
			low = middle + 1;
		else
			high = middle;
	}
	for (; low < count && (heads[low].bits ^ key) >> (64 - size) == 0;
	     low++) {
		struct text *next = &p->texts[heads[low].text];

		if (next->shared || next->bytes <= shared ||
		    chain_end(p, heads[low].text) == i)
			continue;
		t->next = heads[low].text;
		t->chain = t->next;
		next->shared = shared;
		return;
	}
}

/* The longest overlaps first; for each, in the same order as count_links. */
static void link_texts(struct packer *p, struct head *heads)
{
	u32 count = 0;

	for (u32 i = 0; i < p->count; i++) {
		p->texts[i].next = NOWHERE;
		p->texts[i].chain = i;
		if (is_copy(p, i))
			continue;
		heads[count].bits = first_bits(p, &p->texts[i]);
		heads[count++].text = i;
	}
	qsort(heads, count, sizeof(*heads), by_bits);
	for (u32 size = 56; size > 0; size--)
		for (u32 i = 0; i < p->count; i++) {
			const struct text *t = &p->texts[i];

			if (!is_copy(p, i) && t->next == NOWHERE &&
			    t->size >= size && (t->size - size) % 8 == 0)
				link_text(p, heads, count, i, (size + 7) / 8,
					  size);
		}
}

/* -------------------------------- result ------------------------------ */

static void write_bits(u8 *out, u32 at, u32 code, u32 size)
{
	for (u32 i = 0; i < size; i++, at++)
		if (code >> (size - 1 - i) & 1)
			out[at / 8] |= (u8)(0x80 >> at % 8);
}

static void write_text(const struct packer *p, const struct text *t, u8 *out)
{
	u32 at = 8 * t->start;

	for (u32 i = t->first; i < t->end; i++) {
		u32 k = p->coded[i];

		write_bits(out, at, p->codes[k], p->len[k]);
		at += p->len[k];
	}
}

/* The nodes that are not leaves, in the order of p->nodes. */
static u32 write_tree(const struct packer *p, u8 *out)
{
	u16 *place = calloc(p->num_nodes, sizeof(*place));
	u32 used = 0, at = 0;

	if (!place)
		return 0;
	for (u32 i = 0; i < p->num_nodes; i++)
		if (p->nodes[i].symbol == NOWHERE)
			place[i] = (u16)(NODE * used++);
	for (u32 i = 0; i < p->num_nodes; i++) {
		const struct node *n = &p->nodes[i];

		for (u32 bit = 0; bit < 2 && n->symbol == NOWHERE; bit++) {
			const struct node *to = &p->nodes[n->child[bit]];
			u32 k = to->symbol, v = place[n->child[bit]];

			if (k != NOWHERE)
				v = LEAF | (k / CHARS) << 8 | k % CHARS;
			out[at++] = (u8)v;
			out[at++] = (u8)(v >> 8);
		}
	}
	free(place);
	return at;
}

/* Texts put in what remains at the end of the first bank. */
static u32 fill_gap(struct packer *p, u32 at)
{
	for (u32 left = BANK - at; left > 0; left--)
		for (u32 i = 0; i < p->count; i++) {
			struct text *t = &p->texts[i];

			if (is_copy(p, i) || t->bytes != left ||
			    t->start != NOWHERE || t->shared ||
			    t->next != NOWHERE)
				continue;
			t->start = at;
			return at + left;
		}
	return at;
}

/* Gives a place to the texts, chain after chain; returns the end. */
static u32 place_texts(struct packer *p, u32 at)
{
	for (u32 i = 0; i < p->count; i++)
		p->texts[i].start = NOWHERE;
	for (u32 i = 0; i < p->count; i++) {
		if (is_copy(p, i) || p->texts[i].shared ||
		    p->texts[i].start != NOWHERE)
			continue;
		for (u32 k = i; k != NOWHERE; k = p->texts[k].next) {
			struct text *t = &p->texts[k];
			u32 start = at - t->shared;

			if (at <= BANK && start + t->bytes > BANK) {
				fill_gap(p, at);
				start = BANK;
			}
			t->start = start;
			at = start + t->bytes;
		}
	}
	return at;
}

/* ---------------------------------- all ------------------------------- */

static void release(struct packer *p)
{
	free(p->texts);
	free(p->freq);
	free(p->len);
	free(p->best_len);
	free(p->codes);
	free(p->place);
	free(p->symbols);
	free(p->uses);
	free(p->first_use);
	free(p->leaves);
	free(p->weight);
	free(p->up);
	free(p->pair);
	free(p->coded);
	free(p->nodes);
}

static int get_memory(struct packer *p)
{
	p->texts = calloc(p->count, sizeof(*p->texts));
	p->freq = calloc(SYMBOLS, sizeof(*p->freq));
	p->len = calloc(SYMBOLS, sizeof(*p->len));
	p->best_len = calloc(SYMBOLS, sizeof(*p->best_len));
	p->codes = calloc(SYMBOLS, sizeof(*p->codes));
	p->place = calloc(SYMBOLS, sizeof(*p->place));
	p->symbols = calloc(LEAVES, sizeof(*p->symbols));
	p->uses = calloc(p->n, sizeof(*p->uses));
	p->first_use = calloc(SYMBOLS + 1, sizeof(*p->first_use));
	p->leaves = calloc(LEAVES, sizeof(*p->leaves));
	p->weight = calloc(2 * LEAVES, sizeof(*p->weight));
	p->up = calloc(2 * LEAVES, sizeof(*p->up));
	p->pair = calloc(p->n, sizeof(*p->pair));
	p->coded = calloc(p->n, sizeof(*p->coded));
	p->nodes = calloc(2 * LEAVES, sizeof(*p->nodes));
	return p->texts && p->freq && p->len && p->best_len && p->codes &&
	       p->place && p->symbols && p->uses && p->first_use && p->leaves &&
	       p->weight && p->up && p->pair && p->coded && p->nodes;
}

static u32 count_texts(const u8 *s, u32 n)
{
	u32 count = 0;

	for (u32 i = 0; i < n; i++) {
		if (s[i] >= CHARS || s[i] == 0)
			return 0;
		count += s[i] == END;
	}
	return n && s[n - 1] == END ? count : 0;
}

static int same_text(const struct packer *p, u32 a, u32 b)
{
	const u8 *x = p->s + p->texts[a].at, *y = p->s + p->texts[b].at;

	while (*x == *y && *x != END) {
		x++;
		y++;
	}
	return *x == *y;
}

/* Finds the texts, and copies to `once` those that are different. */
static u32 find_texts(struct packer *p, u8 *once)
{
	u32 at = 0, n = 0;

	for (u32 i = 0; i < p->count; i++) {
		struct text *t = &p->texts[i];
		u32 size = 1;

		t->at = at;
		while (p->s[at + size - 1] != END)
			size++;
		t->same = 0;
		while (!same_text(p, t->same, i))
			t->same++;
		if (t->same == i) {
			memcpy(once + n, p->s + at, size);
			t->first = n;
			t->chars = size;
			n += size;
		}
		at += size;
	}
	for (u32 i = 0; i < p->count; i++)
		p->texts[i].at = p->texts[i].first;
	return n;
}

/* The final leaves, and the texts as lists of symbols. */
static void split_texts(struct packer *p)
{
	u32 used = 0;

	for (u32 i = 0; i < p->count; i++) {
		struct text *t = &p->texts[i];
		u32 at = t->at, k;

		if (is_copy(p, i))
			continue;
		t->first = used;
		do {
			k = symbol_at(p, at, p->pair[at]);
			p->coded[used++] = (u16)k;
			t->size += p->len[k];
			at += 1 + p->pair[at];
		} while (k / CHARS != END && k % CHARS != END);
		t->end = used;
		t->bytes = (t->size + 7) / 8;
	}
}

static u32 write_all(struct packer *p, u8 *out, u32 room, unsigned int *starts)
{
	u8 *image = calloc(2 * BANK, 1);
	u32 size = image ? write_tree(p, image) : 0;

	if (size)
		size = place_texts(p, size);
	if (size > 2 * BANK || size > room)
		size = 0;
	for (u32 i = 0; i < p->count && size; i++) {
		if (!is_copy(p, i))
			write_text(p, &p->texts[i], image);
		if (starts)
			starts[i] = p->texts[p->texts[i].same].start;
	}
	if (size && out)
		memcpy(out, image, size);
	free(image);
	return size;
}

unsigned int SolarPackShadowrunTexts(const void *Texts, unsigned int TextSize,
				     void *Destination, unsigned int MaxSize,
				     unsigned int *Starts)
{
	struct packer p = { .s = Texts, .n = TextSize };
	u8 *once = NULL;
	struct head *heads = NULL;
	u32 size = 0;

	if (!Texts || TextSize > TEXT_MAX)
		return 0;
	p.count = count_texts(Texts, TextSize);
	if (p.count && get_memory(&p)) {
		once = calloc(TextSize, 1);
		heads = calloc(p.count, sizeof(*heads));
	}
	if (once && heads) {
		p.n = find_texts(&p, once);
		p.s = once;
		list_symbols(&p);
		if (p.num_single > 1) {
			list_uses(&p);
			guess_lengths(&p);
			choose_leaves(&p);
			split_texts(&p);
			choose_codes(&p);
			link_texts(&p, heads);
			size = write_all(&p, Destination, MaxSize, Starts);
		}
	}
	free(once);
	free(heads);
	release(&p);
	return size;
}
