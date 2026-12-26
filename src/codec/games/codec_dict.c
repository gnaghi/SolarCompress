/*
 * codec_dict.c - blocks and texts that rely on a dictionary of the ROM.
 *
 *   SC_TACTICS_OGRE_3         small blocks, copies taken from a dictionary
 *                             common to a table;
 *   SC_FF6_TEXT, SC_FF6_JAPAN_TEXT, SC_CHRONO_TRIGGER_TEXT,
 *   SC_SUPER_MARIO_RPG_TEXT, SC_BREATH_OF_FIRE_TEXT, SC_BREATH_OF_FIRE_2_TEXT
 *                             texts where a byte can stand for several
 *                             characters;
 *   SC_SHADOWRUN_TEXT, SC_DRAGON_QUEST_TEXT, SC_DRAGON_QUEST_5_TEXT
 *                             texts in Huffman codes, with a common tree.
 *
 * So the ROM must be open, even to compress. Format2 = position of the
 * dictionary. Formats established from the code of the games: block $81:F7CC,
 * reading of the words $C0:8088, $C2:58DD and $C0:60FF, tree $80:FE69.
 */
#include <string.h>

#include "codec/sfc_formats.h"

/*
 * Reads n bytes of the open file without changing the current position; returns
 * the number read.
 */
static u32 read_aside(u32 at, u8 *p, u32 n)
{
	u32 here = sc_tell(), got;

	sc_seek(at);
	got = sc_read(p, n);
	sc_seek(here);
	return got;
}

/* ------------------------- Tactics Ogre (3) -------------------------- */

/*
 * Header of a dictionary: method, number of length bits, and size of the blocks
 * for methods 0 to 2. A copy is written on 16 bits, high byte first:
 * length - 3, then position in the dictionary. The methods come down to three
 * encodings:
 *   RUNS    bit 7 set to 1: 1 to 128 bytes as is; to 0: copy (on the 15
 *           remaining bits);
 *   FLAGS   one flag byte for 8 items, 1 = byte, 0 = copy;
 *   TOKENS  %lllllccc: l bytes as is, then c copies.
 */
enum { RUNS, FLAGS, TOKENS };
#define SHORTEST 3u
#define WINDOW 0x8000u

struct dict {
	int kind;
	int sized; /* size written at the start of each block */
	u32 size; /* common size of the blocks, or 0 */
	u32 longest; /* longest copy */
	u32 offset_bits;
	const u8 *p;
	u32 n; /* reachable bytes of the dictionary */
};

static struct dict open_dict(struct sc_job *j)
{
	static const u8 kinds[] = { RUNS, FLAGS, TOKENS, RUNS, FLAGS, TOKENS };
	u8 *p = sc_alloc(j, WINDOW + 4);
	u32 got = j->fmt2 ? read_aside(j->fmt2, p, WINDOW + 4) : 0, head = 2,
	    copy_bits;
	struct dict d;

	if (got < 5 || p[1] < 1 || p[1] > 7)
		sc_fail(j);
	memset(&d, 0, sizeof(d));
	d.kind = kinds[sc_min(p[0], 5)];
	d.sized = p[0] == 3 || p[0] == 4;
	if (p[0] < 3) {
		d.size = sc_pair(p + 2);
		head = 4;
		if (d.size == 0)
			sc_fail(j);
	}
	copy_bits = d.kind == RUNS ? 15 : 16;
	d.longest = SHORTEST + (1u << p[1]) - 1;
	d.offset_bits = copy_bits - p[1];
	d.p = p + head;
	d.n = sc_min(got - head, 1u << d.offset_bits);
	/* The last copies can go past the maximum position. */
	d.n = sc_min(d.n + d.longest - 1, got - head);
	return d;
}

static void dict_copy(struct sc_job *j, const struct dict *d, struct sc_in *in)
{
	u32 v = sc_u8(in) << 8, n, at;

	v |= sc_u8(in);
	if (d->kind == RUNS)
		v &= 0x7fff;
	n = (v >> d->offset_bits) + SHORTEST;
	at = v & ((1u << d->offset_bits) - 1);
	if (at + n > d->n)
		sc_fail(j);
	for (u32 i = 0; i < n; i++)
		sc_put(j, d->p[at + i]);
}

