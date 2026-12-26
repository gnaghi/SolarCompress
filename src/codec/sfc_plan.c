/*
 * sfc_plan.c - choice of the cheapest sequence of commands (SC_SFC_* formats).
 *
 * The minimum cost to write the end of the block is computed for each position,
 * starting from the last byte: cost(i) = min, over the commands c and their
 * possible lengths n, of cost(c, n) + cost(i + n). Two structures avoid trying
 * every length and every copy:
 *   - a tree of minimums per form of cost (Window), which gives the best length
 *     of an interval;
 *   - a suffix array (Matcher), where the longest copy is the nearest allowed
 *     position in alphabetical order.
 * The result is optimal for the commands described; at equal cost, the shortest
 * wins.
 */
#include <stdlib.h>
#include <string.h>

#include "codec/sfc_core.h"

#define INFINITE 0x3fffffffu
#define CMD_MAX 1600u
#define WINDOW_MAX 128u
#define QUERY_MAX 96u
#define NO_QUERY 0xffu

/* ================================================================== */
/* Copy search */
/* ================================================================== */

struct matcher {
	u32 n, leaves, levels;
	u32 *rank; /* position -> rank in alphabetical order */
	u32 *order; /* rank -> position */
	/* common[k * n + r]: prefix common to ranks r .. r + 2^k */
	u32 *common;
	/* tree of the maximum positions, by parity if needed */
	int32_t *near[2];
};

/* Suffix sort by prefix doubling, in two counting sorts. */
static void sort_suffixes(struct sc_job *j, struct matcher *m, const u8 *s)
{
	u32 n = m->n, classes = 256, buckets = (n > 256 ? n : 256) + 1;
	u32 *order = m->order, *rank = m->rank;
	u32 *second = sc_alloc(j, n * sizeof(*second));
	u32 *fresh = sc_alloc(j, n * sizeof(*fresh));
	u32 *count = sc_alloc(j, buckets * sizeof(*count));

	for (u32 i = 0; i < n; i++) {
		rank[i] = s[i];
		second[i] = i;
	}
	for (u32 width = 0;; width = width ? width * 2 : 1) {
		if (width) { /* sort by the second half-prefix */
			u32 k = 0;

			for (u32 i = n - sc_min(width, n); i < n; i++)
				second[k++] = i;
			for (u32 r = 0; r < n; r++)
				if (order[r] >= width)
					second[k++] = order[r] - width;
		}
		memset(count, 0, buckets * sizeof(*count));
		for (u32 i = 0; i < n; i++)
			count[rank[i]]++;
		for (u32 c = 1; c < classes; c++)
			count[c] += count[c - 1];
		for (u32 i = n; i-- > 0;)
			order[--count[rank[second[i]]]] = second[i];

		fresh[order[0]] = 0;
		classes = 1;
		for (u32 r = 1; r < n; r++) {
			u32 a = order[r - 1], b = order[r];
			int same = rank[a] == rank[b];

			if (same && width) {
				int ea = a + width >= n, eb = b + width >= n;

				same = ea == eb &&
				       (ea ||
					rank[a + width] == rank[b + width]);
			}
			fresh[b] = same ? classes - 1 : classes++;
		}
		memcpy(rank, fresh, n * sizeof(*rank));
		if (classes == n)
			break;
	}
}

/* Recomputes the ancestors of leaf k: the larger of the two children. */
static void tree_update(int32_t *t, u32 k)
{
	while (k >>= 1)
		t[k] = t[2 * k] > t[2 * k + 1] ? t[2 * k] : t[2 * k + 1];
}

/* All the positions present, or only those of the same parity as t. */
static void tree_fill(struct matcher *m, u32 t, int same_parity)
{
	int32_t *tree = m->near[t];

	for (u32 r = 0; r < m->leaves; r++) {
		int here = r < m->n && (!same_parity || (m->order[r] & 1) == t);

		tree[m->leaves + r] = here ? (int32_t)m->order[r] : -1;
	}
	for (u32 k = m->leaves; k-- > 1;)
		tree[k] = tree[2 * k] > tree[2 * k + 1] ? tree[2 * k] :
							  tree[2 * k + 1];
}

