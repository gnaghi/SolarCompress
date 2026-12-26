/*
 * redraw.c - see redraw.h.
 *
 * For each cell whose picture has changed:
 *  1. a block, or a tile, that already looks like that is used, if any;
 *  2. otherwise a new one is written over one that is not needed: either all
 *     the cells that showed it were redrawn, or the game file says that nothing
 *     uses it.
 * In the end, all the maps that use a modified item are drawn again, to be sure
 * that they show what is expected.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "maps.h"
#include "redraw.h"

/* What can be done with a tile or a block. */
enum state { UNLISTED, SPARE, RELEASED, USED };

/* The new picture of a map; both arrays are NULL if it was not modified. */
struct edit {
	const struct map *map;
	u32 *picture;
	u8 *changed; /* for each cell of the plane: see map_index */
};

struct job {
	struct game *g;
	struct edit *edits; /* one per map */
	u8 **states; /* for each item, that of its tiles or blocks */
	struct view *view; /* of the map being changed */
};

static u8 *states_of(const struct job *j, const struct item *i)
{
	return j->states[i - j->g->items];
}

/* Tiles on the side of a cell. */
static u32 cell_side(const struct map *m)
{
	return m->blocks ? 2 : 1;
}

/* Pixels of the tile (x, y) of a picture. */
static void get_target(const struct edit *e, u32 x, u32 y, u32 out[TILE_PIXELS])
{
	size_t width = (size_t)map_columns(e->map) * 8;
	const u32 *p = e->picture + y * width * 8 + x * 8;

	for (u32 i = 0; i < 8; i++)
		memcpy(out + 8 * i, p + i * width, 8 * sizeof(*out));
}

/* ------------------------------- pictures ----------------------------- */

static u32 *load_picture(const struct map *m, const char *name)
{
	u32 width = 0, height = 0;
	u32 *picture = SolarLoadPNG24(name, &width, &height);

	if (!picture)
		fail("%s is not a PNG picture that can be read", name);
	if (width != 8 * map_columns(m) || height != 8 * map_rows(m))
		fail("%s does not have its original size any more: %u x %u",
		     name, 8 * map_columns(m), 8 * map_rows(m));
	return picture;
}

static u32 find_changes(struct edit *e, const struct view *v)
{
	const struct map *m = e->map;
	u32 side = cell_side(m), count = 0, old[TILE_PIXELS], new[TILE_PIXELS];

	for (u32 y = 0; y < map_rows(m); y++)
		for (u32 x = 0; x < map_columns(m); x++) {
			view_draw(v, map_cell(v, x, y), old);
			get_target(e, x, y, new);
			if (memcmp(old, new, sizeof(old)) != 0) {
				e->changed[map_index(m, x / side, y / side)] =
					1;
				count++;
			}
		}
	return count;
}

static void read_edit(struct job *j, struct edit *e, const char *name)
{
	e->picture = load_picture(e->map, name);
	e->changed = get_memory(map_plane(e->map));
	view_make(j->g, e->map, ORIGINAL, j->view);
	if (find_changes(e, j->view) == 0) {
		SolarFreeImage(e->picture);
		free(e->changed);
		e->picture = NULL;
		e->changed = NULL;
	}
}

static u32 read_edits(struct job *j, const char *folder)
{
	u32 found = 0;

	for (u32 n = 0; n < j->g->num_maps; n++) {
		struct edit *e = &j->edits[n];
		char *name;

		e->map = &j->g->maps[n];
		name = map_file_name(e->map, folder);
		if (file_exists(name)) {
			read_edit(j, e, name);
			found++;
		}
		free(name);
	}
	return found;
}

/* -------------------------------- states ------------------------------ */

static void add_states(struct job *j, const struct item *i, u32 count)
{
	const struct toml_value *spare = i->look.spare;
	u8 **s = &j->states[i - j->g->items];

	if (*s)
		return;
	*s = get_memory(count);
	for (u32 n = 0; spare && n < spare->count; n++)
		(*s)[spare->items[n].number] = SPARE;
	if (i->look.fixed)
		memset(*s, USED, count);
}