void sc_tactics_ogre_3_decode(struct sc_job *j)
{
	struct dict d = open_dict(j);
	struct sc_in in = sc_open(j, 0, 0);
	u32 size = d.sized ? sc_u16(&in) : d.size, t;

	if (d.sized && size == 0)
		sc_fail(j);
	if (size)
		j->limit = size; /* going past it is an error */
	if (d.kind == RUNS) {
		while (sc_more(j)) {
			t = in.pos < in.end ? in.p[in.pos] : 0;
			if (t & 0x80) {
				in.pos++;
				sc_raw(&in, (t & 0x7f) + 1);
			} else {
				dict_copy(j, &d, &in);
			}
		}
	} else if (d.kind == FLAGS) {
		while (sc_more(j)) {
			t = sc_u8(&in);
			for (u32 bit = 0x80; bit != 0 && sc_more(j);
			     bit >>= 1) {
				if (t & bit)
					sc_put(j, sc_u8(&in));
				else
					dict_copy(j, &d, &in);
			}
		}
	} else {
		while (size == 0 || sc_more(j)) {
			t = sc_u8(&in);
			if (t == 0) {
				if (size)
					sc_fail(j);
				break;
			}
			sc_raw(&in, t >> 3);
			for (t &= 7; t != 0; t--)
				dict_copy(j, &d, &in);
		}
	}
	sc_done(&in);
}

/*
 * Longest possible copy for each position of the source: length and place.
 */
struct found {
	u16 len, at;
};

static struct found *find_copies(struct sc_job *j, const struct dict *d)
{
	enum { HASH = 0x4000 };
	u32 *head = sc_alloc(j, HASH * sizeof(*head));
	u32 *next = sc_alloc(j, (d->n + 1) * sizeof(*next));
	struct found *f = sc_alloc(j, (j->n + 1) * sizeof(*f));
	u32 starts = d->n < SHORTEST ?
			     0 :
			     sc_min(d->n - SHORTEST + 1, 1u << d->offset_bits);

#define KEY(p) \
	(((u32)(p)[0] * 0x9e5u ^ (u32)(p)[1] << 5 ^ (u32)(p)[2] * 0x35u) % HASH)
	for (u32 i = starts; i-- > 0;) {
		u32 k = KEY(d->p + i);

		next[i] = head[k];
		head[k] = i + 1;
	}
	for (u32 i = 0; i + SHORTEST <= j->n; i++) {
		u32 most = sc_min(d->longest, j->n - i);

		for (u32 c = head[KEY(j->src + i)]; c != 0 && f[i].len < most;
		     c = next[c - 1]) {
			u32 n = 0, room = sc_min(most, d->n - (c - 1));

			while (n < room && d->p[c - 1 + n] == j->src[i + n])
				n++;
			if (n >= SHORTEST && n > f[i].len) {
				f[i].len = (u16)n;
				f[i].at = (u16)(c - 1);
			}
		}
	}
#undef KEY
	return f;
}

static void put_copy(struct sc_out *o, const struct dict *d, u32 at, u32 n)
{
	sc_w16b(o, (n - SHORTEST) << d->offset_bits | at);
}

/*
 * RUNS and FLAGS: from the end to the start. step[i] = bytes as is, or COPY
 * + length.
 */
#define COPY 0x10000u

static void encode_simple(struct sc_job *j, const struct dict *d,
			  const struct found *f, struct sc_out *o)
{
	u32 *cost = sc_alloc(j, (j->n + 1) * sizeof(*cost));
	u32 *step = sc_alloc(j, (j->n + 1) * sizeof(*step));
	int flags = d->kind == FLAGS;
	u32 copy = flags ? 17 : 2, most = flags ? 1 : 128;

	for (u32 i = j->n; i-- > 0;) {
		cost[i] = SC_NIL;
		for (u32 n = SHORTEST; n <= f[i].len; n++)
			if (cost[i + n] + copy <= cost[i]) {
				cost[i] = cost[i + n] + copy;
				step[i] = COPY + n;
			}
		for (u32 n = 1; n <= sc_min(most, j->n - i); n++) {
			u32 c = cost[i + n] + (flags ? 9 : 1 + n);

			if (c < cost[i]) {
				cost[i] = c;
				step[i] = n;
			}
		}
	}
	for (u32 i = 0, item = 0, unit = 0; i < j->n; item++) {
		int is_copy = step[i] >= COPY;
		u32 n = step[i] % COPY;

		if (flags && item % 8 == 0) {
			unit = o->n;
			sc_w8(o, 0);
		}
		if (is_copy)
			put_copy(o, d, f[i].at, n);
		else if (flags)
			o->p[unit] |= (u8)(0x80 >> item % 8);
		else
			sc_w8(o, 0x80 | (n - 1));
		if (!is_copy)
			sc_wn(o, j->src + i, n);
		i += n;
	}
}