/*
 * Length common to two neighboring ranks, then to 2, 4, 8... consecutive ranks.
 */
static void common_lengths(struct sc_job *j, struct matcher *m, const u8 *s)
{
	u32 n = m->n, len = 0;

	m->levels = sc_log2(n) + 1;
	m->common = sc_alloc(j, (size_t)m->levels * n * sizeof(*m->common));
	for (u32 i = 0; i < n; i++) {
		if (m->rank[i] + 1 == n) {
			len = 0;
			continue;
		}
		u32 k = m->order[m->rank[i] + 1];

		while (i + len < n && k + len < n && s[i + len] == s[k + len])
			len++;
		m->common[m->rank[i]] = len;
		if (len)
			len--;
	}
	for (u32 k = 1; k < m->levels; k++) {
		const u32 *a = m->common + (size_t)(k - 1) * n;
		u32 *b = m->common + (size_t)k * n;

		for (u32 r = 0; r + (1u << k) < n; r++)
			b[r] = sc_min(a[r], a[r + (1u << (k - 1))]);
	}
}

static void matcher_init(struct sc_job *j, struct matcher *m, const u8 *s,
			 u32 n, int same_parity)
{
	m->n = n;
	m->rank = sc_alloc(j, n * sizeof(*m->rank));
	m->order = sc_alloc(j, n * sizeof(*m->order));
	sort_suffixes(j, m, s);
	common_lengths(j, m, s);

	for (m->leaves = 1; m->leaves < n; m->leaves *= 2)
		;
	/* one tree per parity, or the same for both */
	for (u32 t = 0; t < 2; t++) {
		if (t == 1 && !same_parity) {
			m->near[1] = m->near[0];
			break;
		}
		m->near[t] = sc_alloc(j, 2 * (size_t)m->leaves *
						 sizeof(*m->near[t]));
		tree_fill(m, t, same_parity);
	}
}

static u32 matcher_common(const struct matcher *m, u32 a, u32 b)
{
	u32 ra = m->rank[a], rb = m->rank[b], k;

	if (ra > rb) {
		u32 t = ra;

		ra = rb;
		rb = t;
	}
	if (ra == rb)
		return m->n - a;
	k = sc_log2(rb - ra);
	return sc_min(m->common[(size_t)k * m->n + ra],
		      m->common[(size_t)k * m->n + rb - (1u << k)]);
}

/*
 * Position i can no longer be used as an origin (the following ones have
 * already left).
 */
static void matcher_remove(struct matcher *m, u32 i)
{
	int32_t *t = m->near[i & 1];
	u32 k = m->leaves + m->rank[i];

	t[k] = -1;
	tree_update(t, k);
}

/*
 * First rank before or after r (after = 0 or 1) whose position is >= oldest.
 */
static u32 matcher_near(const struct matcher *m, const int32_t *t, u32 r,
			u32 after, int32_t oldest)
{
	u32 k = m->leaves + r;

	for (;;) {
		/* go up as long as there is nothing on this side */
		while (k > 1 && (k & 1) == after)
			k >>= 1;
		if (k <= 1)
			return SC_NIL;
		k ^= 1;
		if (t[k] >= oldest)
			break;
	}
	while (k < m->leaves) {
		k = 2 * k + !after;
		if (t[k] < oldest)
			k ^= 1;
	}
	return k - m->leaves;
}

static u32 matcher_find(const struct matcher *m, u32 i, u32 dist, u32 *src)
{
	const int32_t *t = m->near[i & 1];
	int32_t oldest = i > dist ? (int32_t)(i - dist) : 0;
	u32 best = 0;

	for (u32 after = 0; after < 2; after++) {
		u32 r = matcher_near(m, t, m->rank[i], after, oldest);

		if (r == SC_NIL)
			continue;
		u32 p = m->order[r], len = matcher_common(m, i, p);

		if (len > best || (len == best && len && p > *src)) {
			best = len;
			*src = p;
		}
	}
	return best;
}

/* Same search, on a string and with keys provided by the caller. */
struct sc_matcher {
	struct matcher m;
};

struct sc_matcher *sc_matcher_new(struct sc_job *j, const u8 *s, u32 n)
{
	struct sc_matcher *x = sc_alloc(j, sizeof(*x));