static void add_all_states(struct job *j)
{
	for (u32 n = 0; n < j->g->num_maps; n++) {
		const struct map *m = &j->g->maps[n];

		for (u32 k = 0; k < m->set->num_parts; k++) {
			const struct item *i = m->set->parts[k].item;

			add_states(j, i, i->size / data_tile_size(i));
		}
		if (m->blocks)
			add_states(j, m->blocks, BLOCKS);
		if (m->attributes)
			add_states(j, m->attributes, BLOCKS);
	}
}

/* Notes a use: `kept` if it is still there after the modifications. */
static void note_use(const struct job *j, u8 *state, int kept)
{
	if (kept)
		*state = USED;
	else if (*state != USED && j->g->all_maps)
		*state = RELEASED;
}

static void note_tile(const struct job *j, const struct map *m, u32 cell,
		      int kept)
{
	struct item *i;
	u32 index;

	if (find_tile(m, cell & CELL_TILE, &i, &index))
		note_use(j, &states_of(j, i)[index], kept);
}

static void note_blocks(const struct job *j, const struct edit *e)
{
	const struct map *m = e->map;

	for (u32 n = 0; n < m->width * m->height; n++) {
		u32 at = map_index(m, n % m->width, n / m->width),
		    block = cell_get(m, BASE, at);
		int kept = !e->changed || !e->changed[at];

		note_use(j, &states_of(j, m->blocks)[block], kept);
		if (m->attributes)
			note_use(j, &states_of(j, m->attributes)[block], kept);
	}
}

/* A block that no map shows may still be used: its tiles are kept. */
static void note_tiles(const struct job *j, const struct edit *e)
{
	const struct map *m = e->map;

	if (!m->blocks) {
		for (u32 n = 0; n < m->width * m->height; n++) {
			u32 at = map_index(m, n % m->width, n / m->width);

			note_tile(j, m, cell_get(m, BASE, at),
				  !e->changed || !e->changed[at]);
		}
		return;
	}
	for (u32 n = 0; n < 4 * BLOCKS; n++)
		note_tile(j, m, block_get(m, m->blocks->base, n / 4, n % 4),
			  states_of(j, m->blocks)[n / 4] != RELEASED);
}

static void find_states(struct job *j)
{
	add_all_states(j);
	for (u32 n = 0; n < j->g->num_maps; n++)
		if (j->g->maps[n].blocks)
			note_blocks(j, &j->edits[n]);
	for (u32 n = 0; n < j->g->num_maps; n++)
		note_tiles(j, &j->edits[n]);
}

/* --------------------------------- tiles ------------------------------ */

/* Does the cell look like that? Only if its tile and its row are known. */
static int looks_like(const struct view *v, u32 cell,
		      const u32 target[TILE_PIXELS])
{
	u32 pixels[TILE_PIXELS];

	if (!view_knows(v, cell) || view_pixel(v, cell, 0) != target[0])
		return 0;
	view_draw(v, cell, pixels);
	return memcmp(pixels, target, sizeof(pixels)) == 0;
}

static u32 count_rows(const struct view *v)
{
	return v->num_colors >> v->row_bits;
}

/* Rows in the order to try them: that of the old cell comes first. */
static u32 nth_row(const struct view *v, u32 old, u32 n)
{
	u32 rows = count_rows(v), first = old >> CELL_ROW & 7;

	first = first < v->map->first_row ? 0 : first - v->map->first_row;
	return ((first + n) % rows + v->map->first_row) << CELL_ROW;
}

/* A cell with an existing tile, or NONE. */
static u32 find_cell(const struct view *v, u32 old,
		     const u32 target[TILE_PIXELS])
{
	if (looks_like(v, old, target))
		return old;
	for (u32 n = 0; n < count_rows(v); n++) {
		u32 row = nth_row(v, old, n);

		for (u32 k = 0; k < 4 * TILES; k++) {
			u32 cell = k / 4 | (k & 1 ? CELL_FLIP_X : 0) |
				   (k & 2 ? CELL_FLIP_Y : 0) | row;

			if (looks_like(v, cell, target))
				return cell | (old & CELL_PRIORITY);
		}
	}
	return NONE;
}