/*
 * TOKENS: from the start to the end. States: 0 to 31 bytes, then 1 to 7 copies,
 * of the current token.
 */
#define MAX_RAW 31u
#define STATES (MAX_RAW + 1 + 7)

struct node {
	u32 cost;
	u8 from; /* previous state */
	u8 fresh; /* a token starts here */
	u16 len; /* 0: byte as is; otherwise length of the copy */
};

static void reach(struct node *n, u32 cost, u32 from, u32 fresh, u32 len)
{
	if (cost < n->cost) {
		n->cost = cost;
		n->from = (u8)from;
		n->fresh = (u8)fresh;
		n->len = (u16)len;
	}
}

/* Tries the possible continuations at i; `f` gives the copy found. */
static void extend_tokens(struct node (*node)[STATES], u32 i,
			  const struct found *f)
{
	struct node *here = node[i];
	u32 first = 0, c;

	for (u32 s = 1; s < STATES; s++)
		if (here[s].cost < here[first].cost)
			first = s;
	c = here[first].cost;
	if (c == SC_NIL)
		return;
	/* New token, from the best state. */
	reach(&node[i + 1][1], c + 2, first, 1, 0);
	for (u32 n = SHORTEST; n <= f->len; n++)
		reach(&node[i + n][MAX_RAW + 1], c + 3, first, 1, n);
	/* Token continued. */
	for (u32 s = 1; s < STATES; s++) {
		u32 next = s < MAX_RAW ? MAX_RAW + 1 : s + 1;

		c = here[s].cost;
		if (c == SC_NIL)
			continue;
		if (s < MAX_RAW)
			reach(&node[i + 1][s + 1], c + 1, s, 0, 0);
		if (s < STATES - 1)
			for (u32 n = SHORTEST; n <= f->len; n++)
				reach(&node[i + n][next], c + 2, s, 0, n);
	}
}

static void encode_tokens(struct sc_job *j, const struct dict *d,
			  const struct found *f, struct sc_out *o)
{
	struct node(*node)[STATES] = sc_alloc(j, (j->n + 1) * sizeof(*node));
	/* length, by position */
	u16 *path = sc_alloc(j, (j->n + 1) * sizeof(*path));
	u8 *fresh = sc_alloc(j, j->n + 1);
	u32 best = 0;

	for (u32 i = 0; i <= j->n; i++)
		for (u32 s = 0; s < STATES; s++)
			node[i][s].cost = i + s ? SC_NIL : 0;
	for (u32 i = 0; i < j->n; i++)
		extend_tokens(node, i, &f[i]);
	for (u32 s = 1; s < STATES; s++)
		if (node[j->n][s].cost < node[j->n][best].cost)
			best = s;
	for (u32 i = j->n, s = best; i > 0;) {
		const struct node *n = &node[i][s];

		i -= n->len ? n->len : 1;
		path[i] = n->len;
		fresh[i] = n->fresh;
		s = n->from;
	}
	for (u32 i = 0, token = 0; i < j->n; i += path[i] ? path[i] : 1) {
		if (fresh[i]) {
			token = o->n;
			sc_w8(o, 0);
		}
		if (path[i]) {
			put_copy(o, d, f[i].at, path[i]);
			o->p[token] = (u8)(o->p[token] + 1);
		} else {
			sc_w8(o, j->src[i]);
			o->p[token] = (u8)(o->p[token] + 8);
		}
	}
}

void sc_tactics_ogre_3_encode(struct sc_job *j)
{
	struct dict d = open_dict(j);
	struct sc_out o = sc_new(j, 0, 0);
	struct found *f;

	if (d.size && d.size != j->n)
		sc_fail(j);
	f = find_copies(j, &d);
	if (d.sized)
		sc_w16(&o, j->n);
	if (d.kind == TOKENS)
		encode_tokens(j, &d, f, &o);
	else
		encode_simple(j, &d, f, &o);
	if (d.kind == TOKENS && d.size == 0)
		sc_w8(&o, 0);
	sc_offer(j, &o);
}

/* ------------------------------- texts ------------------------------- */