	matcher_init(j, &x->m, s, n, 0);
	return x;
}

void sc_matcher_key(struct sc_matcher *x, u32 pos, int32_t key)
{
	int32_t *t = x->m.near[0];
	u32 k = x->m.leaves + x->m.rank[pos];

	t[k] = key;
	tree_update(t, k);
}

u32 sc_matcher_find(const struct sc_matcher *x, u32 i, int32_t min_key,
		    u32 *src)
{
	const struct matcher *m = &x->m;
	u32 best = 0;

	if (min_key < 0)
		min_key = 0;
	for (u32 after = 0; after < 2; after++) {
		u32 r = matcher_near(m, m->near[0], m->rank[i], after, min_key);

		if (r == SC_NIL)
			continue;
		u32 q = m->order[r], len = matcher_common(m, i, q);

		if (len > best) {
			best = len;
			*src = q;
		}
	}
	return best;
}

/* ================================================================== */
/* Best length of an interval */
/* ================================================================== */

/*
 * Costs of a state, increased by `per` for each `step` bytes. Positions with
 * the same remainder modulo step are stored side by side.
 */
struct window {
	u32 state, per, step;
	u32 row, leaves, cap;
	uint64_t *tree; /* cost << 32 | position */
};

struct node {
	u32 cost, len, src;
	u8 tag, to;
};

struct command {
	struct sc_cmd c;
	u8 window;
	/* before: copy already covered by a cheaper distance */
	u8 query, before;
};

struct query {
	u32 dist;
	int apart;
	u32 len, src;
};

struct sc_plan_data {
	struct matcher m;
	int has_matcher;
	struct command cmd[CMD_MAX];
	u32 ncmd;
	struct window win[WINDOW_MAX];
	u32 nwin;
	struct query query[QUERY_MAX];
	u32 nquery;
	struct node *node; /* node[state * (n + 1) + i] */
	u32 node_cap;
	u32 at, state;
	u32 *previous; /* links the positions sharing 3 bytes */
	u32 *order;
};

static u32 window_index(const struct window *w, u32 i)
{
	return i % w->step * w->row + i / w->step;
}

static void window_set(struct window *w, u32 i, u32 cost)
{
	uint64_t v;
	u32 k = w->leaves + window_index(w, i);

	if (cost >= INFINITE)
		return;
	v = (uint64_t)(cost + w->per * (i / w->step)) << 32 | i;
	for (; k && w->tree[k] > v; k >>= 1)
		w->tree[k] = v;
}

static uint64_t window_best(const struct window *w, u32 first, u32 last)
{
	uint64_t best = UINT64_MAX;
	u32 a = w->leaves + window_index(w, first),
	    b = w->leaves + window_index(w, last) + 1;

	for (; a < b; a >>= 1, b >>= 1) {
		if (a & 1) {
			if (w->tree[a] < best)
				best = w->tree[a];
			a++;
		}
		if (b & 1) {
			b--;
			if (w->tree[b] < best)
				best = w->tree[b];
		}
	}
	return best;
}

static u32 window_for(struct sc_plan *p, u32 state, u32 per, u32 step)
{
	struct sc_plan_data *x = p->x;
	struct window *w;

	for (u32 k = 0; k < x->nwin; k++)
		if (x->win[k].state == state && x->win[k].per == per &&
		    x->win[k].step == step)
			return k;
	if (x->nwin == WINDOW_MAX)
		sc_fail(p->j);
	w = &x->win[x->nwin];
	w->state = state;
	w->per = per;
	w->step = step;
	w->row = p->n / step + 1;
	for (w->leaves = 1; w->leaves < w->row * step; w->leaves *= 2)
		;
	if (w->cap < w->leaves) { /* else, room from an earlier run */
		w->tree = sc_alloc(p->j,
				   2 * (size_t)w->leaves * sizeof(*w->tree));
		w->cap = w->leaves;
	}
	return x->nwin++;
}

/* ================================================================== */
/* Plan */
/* ================================================================== */