/* Number of the color in the row, 0 for the key, or NONE. */
static u32 find_color(const struct view *v, u32 row, u32 color)
{
	const u32 *colors = v->colors + (((row >> CELL_ROW) - v->map->first_row)
					 << v->row_bits);

	for (u32 i = 0; i < v->tile_colors; i++)
		if (colors[i] == color)
			return i;
	return NONE;
}

/* The numbers of the pixels, if a single row has all their colors. */
static int find_numbers(const struct view *v, u32 row,
			const u32 target[TILE_PIXELS], u8 out[TILE_PIXELS])
{
	for (u32 i = 0; i < TILE_PIXELS; i++) {
		u32 n = i && target[i] == target[i - 1] ?
				out[i - 1] :
				find_color(v, row, target[i]);

		if (n == NONE)
			return 0;
		out[i] = (u8)n;
	}
	return 1;
}

/*
 * Number, for the map, of a tile that can be replaced and have these pixels, or
 * NONE.
 */
static u32 find_free_tile(const struct job *j, const struct map *m,
			  const u8 pixels[TILE_PIXELS])
{
	u32 last = 0;

	for (u32 i = 0; i < TILE_PIXELS; i++)
		if (pixels[i] > last)
			last = pixels[i];
	for (u8 wanted = RELEASED; wanted >= SPARE; wanted--)
		for (u32 tile = 0; tile < TILES; tile++) {
			struct item *i;
			u32 index;

			if (find_tile(m, tile, &i, &index) &&
			    states_of(j, i)[index] == wanted &&
			    last < 1u << i->look.bpp)
				return tile;
		}
	return NONE;
}

static void fail_at(const struct map *m, u32 x, u32 y, const char *problem)
{
	fail("%s, tile at pixel (%u, %u): %s; nothing was written", m->name,
	     8 * x, 8 * y, problem);
}

static u32 make_cell(struct job *j, const struct edit *e, u32 x, u32 y, u32 old,
		     const u32 target[TILE_PIXELS])
{
	const struct map *m = e->map;
	struct view *v = j->view;
	u32 row = 0, n = 0, tile, index = 0;
	u8 numbers[TILE_PIXELS];
	struct item *i = NULL;

	for (; n < count_rows(v); n++) {
		row = nth_row(v, old, n);
		if (find_numbers(v, row, target, numbers))
			break;
	}
	if (n == count_rows(v))
		fail_at(m, x, y,
			"no row of the palette has all the colors of these 8 x 8 pixels");
	tile = find_free_tile(j, m, numbers);
	if (tile == NONE || !find_tile(m, tile, &i, &index))
		fail_at(m, x, y,
			"a new tile is needed, and no tile of this tileset can be replaced");
	SolarCreateBppMap(numbers, i->data + index * data_tile_size(i), 1,
			  i->look.bpp);
	view_make(j->g, m, MODIFIED, v);
	return tile | row | (old & CELL_PRIORITY);
}

/* Cell that shows the tile (x, y) of the picture. */
static u32 get_cell(struct job *j, const struct edit *e, u32 x, u32 y, u32 old)
{
	u32 target[TILE_PIXELS], cell;

	get_target(e, x, y, target);
	cell = find_cell(j->view, old, target);
	if (cell == NONE)
		cell = make_cell(j, e, x, y, old, target);
	note_tile(j, e->map, cell, 1);
	return cell;
}

/* -------------------------------- blocks ------------------------------ */

static int same_attributes(const struct map *m, u32 a, u32 b)
{
	const u8 *now, *old;

	if (!m->attributes)
		return 1;
	now = m->attributes->data;
	old = m->attributes->base;
	return now[a] == old[b] && now[BLOCKS + a] == old[BLOCKS + b];
}

static int block_looks_like(const struct view *v, u32 block,
			    const u32 target[4][TILE_PIXELS])
{
	for (u32 i = 0; i < 4; i++)
		if (!looks_like(v,
				block_get(v->map, v->map->blocks->data, block,
					  i),
				target[i]))
			return 0;
	return 1;
}