/*
 * A text ends with a code of `ends`. The codes [first, first + words) stand for
 * a word; those of `args` (one bit per code of [codes, codes + 0x20), as for
 * `ends`) are followed by a byte, which can itself designate a word after the
 * code `far_code`.
 */
struct words {
	u32 at; /* usual position of the dictionary */
	enum { PAIRS, COUNTED, ENDED, ENDED_IN_BANK, BOUNDED } kind;
	u32 first, words;
	u32 args, ends;
	u32 far_code, far_least; /* lowest byte that designates a word */
	u32 far_shift; /* word = byte + far_shift */
	u32 table; /* size of the address table */
	u32 codes; /* first command code */
	u32 base; /* to add to the addresses of the words */
	u32 stop; /* last byte of a word (ENDED, ENDED_IN_BANK) */
	u32 before; /* bytes of words stored before the table */
};

#define BIT(c) (1u << (c))
/* Words of two characters. */
const struct words sc_ff6_text = {
	.at = 0xdfa0,
	.kind = PAIRS,
	.first = 0x80,
	.words = 128,
	.args = BIT(0x11) | BIT(0x14) | BIT(0x16) | BIT(0x17) | BIT(0x18) |
		BIT(0x1c) | BIT(0x1d) | BIT(0x1e) | BIT(0x1f),
	.ends = BIT(0),
};

/*
 * Japanese version: 16-bit addresses in the bank, words terminated by 0. The
 * codes 0x17, 0x18 and 0x1c to 0x1f start a two-byte character.
 */
const struct words sc_ff6_japan_text = {
	.at = 0x8bb0,
	.kind = ENDED_IN_BANK,
	.first = 0xd8,
	.words = 24,
	.args = BIT(0x11) | BIT(0x14) | BIT(0x16) | BIT(0x17) | BIT(0x18) |
		BIT(0x1c) | BIT(0x1d) | BIT(0x1e) | BIT(0x1f),
	.ends = BIT(0),
};

/*
 * 16-bit addresses in the bank, then number of characters and characters.
 */
const struct words sc_chrono_text = {
	.at = 0x1efa00,
	.kind = COUNTED,
	.first = 0x21,
	.words = 127,
	.args = BIT(1) | BIT(2) | BIT(3) | BIT(0x12),
	.ends = BIT(0),
	.far_code = 0x12,
	.far_least = 8,
	.far_shift = 0x17,
};

/* Distances from the table + 0x100, then characters terminated by 0. */
const struct words sc_mario_rpg_text = {
	.at = 0x249000,
	.kind = ENDED,
	.first = 0x0e,
	.words = 10,
	.args = BIT(0x0b) | BIT(0x0d) | BIT(0x1c) | BIT(0x1d) | BIT(0x1e) |
		BIT(0x1f),
	.ends = BIT(0) | BIT(6),
	.far_code = 0x1c,
	.far_least = 0x10,
	.table = 0x100,
	.base = 0x100,
};

/*
 * 16-bit addresses in the LoROM bank; a word ends where the next one starts.
 */
const struct words sc_zelda_text = { .at = 0x74703,
				     .kind = BOUNDED,
				     .first = 0x88,
				     .words = 97,
				     .args = BIT(0x0b) | BIT(0x0c) | BIT(0x0d) |
					     BIT(0x0e) | BIT(0x17) | BIT(0x18) |
					     BIT(0x19) | BIT(0x1a),
				     .ends = BIT(0x1f),
				     .codes = 0x60 };

/*
 * Breath of Fire: $03 then a byte designates one of the 256 words. Addresses
 * from the table; a word ends with $03.
 */
const struct words sc_breath_text = {
	.at = 0x63400,
	.kind = ENDED,
	.args = BIT(3) | BIT(7) | BIT(8) | BIT(9) | BIT(0x0a) | BIT(0x0b) |
		BIT(0x0c) | BIT(0x0d),
	.ends = BIT(1),
	.far_code = 3,
	.table = 0x200,
	.stop = 3,
};

/*
 * Breath of Fire II: likewise; addresses from $D000, before the table; words
 * with their size.
 */
const struct words sc_breath_2_text = {
	.at = 0x22de00,
	.kind = COUNTED,
	.args = BIT(3) | BIT(7) | BIT(8) | BIT(9) | BIT(0x0a) | BIT(0x0b) |
		BIT(0x10) | BIT(0x11),
	.ends = BIT(1),
	.far_code = 3,
	.table = 0x200,
	.base = 0xd000,
	.before = 0xe00,
};