void sc_plan_init(struct sc_plan *p, struct sc_job *j, const u8 *src, u32 n,
		  u32 pad, u32 fill)
{
	u8 *s = sc_alloc(j, (size_t)n + pad + 1);

	memset(p, 0, sizeof(*p));
	memset(s, (int)fill, pad);
	memcpy(s + pad, src, n);
	p->j = j;
	p->s = s;
	p->start = pad;
	p->n = pad + n;
	p->states = 1;
	p->x = sc_alloc(j, sizeof(*p->x));
}

void sc_plan_clear(struct sc_plan *p)
{
	p->x->ncmd = 0;
	p->x->nquery = 0;
	p->x->nwin = 0;
}

static u32 query_for(struct sc_plan *p, u32 dist, int apart)
{
	struct sc_plan_data *x = p->x;

	for (u32 k = 0; k < x->nquery; k++)
		if (x->query[k].dist == dist && x->query[k].apart == apart)
			return k;
	if (x->nquery == QUERY_MAX)
		sc_fail(p->j);
	x->query[x->nquery].dist = dist;
	x->query[x->nquery].apart = apart;
	return x->nquery++;
}

static struct command *add_command(struct sc_plan *p, const struct sc_cmd *c)
{
	struct sc_plan_data *x = p->x;
	struct command *k;

	if (x->ncmd == CMD_MAX)
		sc_fail(p->j);
	k = &x->cmd[x->ncmd++];
	k->c = *c;
	if (k->c.step == 0)
		k->c.step = 1;
	k->query = NO_QUERY;
	k->before = NO_QUERY;
	if (c->src == SC_COPY || c->src == SC_COPY2)
		k->query = (u8)query_for(p, c->dist, c->src == SC_COPY2);
	return k;
}

void sc_plan_add(struct sc_plan *p, const struct sc_cmd *c, u32 n)
{
	for (u32 k = 0; k < n; k++)
		add_command(p, &c[k]);
}

void sc_plan_ranges(struct sc_plan *p, struct sc_cmd base,
		    const struct sc_range *dist, u32 ndist,
		    const struct sc_range *len, u32 nlen)
{
	u8 before = NO_QUERY;

	for (u32 a = 0; a < ndist; a++) {
		u8 query = NO_QUERY;

		for (u32 b = 0; b < nlen; b++) {
			struct sc_cmd c = base;

			c.dist = dist[a].max;
			c.min = len[b].min;
			c.max = len[b].max;
			c.cost += dist[a].bits + len[b].bits;
			struct command *k = add_command(p, &c);

			k->before = before;
			query = k->query;
		}
		/*
		 * The next distances are only useful for greater lengths,
		 * provided they are not cheaper.
		 */
		before = a + 1 < ndist && dist[a + 1].bits >= dist[a].bits ?
				 query :
				 (u8)NO_QUERY;
	}
}

void sc_plan_literals(struct sc_plan *p, u32 tag, u32 cost,
		      const struct sc_range *len, u32 n)
{
	for (u32 k = 0; k < n; k++) {
		struct sc_cmd c = { .src = SC_LITERAL, .per = 8 };

		c.tag = (u8)tag;
		c.min = len[k].min;
		c.max = len[k].max;
		c.cost = cost + len[k].bits;
		add_command(p, &c);
	}
}

u32 sc_plan_common(const struct sc_plan *p, u32 a, u32 b)
{
	return matcher_common(&p->x->m, a, b);
}

u32 sc_plan_longest(struct sc_plan *p, u32 i, u32 dist, u32 *src)
{
	return matcher_find(&p->x->m, i, dist, src);
}

u32 sc_plan_previous(struct sc_plan *p, u32 i)
{
	struct sc_plan_data *x = p->x;

	if (!x->previous) {
		u32 *last = sc_alloc(p->j, 0x10000 * sizeof(*last));

		memset(last, 0xff, 0x10000 * sizeof(*last));
		x->previous = sc_alloc(p->j, p->n * sizeof(*x->previous));
		for (u32 k = 0; k < p->n; k++) {
			u32 h;

			if (k + 3 > p->n) {
				x->previous[k] = SC_NIL;
				continue;
			}
			h = (p->s[k] | (u32)p->s[k + 1] << 8 |
			     (u32)p->s[k + 2] << 16) *
				    0x9e3779b1u >>
			    16;
			x->previous[k] = last[h];
			last[h] = k;
		}
	}
	return x->previous[i];
}