/*
 * A block that already looks right: the one that is there now, since a map that
 * shares the cells may have put it, one with the same attributes, or another.
 */
static u32 find_block(const struct view *v, u32 now, u32 old,
		      const u32 target[4][TILE_PIXELS])
{
	u32 other = NONE;

	if (block_looks_like(v, now, target))
		return now;

	for (u32 b = 0; b < BLOCKS; b++) {
		if (!block_looks_like(v, b, target))
			continue;
		if (same_attributes(v->map, b, old))
			return b;
		if (other == NONE)
			other = b;
	}
	return other;
}

/* Preferably one whose attributes do not have to change. */
static u32 find_free_block(const struct job *j, const struct map *m, u32 old)
{
	const u8 *states = states_of(j, m->blocks);

	for (u8 wanted = RELEASED; wanted >= SPARE; wanted--) {
		u32 other = NONE;

		for (u32 b = 0; b < BLOCKS; b++) {
			if (states[b] != wanted)
				continue;
			if (same_attributes(m, b, old))
				return b;
			if (other == NONE &&
			    states_of(j, m->attributes)[b] != USED)
				other = b;
		}
		if (other != NONE)
			return other;
	}
	return NONE;
}

static void keep_block(const struct job *j, const struct map *m, u32 block)
{
	states_of(j, m->blocks)[block] = USED;
	if (m->attributes)
		states_of(j, m->attributes)[block] = USED;
	for (u32 i = 0; i < 4; i++)
		note_tile(j, m, block_get(m, m->blocks->data, block, i), 1);
}

/* (x, y): in blocks. */
static u32 make_block(struct job *j, const struct edit *e, u32 x, u32 y,
		      u32 old)
{
	const struct map *m = e->map;
	u32 block = find_free_block(j, m, old);

	if (block == NONE)
		fail_at(m, 2 * x, 2 * y,
			"a new block of 16 x 16 pixels is needed, and none can be replaced");
	for (u32 i = 0; i < 4; i++)
		block_set(m, m->blocks->data, block, i,
			  get_cell(j, e, 2 * x + i % 2, 2 * y + i / 2,
				   block_get(m, m->blocks->base, old, i)));
	if (m->attributes) {
		u8 *to = m->attributes->data + block;
		const u8 *from = m->attributes->base + old;

		to[0] = from[0];
		to[BLOCKS] = from[BLOCKS];
	}
	return block;
}

static void change_block(struct job *j, const struct edit *e, u32 x, u32 y)
{
	const struct map *m = e->map;
	u32 at = map_index(m, x, y), old = cell_get(m, BASE, at), block,
	    target[4][TILE_PIXELS];

	for (u32 i = 0; i < 4; i++)
		get_target(e, 2 * x + i % 2, 2 * y + i / 2, target[i]);
	block = find_block(j->view, cell_get(m, MODIFIED, at), old,
			   (const u32(*)[TILE_PIXELS])target);
	if (block == NONE)
		block = make_block(j, e, x, y, old);
	keep_block(j, m, block);
	cell_set(m, at, block);
}

static void change_word(struct job *j, const struct edit *e, u32 x, u32 y)
{
	/* perhaps already changed by another map that shares it */
	u32 at = map_index(e->map, x, y);

	cell_set(e->map, at,
		 get_cell(j, e, x, y, cell_get(e->map, MODIFIED, at)));
}

static void apply(struct job *j, const struct edit *e)
{
	const struct map *m = e->map;
	u32 count = 0;

	view_make(j->g, m, MODIFIED, j->view);
	for (u32 y = 0; y < m->height; y++)
		for (u32 x = 0; x < m->width; x++) {
			if (!e->changed[map_index(m, x, y)])
				continue;
			if (m->blocks)
				change_block(j, e, x, y);
			else
				change_word(j, e, x, y);
			count++;
		}
	printf("%-32s %6u cells redrawn\n", m->name, count);
}

/* --------------------------------- check ------------------------------ */