struct text {
	const struct words *f;
	u8 *rom; /* from the dictionary to the end of its bank */
	u32 n;
	const u8 *table; /* addresses of the words */
};

static struct text open_text(struct sc_job *j)
{
	struct text t = { j->param, NULL, 0, NULL };
	u32 header = sc_file_size() % SC_LOROM_BANK == 0x200 ? 0x200 : 0;
	u32 at = j->fmt2 ? j->fmt2 : t.f->at + header;
	u32 size = t.f->kind == PAIRS ? 2 * t.f->words :
					0x10000 - (at - header) % 0x10000;

	if (t.f->kind == BOUNDED)
		size = SC_LOROM_BANK - (at - header) % SC_LOROM_BANK;

	if (at < t.f->before)
		sc_fail(j);
	size += t.f->before;
	t.rom = sc_alloc(j, size);
	t.n = read_aside(at - t.f->before, t.rom, size);
	t.table = t.rom + t.f->before;
	if (t.n < t.f->before + sc_max(2 * t.f->words, t.f->table))
		sc_fail(j);
	return t;
}

static int is_end(const struct words *f, u32 c)
{
	return c - f->codes < 0x20 && (f->ends >> (c - f->codes) & 1);
}

static u32 has_arg(const struct words *f, u32 c)
{
	return c - f->codes < 0x20 && f->args >> (c - f->codes) & 1;
}

/* Contents of word i; returns its size, 0 if it is unusable. */
static u32 word(const struct text *t, u32 i, const u8 **p)
{
	const struct words *f = t->f;
	u32 at, n = 0;

	if (f->kind == PAIRS) {
		*p = t->rom + 2 * i;
		return 2;
	}
	if (2 * i + 2 > (f->table ? f->table : 2 * f->words) ||
	    2 * i + 2 > t->n)
		return 0;
	at = sc_pair(t->table + 2 * i);
	if (f->kind == BOUNDED) {
		/* t->rom also stops at the end of the bank */
		u32 start = 0x10000 - t->n;

		if (2 * i + 4 > t->n)
			return 0;
		n = sc_pair(t->rom + 2 * i + 2);
		if (at < start || n < at)
			return 0;
		*p = t->rom + at - start;
		return n - at;
	}
	if (f->kind == ENDED || f->kind == ENDED_IN_BANK) {
		/* t->rom stops at the end of the bank */
		at += f->kind == ENDED ? f->base : t->n - 0x10000;
		if (at >= t->n)
			return 0;
		*p = t->rom + at;
		while (at + n < t->n && t->rom[at + n] != f->stop)
			n += 1 + has_arg(f, t->rom[at + n]);
		return at + n < t->n ? n : 0;
	}
	/* Address in the bank; t->rom stops at the end of the latter. */
	at += f->base;
	if (at < 0x10000 - t->n || at - (0x10000 - t->n) + 1 >= t->n)
		return 0;
	at -= 0x10000 - t->n;
	*p = t->rom + at + 1;
	for (u32 left = t->rom[at]; left != 0; left--)
		n += has_arg(f, (*p)[sc_min(n, t->n - at - 2)]) ? 2 : 1;
	return at + 1 + n <= t->n ? n : 0;
}

/* Word designated by c (and by the next byte), or SC_NIL. */
static u32 word_of(const struct words *f, u32 c, u32 arg)
{
	if (c - f->first < f->words)
		return c - f->first;
	if (f->far_code && c == f->far_code && arg >= f->far_least)
		return arg + f->far_shift;
	return SC_NIL;
}

void sc_text_decode(struct sc_job *j)
{
	struct text t = open_text(j);
	struct sc_in in = sc_open(j, 0, 0);
	u32 c;

	do {
		u32 arg = 0, two, w;
		const u8 *p = NULL;

		c = sc_u8(&in);
		two = has_arg(t.f, c);
		if (two)
			arg = sc_u8(&in);
		w = word_of(t.f, c, arg);
		if (w != SC_NIL) {
			u32 n = word(&t, w, &p);

			if (n == 0)
				sc_fail(j);
			for (u32 i = 0; i < n; i++)
				sc_put(j, p[i]);
		} else {
			sc_put(j, c);
			if (two)
				sc_put(j, arg);
		}
	} while (!is_end(t.f, c));
	sc_done(&in);
}

/*
 * Marks the start of each character. Only a complete text, without word codes,
 * has a compressed form that gives it back.
 */