u32 *sc_plan_pairs(const struct sc_plan *p)
{
	u32 *seen = sc_alloc(p->j, 0x10000 * sizeof(*seen));
	u32 *last = sc_alloc(p->j, p->n * sizeof(*last));

	memset(seen, 0xff, 0x10000 * sizeof(*seen));
	for (u32 i = 0; i < p->n; i++) {
		last[i] = SC_NIL;
		if (i + 1 < p->n) {
			last[i] = seen[sc_pair(p->s + i)];
			seen[sc_pair(p->s + i)] = i;
		}
	}
	return last;
}

/* `more`: cost specific to the position, on top of that of the command. */
static void consider(struct sc_plan *p, u32 i, const struct sc_cmd *c, u32 lo,
		     u32 hi, u32 src, u32 window, u32 more)
{
	struct sc_plan_data *x = p->x;
	const struct window *w = &x->win[window];
	struct node *node = &x->node[c->from * (p->n + 1) + i];
	u32 step = w->step, cost, last;
	uint64_t best;

	if (hi < lo || i + lo > p->n)
		return;
	last = lo + (sc_min(hi, p->n - i) - lo) / step * step;
	best = window_best(w, i + lo, i + last);
	if (best == UINT64_MAX)
		return;
	cost = (u32)(best >> 32) - w->per * ((i + lo) / step) + c->cost +
	       w->per * (lo / step) + more;
	if (cost < node->cost)
		*node = (struct node){ cost, (u32)best - i, src, c->tag,
				       c->to };
}

void sc_plan_relax(struct sc_plan *p, u32 i, const struct sc_cmd *c, u32 len,
		   u32 cost, u32 src)
{
	struct node *node = &p->x->node[c->from * (p->n + 1) + i];

	if (i + len > p->n)
		return;
	cost += p->x->node[c->to * (p->n + 1) + i + len].cost;
	if (cost < node->cost)
		*node = (struct node){ cost, len, src, c->tag, c->to };
}

u32 sc_plan_cost_at(const struct sc_plan *p, u32 state, u32 i, u32 *len)
{
	const struct node *node = &p->x->node[state * (p->n + 1) + i];

	if (len)
		*len = node->len;
	return node->cost;
}

void sc_plan_try(struct sc_plan *p, u32 i, const struct sc_cmd *c, u32 lo,
		 u32 hi, u32 src)
{
	consider(p, i, c, lo, hi, src,
		 window_for(p, c->to, c->per, c->step ? c->step : 1), 0);
}

/* Lengths available at the current position, kept up to date going down. */
struct lengths {
	u32 run, inc, dec, low, high;
	u32 even[2], odd[2], pairs[2];
};

static void update_lengths(struct lengths *l, const u8 *s, u32 i, u32 n)
{
	u32 k = i & 1;

	if (i + 1 >= n) {
		l->run = 1;
		l->inc = 1;
		l->dec = 1;
		l->low = 1;
		l->high = 1;
		l->even[k] = 0;
		l->odd[k] = 0;
		l->pairs[k] = 0;
		return;
	}
	l->run = s[i] == s[i + 1] ? l->run + 1 : 1;
	l->inc = (u8)(s[i] + 1) == s[i + 1] ? l->inc + 1 : 1;
	l->dec = (u8)(s[i] - 1) == s[i + 1] ? l->dec + 1 : 1;
	l->low = ((s[i] ^ s[i + 1]) & 0x0f) == 0 ? l->low + 1 : 1;
	l->high = ((s[i] ^ s[i + 1]) & 0xf0) == 0 ? l->high + 1 : 1;
	l->pairs[k] = s[i] == s[i + 1] ? l->pairs[k] + 2 : 0;
	l->even[k] = i + 3 < n && s[i] == s[i + 2] ? l->even[k] + 2 : 2;
	l->odd[k] = i + 3 < n && s[i + 1] == s[i + 3] ? l->odd[k] + 2 : 2;
}