static int was_redrawn(const struct item *i)
{
	return i && memcmp(i->data, i->base, i->size) != 0;
}

static int needs_check(const struct map *m)
{
	for (u32 n = 0; n < m->set->num_parts; n++)
		if (was_redrawn(m->set->parts[n].item))
			return 1;
	return was_redrawn(m->cells) || was_redrawn(m->high) ||
	       was_redrawn(m->blocks);
}

/* Was this cell redrawn on another map that has the same cells? */
static int redrawn_elsewhere(const struct job *j, const struct map *m, u32 cell)
{
	for (u32 n = 0; n < j->g->num_maps; n++) {
		const struct edit *e = &j->edits[n];

		if (e->changed && e->map->cells == m->cells &&
		    cell < map_plane(e->map) && e->changed[cell])
			return 1;
	}
	return 0;
}

/* Tiles that change without having been redrawn on this map. */
static u32 check_map(const struct job *j, const struct edit *e,
		     const struct view *before)
{
	const struct map *m = e->map;
	u32 side = cell_side(m), pixels[TILE_PIXELS], expected[TILE_PIXELS],
	    count = 0;

	for (u32 y = 0; y < map_rows(m); y++)
		for (u32 x = 0; x < map_columns(m); x++) {
			u32 cell = map_index(m, x / side, y / side);
			int redrawn = e->changed && e->changed[cell];

			view_draw(j->view, map_cell(j->view, x, y), pixels);
			if (redrawn)
				get_target(e, x, y, expected);
			else
				view_draw(before, map_cell(before, x, y),
					  expected);
			if (memcmp(pixels, expected, sizeof(pixels)) == 0)
				continue;
			if (redrawn || !redrawn_elsewhere(j, m, cell))
				fail_at(m, x, y,
					"other maps that share its data were redrawn in a way that does not suit this one");
			count++;
		}
	return count;
}

static void check_maps(struct job *j, int shared)
{
	struct view *before = get_memory(sizeof(*before));
	u32 others = 0;

	for (u32 n = 0; n < j->g->num_maps; n++) {
		const struct map *m = &j->g->maps[n];
		u32 count;

		if (!needs_check(m))
			continue;
		view_make(j->g, m, BASE, before);
		view_make(j->g, m, MODIFIED, j->view);
		count = check_map(j, &j->edits[n], before);
		if (count)
			printf("%-32s %6u tiles change too: same cells as a redrawn map\n",
			       m->name, count);
		others += count != 0;
	}
	free(before);
	if (others && !shared)
		fail("%u other map(s) would change: redraw them too, or accept it with -s; nothing was written",
		     others);
}

/* --------------------------------- all -------------------------------- */

/* The items as they are before the maps change them. */
static void keep_base(struct game *g)
{
	for (u32 n = 0; n < g->num_items; n++) {
		struct item *i = &g->items[n];

		i->base = get_memory(i->size);
		memcpy(i->base, i->data, i->size);
	}
}

static void free_job(struct job *j)
{
	for (u32 n = 0; n < j->g->num_maps; n++) {
		SolarFreeImage(j->edits[n].picture);
		free(j->edits[n].changed);
	}
	for (u32 n = 0; n < j->g->num_items; n++)
		free(j->states[n]);
	free(j->states);
	free(j->edits);
	free(j->view);
}

u32 redraw_maps(struct game *g, const char *folder, int shared)
{
	struct job j = { g, NULL, NULL, NULL };
	u32 found, edited = 0;

	j.edits = get_memory(g->num_maps * sizeof(*j.edits));
	j.states = get_memory(g->num_items * sizeof(*j.states));
	j.view = get_memory(sizeof(*j.view));
	found = read_edits(&j, folder);
	for (u32 n = 0; n < g->num_maps; n++)
		edited += j.edits[n].picture != NULL;
	if (edited) {
		keep_base(g);
		find_states(&j);
		for (u32 n = 0; n < g->num_maps; n++)
			if (j.edits[n].picture)
				apply(&j, &j.edits[n]);
		check_maps(&j, shared);
	}
	free_job(&j);
	return found;
}