static u8 *text_starts(struct sc_job *j, const struct words *f)
{
	u8 *start = sc_alloc(j, j->n + 1);

	for (u32 i = 0; i < j->n;) {
		u32 c = j->src[i], two = has_arg(f, c);

		if (is_end(f, c) != (i == j->n - 1) || i + two >= j->n ||
		    word_of(f, c, two ? j->src[i + 1] : 0) != SC_NIL)
			sc_fail(j);
		start[i] = 1;
		i += 1 + two;
	}
	start[j->n] = 1;
	return start;
}

/* Best word to use at i; *step receives its number + 1, or 0. */
static void text_step(struct sc_job *j, struct text *t, const u8 *start, u32 i,
		      u32 *cost, u32 *step)
{
	const struct words *f = t->f;
	u32 far_words = f->far_code ? 0x100 + f->far_shift : 0,
	    n = 1 + has_arg(f, j->src[i]);

	cost[i] = cost[i + n] + n;
	for (u32 w = 0; w < sc_max(f->words, far_words); w++) {
		u32 far_word = w >= f->words, size;
		const u8 *p = NULL;

		if (far_word && w < f->far_least + f->far_shift)
			continue;
		size = word(t, w, &p);
		if (size == 0 || size > j->n - i || !start[i + size] ||
		    memcmp(p, j->src + i, size) != 0)
			continue;
		if (cost[i + size] + 1 + far_word < cost[i]) {
			cost[i] = cost[i + size] + 1 + far_word;
			*step = w + 1;
		}
	}
}

void sc_text_encode(struct sc_job *j)
{
	struct text t = open_text(j);
	const struct words *f = t.f;
	const u8 *start = text_starts(j, f);
	u32 *cost = sc_alloc(j, (j->n + 1) * sizeof(*cost));
	/* number of the word + 1 */
	u32 *step = sc_alloc(j, (j->n + 1) * sizeof(*step));
	struct sc_out o = sc_new(j, 0, 0);

	for (u32 i = j->n; i-- > 0;)
		if (start[i])
			text_step(j, &t, start, i, cost, &step[i]);
	for (u32 i = 0; i < j->n;) {
		const u8 *p = NULL;
		u32 w = step[i] - 1;

		if (step[i] == 0) {
			u32 n = 1 + has_arg(f, j->src[i]);

			sc_wn(&o, j->src + i, n);
			i += n;
			continue;
		}
		if (w < f->words) {
			sc_w8(&o, f->first + w);
		} else {
			sc_w8(&o, f->far_code);
			sc_w8(&o, w - f->far_shift);
		}
		i += word(&t, w, &p);
	}
	sc_offer(j, &o);
}

/* ------------------------------ Shadowrun ---------------------------- */

/*
 * One Huffman tree common to all the texts. A node: two 16-bit words, for bits
 * 0 and 1. Bit 15 set to 0: distance of the next node from the start of the
 * tree; to 1: leaf, a 7-bit character in the high byte, and a second one in the
 * low byte if it is not zero. $0A ends the text.
 */
#define SR_TREE 0xe8000u
#define SR_SIZE 0x8004u
#define SR_LEAF 0x8000u
#define SR_END 0x0au
#define SR_LONGEST 32u /* longest code used by the encoder, in bits */

struct sr_code {
	u32 bits, len; /* len = 0: no code */
};

static const u8 *sr_open(struct sc_job *j)
{
	u32 header = sc_file_size() % SC_LOROM_BANK == 0x200 ? 0x200 : 0;
	u8 *tree = sc_alloc(j, SR_SIZE);

	/* The rest of the tree, if the file ends before it, stays zero. */
	if (read_aside(j->fmt2 ? j->fmt2 : SR_TREE + header, tree, SR_SIZE) < 4)
		sc_fail(j);
	return tree;
}

void sc_shadowrun_text_decode(struct sc_job *j)
{
	const u8 *tree = sr_open(j);
	struct sc_in in = sc_open(j, 0, SC_MSB8);
	u32 c;

	do {
		u32 v = 0;

		do
			v = sc_pair(tree + v + 2 * sc_bit(&in));
		while (!(v & SR_LEAF));
		c = v >> 8 & 0x7f;
		sc_put(j, c);
		if (c != SR_END && (v & 0x7f)) {
			c = v & 0x7f;
			sc_put(j, c);
		}
	} while (c != SR_END);
	sc_done(&in);
}