static int condition(u32 when, u32 b, u32 mask)
{
	b &= mask;
	switch (when) {
	case SC_ZERO:
		return b == 0;
	case SC_NOT_ZERO:
		return b != 0;
	case SC_FF:
		return b == mask;
	case SC_NOT_ZERO_FF:
		return b != 0 && b != mask;
	default:
		return 1;
	}
}

static u32 available(const struct sc_cmd *c, const struct lengths *l,
		     const u8 *s, u32 i, u32 n)
{
	u32 len, mask = 0xff;

	switch (c->src) {
	case SC_LITERAL:
		len = n - i;
		break;
	case SC_RUN:
		len = l->run;
		break;
	case SC_INC:
		len = l->inc;
		break;
	case SC_DEC:
		len = l->dec;
		break;
	case SC_EVEN:
		len = l->even[i & 1];
		break;
	case SC_ODD:
		len = l->odd[i & 1];
		break;
	case SC_PAIRS:
		len = l->pairs[i & 1];
		break;
	case SC_LOW:
		len = l->low;
		mask = 0x0f;
		break;
	case SC_HIGH:
		len = l->high;
		mask = 0xf0;
		break;
	default:
		return 0;
	}
	return condition(c->when, s[i], mask) ? len : 0;
}

/*
 * A copy found for a large distance is also valid for the small ones if it
 * fits.
 */
static void run_queries(struct sc_plan *p, u32 i, int apart)
{
	struct sc_plan_data *x = p->x;
	u32 len = 0, src = 0, known = 0;

	for (u32 k = x->nquery; k-- > 0;) {
		u32 q = x->order[k];

		if (x->query[q].apart != apart)
			continue;
		if (!known || (len && i - src > x->query[q].dist))
			len = matcher_find(&x->m, i, x->query[q].dist, &src);
		known = 1;
		x->query[q].len = len;
		x->query[q].src = src;
	}
}

static void sort_queries(struct sc_plan *p)
{
	struct sc_plan_data *x = p->x;

	x->order = sc_alloc(p->j, (x->nquery + 1) * sizeof(*x->order));
	for (u32 k = 0; k < x->nquery; k++) {
		u32 a = k;

		for (;
		     a > 0 && x->query[x->order[a - 1]].dist > x->query[k].dist;
		     a--)
			x->order[a] = x->order[a - 1];
		x->order[a] = k;
	}
}

/*
 * Changes of state that produce no byte: repeated, since they can follow one
 * another.
 */
static void relax_states(struct sc_plan *p, u32 i)
{
	struct sc_plan_data *x = p->x;

	for (u32 pass = 0; pass + 1 < p->states; pass++)
		for (u32 k = 0; k < x->ncmd; k++) {
			const struct sc_cmd *c = &x->cmd[k].c;

			if (c->src == SC_NOTHING)
				sc_plan_relax(p, i, c, 0, c->cost, 0);
		}
}

/* Prepares searches, nodes and windows before going through the positions. */
static void prepare(struct sc_plan *p)
{
	struct sc_plan_data *x = p->x;
	u32 nodes = p->states * (p->n + 1);

	if (!x->has_matcher) {
		matcher_init(p->j, &x->m, p->s, p->n, p->same_parity);
		x->has_matcher = 1;
	} else { /* the removed positions come back */
		tree_fill(&x->m, 0, p->same_parity);
		if (p->same_parity)
			tree_fill(&x->m, 1, 1);
	}
	sort_queries(p);
	if (x->node_cap < nodes) {
		x->node_cap = nodes;
		x->node = sc_alloc(p->j, nodes * sizeof(*x->node));
	}
	for (u32 k = 0; k < x->ncmd; k++) {
		const struct sc_cmd *c = &x->cmd[k].c;

		if (c->src != SC_NOTHING)
			x->cmd[k].window =
				(u8)window_for(p, c->to, c->per, c->step);
	}
	for (u32 k = 0; k < x->nwin; k++)
		memset(x->win[k].tree, 0xff,
		       2 * (size_t)x->win[k].leaves * sizeof(*x->win[k].tree));
}