/*
 * Code of each leaf, stored at first character * 128 + second. Breadth-first
 * traversal: the first code found is the shortest.
 */
static struct sr_code *sr_codes(struct sc_job *j, const u8 *tree)
{
	struct sr_node {
		u32 at;
		struct sr_code code;
	} *queue = sc_alloc(j, SR_LEAF * sizeof(*queue));
	struct sr_code *codes = sc_alloc(j, 0x4000 * sizeof(*codes));
	u8 *seen = sc_alloc(j, SR_LEAF);
	u32 used = 1;

	seen[0] = 1;
	for (u32 i = 0; i < used; i++) {
		struct sr_node n = queue[i];

		if (n.code.len == SR_LONGEST)
			break;
		n.code.len++;
		for (u32 bit = 0; bit < 2; bit++) {
			u32 v = sc_pair(tree + n.at + 2 * bit), leaf;
			struct sr_code c = { n.code.bits << 1 | bit,
					     n.code.len };

			if (!(v & SR_LEAF)) {
				if (!seen[v]) {
					seen[v] = 1;
					queue[used].at = v;
					queue[used++].code = c;
				}
				continue;
			}
			leaf = (v >> 8 & 0x7f) << 7;
			if (leaf != SR_END << 7)
				leaf |= v & 0x7f;
			if (codes[leaf].len == 0)
				codes[leaf] = c;
		}
	}
	return codes;
}

void sc_shadowrun_text_encode(struct sc_job *j)
{
	const struct sr_code *codes = sr_codes(j, sr_open(j));
	u32 *cost = sc_alloc(j, (j->n + 1) * sizeof(*cost));
	u8 *pair = sc_alloc(j, j->n + 1);
	struct sc_out o = sc_new(j, 0, SC_MSB8);

	for (u32 i = j->n; i-- > 0;) {
		u32 c = j->src[i], len;

		if (c > 0x7f || (c == SR_END) != (i == j->n - 1))
			sc_fail(j);
		cost[i] = SC_NIL;
		len = codes[c << 7].len;
		if (len && cost[i + 1] != SC_NIL)
			cost[i] = cost[i + 1] + len;
		if (i + 2 > j->n || j->src[i + 1] == 0)
			continue;
		len = codes[c << 7 | j->src[i + 1]].len;
		if (len && cost[i + 2] != SC_NIL &&
		    cost[i + 2] + len < cost[i]) {
			cost[i] = cost[i + 2] + len;
			pair[i] = 1;
		}
	}
	if (cost[0] == SC_NIL)
		sc_fail(j); /* character missing from the tree */
	for (u32 i = 0; i < j->n; i += 1 + pair[i]) {
		const struct sr_code *c =
			&codes[j->src[i] << 7 | (pair[i] ? j->src[i + 1] : 0)];

		sc_wbits(&o, c->bits, c->len);
	}
	sc_offer(j, &o);
}

/* ---------------------- Dragon Quest III, V and VI ------------------- */

/*
 * Huffman trees, in two tables of 16-bit words: for bit 0 and for bit 1. In III
 * and VI, bit 15 set to 1: place of the next node; to 0: a character. In V, it
 * is the opposite, and the node is given by its number. The root is the last
 * node. The game chains all its messages to the bit, and keeps the position of
 * one out of eight (V: out of sixteen).
 * Format2: bits 0-2 = first bit of the first byte, in reading order;
 * bit 3 = tree; next bits = number of messages, 0 meaning 1.
 */
#define DQ_NODE 0x8000u
#define DQ_LONGEST 32u /* longest code used by the encoder, in bits */

struct dq_trees {
	struct dq_tree {
		u32 at[2]; /* tables of bits 0 and 1 */
		u32 root;
		u32 ends[3]; /* characters that end a message */
		u32 mask; /* V: useful bits of a word; 0 for the other games */
		int order;
	} t[2];
};

/* III, then VI */
const struct dq_trees sc_dq_trees = { {
	{ { 0x159d3, 0x161a7 }, 0x7d2, { 0xac, 0xae, 0xae }, 0, SC_MSB8 },
	{ { 0x167be, 0x1700e }, 0x84e, { 0xac, 0xae, 0xae }, 0, SC_MSB8 },
} };

/* V: dialogues, then names */
const struct dq_trees sc_dq5_trees = { {
	{ { 0x121472, 0x120cb6 },
	  0x7ba,
	  { 0x1001, 0x1010, 0x1018 },
	  0x1fff,
	  SC_LSB8 },
	{ { 0x121d18, 0x121c2e }, 0xe8, { 0xe7, 0xef, 0xfe }, 0xff, SC_LSB8 },
} };