/* Starting costs at i: only the end of the block is already reached. */
static void reset_nodes(struct sc_plan *p, u32 i)
{
	for (u32 st = 0; st < p->states; st++) {
		struct node *node = &p->x->node[st * (p->n + 1) + i];

		memset(node, 0, sizeof(*node));
		if (i < p->n || (p->ends && st >= p->ends))
			node->cost = INFINITE;
	}
}

static void try_command(struct sc_plan *p, u32 i, const struct command *cmd,
			const struct lengths *l)
{
	const struct query *query = p->x->query;
	u32 lo = cmd->c.min, len, src = 0, more = 0;

	if (cmd->c.src == SC_NOTHING)
		return;
	if (cmd->query == NO_QUERY) {
		len = available(&cmd->c, l, p->s, i, p->n);
	} else {
		len = query[cmd->query].len;
		src = query[cmd->query].src;
		if (p->copy_cost)
			more = p->copy_cost(i);
		if (cmd->before != NO_QUERY && query[cmd->before].len >= lo)
			lo = query[cmd->before].len + 1;
	}
	consider(p, i, &cmd->c, lo, sc_min(cmd->c.max, len), src, cmd->window,
		 more);
}

/* All the commands possible at i; apart: the plan contains SC_COPY2. */
static void try_position(struct sc_plan *p, u32 i, struct lengths *l, int apart)
{
	struct sc_plan_data *x = p->x;

	matcher_remove(&x->m, i);
	run_queries(p, i, 0);
	if (p->hook && !p->hook_last)
		p->hook(p, i, p->user);
	if (apart && i > 0) /* no copy from one byte back */
		matcher_remove(&x->m, i - 1);
	run_queries(p, i, 1);
	update_lengths(l, p->s, i, p->n);
	for (u32 k = 0; k < x->ncmd; k++)
		try_command(p, i, &x->cmd[k], l);
	if (p->hook && p->hook_last)
		p->hook(p, i, p->user);
}

void sc_plan_solve(struct sc_plan *p)
{
	struct sc_plan_data *x = p->x;
	struct lengths l;
	int apart = 0;

	if (p->n == 0) /* nothing to split: sc_plan_next stops at once */
		return;
	memset(&l, 0, sizeof(l));
	for (u32 k = 0; k < x->nquery; k++)
		apart |= x->query[k].apart;
	prepare(p);
	for (u32 i = p->n;; i--) {
		reset_nodes(p, i);
		if (i < p->n)
			try_position(p, i, &l, apart);
		relax_states(p, i);
		if (p->settle)
			p->settle(p, i, p->user);
		for (u32 k = 0; k < x->nwin; k++) {
			u32 state = x->win[k].state;

			window_set(&x->win[k], i,
				   x->node[state * (p->n + 1) + i].cost);
		}
		if (i == p->start)
			break;
	}
	if (x->node[p->first * (p->n + 1) + p->start].cost >= INFINITE)
		sc_fail(p->j);
	sc_plan_rewind(p);
}

u32 sc_plan_cost(const struct sc_plan *p)
{
	return p->x->node[p->first * (p->n + 1) + p->start].cost;
}

void sc_plan_rewind(struct sc_plan *p)
{
	p->x->at = p->start;
	p->x->state = p->first;
}

int sc_plan_next(struct sc_plan *p, struct sc_step *s)
{
	struct sc_plan_data *x = p->x;
	const struct node *node;

	if (x->at >= p->n)
		return 0;
	node = &x->node[x->state * (p->n + 1) + x->at];
	s->tag = node->tag;
	s->from = (u8)x->state;
	s->to = node->to;
	s->at = x->at;
	s->len = node->len;
	s->src = node->src;
	s->dist = x->at - node->src;
	x->at += node->len;
	x->state = node->to;
	return 1;
}

void sc_plan_simple(struct sc_plan *p, struct sc_job *j, u32 pad,
		    const struct sc_cmd *cmds, u32 n)
{
	sc_plan_init(p, j, j->src, j->n, pad, 0);
	sc_plan_add(p, cmds, n);
	sc_plan_solve(p);
}

void sc_plan_write(struct sc_plan *p, struct sc_out *o, sc_write_fn *write)
{
	struct sc_step c;

	while (sc_plan_next(p, &c))
		write(o, p, &c);
}