struct dq_text {
	const struct dq_tree *g;
	const u8 *tree; /* the two tables, one after the other */
	u32 root, skip, messages;
};

static struct dq_text dq_open(struct sc_job *j)
{
	const struct dq_trees *trees = j->param;
	const struct dq_tree *g = &trees->t[j->fmt2 >> 3 & 1];
	u32 header = sc_file_size() % SC_LOROM_BANK == 0x200 ? 0x200 : 0;
	u32 size = g->root + 2;
	u8 *tree = sc_alloc(j, 2 * size);
	struct dq_text t = { g, tree, g->root, j->fmt2 & 7, j->fmt2 >> 4 };

	for (u32 bit = 0; bit < 2; bit++)
		if (read_aside(g->at[bit] + header, tree + bit * size, size) <
		    size)
			sc_fail(j);
	if (t.messages == 0)
		t.messages = 1;
	return t;
}

/* What follows node `at` for this bit: a character, or DQ_NODE + a node. */
static u32 dq_step(struct sc_job *j, const struct dq_text *t, u32 at, u32 bit)
{
	u32 v;

	if (at > t->root)
		sc_fail(j);
	v = sc_pair(t->tree + at + bit * (t->root + 2));
	if (t->g->mask == 0)
		return v;
	return v & DQ_NODE ? v & t->g->mask : DQ_NODE | (v & t->g->mask) * 2;
}

static int dq_end(const struct dq_text *t, u32 c)
{
	return c == t->g->ends[0] || c == t->g->ends[1] || c == t->g->ends[2];
}

void sc_dragon_quest_text_decode(struct sc_job *j)
{
	struct dq_text t = dq_open(j);
	struct sc_in in = sc_open(j, 0, t.g->order);

	sc_bits(&in, t.skip);
	while (t.messages > 0) {
		u32 v = t.root | DQ_NODE;

		while (v & DQ_NODE)
			v = dq_step(j, &t, v & ~DQ_NODE, sc_bit(&in));
		sc_put(j, v & 0xff);
		sc_put(j, v >> 8);
		if (dq_end(&t, v))
			t.messages--;
	}
	sc_done(&in);
}

/* Code of each character. Breadth-first traversal: the shortest first. */
static struct sr_code *dq_codes(struct sc_job *j, const struct dq_text *t)
{
	struct dq_node {
		u32 at;
		struct sr_code code;
	} *queue = sc_alloc(j, (t->root + 1) * sizeof(*queue));
	struct sr_code *codes = sc_alloc(j, DQ_NODE * sizeof(*codes));
	u8 *seen = sc_alloc(j, t->root + 1);
	u32 used = 1;

	queue[0].at = t->root;
	seen[t->root] = 1;
	for (u32 i = 0; i < used; i++) {
		struct dq_node n = queue[i];

		if (n.code.len == DQ_LONGEST)
			break;
		n.code.len++;
		for (u32 bit = 0; bit < 2; bit++) {
			u32 v = dq_step(j, t, n.at, bit), at = v & ~DQ_NODE;
			struct sr_code c = { n.code.bits << 1 | bit,
					     n.code.len };

			if (!(v & DQ_NODE)) {
				if (codes[v].len == 0)
					codes[v] = c;
			} else if (at <= t->root && !seen[at]) {
				seen[at] = 1;
				queue[used].at = at;
				queue[used++].code = c;
			}
		}
	}
	return codes;
}

void sc_dragon_quest_text_encode(struct sc_job *j)
{
	struct dq_text t = dq_open(j);
	const struct sr_code *codes = dq_codes(j, &t);
	struct sc_out o = sc_new(j, 0, t.g->order);

	sc_wbits(&o, 0, t.skip);
	for (u32 i = 0; i < j->n; i += 2) {
		u32 c = sc_pair(j->src + i);

		/* character missing from the tree, or after the last message */
		if (c >= DQ_NODE || codes[c].len == 0 || t.messages == 0)
			sc_fail(j);
		for (u32 bit = codes[c].len; bit-- > 0;)
			sc_wbit(&o, codes[c].bits >> bit & 1);
		if (dq_end(&t, c))
			t.messages--;
	}
	if (t.messages > 0)
		sc_fail(j); /* message without end */
	sc_offer(j, &o);
}
