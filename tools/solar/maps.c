/*
 * maps.c - see maps.h.
 */
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "maps.h"

#define SIDE_MAX 256u /* in cells */
#define ROWS 8u /* palettes of a layer */

/* ------------------------------- reading ------------------------------ */

static struct item *find_named(struct game *g, const char *name, size_t size,
			       u32 line)
{
	for (u32 i = 0; i < g->num_items; i++)
		if (strlen(g->items[i].name) == size &&
		    memcmp(g->items[i].name, name, size) == 0)
			return &g->items[i];
	toml_fail(&g->toml, line, "no data has the name \"%.*s\"", (int)size,
		  name);
	return NULL;
}

/* "128:table/012+64": from tile 64 of table/012 on, seen as 128, 129... */
static struct tile_part read_part(struct game *g, const struct toml_value *v,
				  u32 line)
{
	struct tile_part p = { NULL, 0, 0, 0 };
	const char *text = v->kind == TOML_STRING ? v->text : "", *plus;
	char *name;

	p.at = (u32)strtoul(text, &name, 10);
	if (*text < '0' || *text > '9' || *name != ':' || p.at >= TILES)
		toml_fail(
			&g->toml, line,
			"a part of a tileset is like \"128:table/012\", from 0 to %u",
			TILES - 1);
	name++;
	plus = strchr(name, '+');
	if (plus) {
		char *end;

		p.first = (u32)strtoul(plus + 1, &end, 10);
		if (plus[1] < '0' || plus[1] > '9' || *end != '\0')
			toml_fail(&g->toml, line,
				  "a number of tiles is expected after +");
	}
	p.item = find_named(g, name,
			    plus ? (size_t)(plus - name) : strlen(name), line);
	if (p.item->look.kind != KIND_TILES)
		toml_fail(&g->toml, line, "\"%s\" does not hold tiles",
			  p.item->name);
	return p;
}

/* Tiles of 3bpp are shown as 4bpp ones: there is no such mode. */
static u32 row_bits(const struct item *i)
{
	return i->look.bpp == 3 ? 4 : i->look.bpp;
}

static void read_tileset(struct game *g, struct toml_section *s)
{
	const struct toml_key *k = toml_find(s, "tiles");
	struct tileset set = { toml_string(&g->toml, s, "name", NULL), NULL, 0,
			       s->line };

	if (!set.name || !k || k->value.kind != TOML_ARRAY ||
	    k->value.count == 0)
		toml_fail(
			&g->toml, s->line,
			"[[tileset]] needs a \"name\", and \"tiles\", an [array]");
	for (u32 i = 0; i < g->num_tilesets; i++)
		if (strcmp(g->tilesets[i].name, set.name) == 0)
			toml_fail(&g->toml, s->line,
				  "two tilesets have the name \"%s\"",
				  set.name);
	for (u32 i = 0; i < k->value.count; i++) {
		struct tile_part p = read_part(g, &k->value.items[i], k->line);

		if (i && p.at <= set.parts[i - 1].at)
			toml_fail(&g->toml, k->line,
				  "the parts must be in increasing order");
		if (i && row_bits(p.item) != row_bits(set.parts[0].item))
			toml_fail(
				&g->toml, k->line,
				"all the parts must have the same \"bpp\"; only 3 and 4 go together");
		set.parts =
			add_item(set.parts, &set.num_parts, sizeof(*set.parts));
		set.parts[i] = p;
	}
	g->tilesets =
		add_item(g->tilesets, &g->num_tilesets, sizeof(*g->tilesets));
	g->tilesets[g->num_tilesets - 1] = set;
}

/* Letters, digits, _ and -, with at most one folder. */
static void check_map_name(struct game *g, const struct map *m)
{
	const char *slash = m->name ? strchr(m->name, '/') : NULL;
	static const char allowed[] = "abcdefghijklmnopqrstuvwxyz"
				      "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-/";

	if (!m->name || *m->name == '\0' || *m->name == '/' ||
	    strlen(m->name) > 128 || m->name[strspn(m->name, allowed)] ||
	    (slash && (slash[1] == '\0' || strchr(slash + 1, '/'))))
		toml_fail(
			&g->toml, m->line,
			"[[map]] needs a \"name\": letters, digits, _ and -, with at most one folder");
	for (u32 i = 0; i < g->num_items; i++)
		if (strcmp(g->items[i].name, m->name) == 0)
			toml_fail(
				&g->toml, m->line,
				"\"%s\" is already the name of the data of %s",
				m->name,
				toml_place(&g->toml, g->items[i].line));
	for (u32 i = 0; i < g->num_maps; i++)
		if (strcmp(g->maps[i].name, m->name) == 0)
			toml_fail(&g->toml, m->line,
				  "two maps have the name \"%s\"", m->name);
}

static struct item *read_reference(struct game *g, struct toml_section *s,
				   const char *key)
{
	const char *name = toml_string(&g->toml, s, key, NULL);
	struct item *i;

	if (!name)
		return NULL;
	i = find_named(g, name, strlen(name), s->line);
	if (i->look.kind != KIND_BINARY)
		toml_fail(&g->toml, s->line, "\"%s\" must be binary data",
			  name);
	return i;
}

static struct tileset *read_set(struct game *g, struct toml_section *s)
{
	const char *name = toml_string(&g->toml, s, "tileset", "");

	for (u32 i = 0; i < g->num_tilesets; i++)
		if (strcmp(g->tilesets[i].name, name) == 0)
			return &g->tilesets[i];
	toml_fail(&g->toml, s->line, "no [[tileset]] has the name \"%s\"",
		  name);
	return NULL;
}

static void read_map_palette(struct game *g, struct toml_section *s,
			     struct map *m)
{
	const struct toml_key *k = toml_find(s, "palette");
	u32 colors = 1u << row_bits(m->set->parts[0].item);
	struct look l = { 0 };

	if (!k || k->value.kind != TOML_STRING)
		toml_fail(&g->toml, s->line, "[[map]] needs a \"palette\"");
	read_palette_name(g, k, &l);
	m->palette = l.palette;
	m->number = l.number;
	m->first_row = toml_integer(&g->toml, s, "first_row", 0);
	if (l.number == NONE || l.palette->colors % colors != 0 ||
	    m->first_row >= ROWS ||
	    m->first_row * colors + l.palette->colors >
		    (colors == 256 ? 256 : ROWS * colors))
		toml_fail(
			&g->toml, k->line,
			"a layer has 8 rows of colors at most, and the palette whole rows: %u colors each",
			colors);
}

static void read_layout(struct game *g, struct toml_section *s, struct map *m)
{
	const char *layout = toml_string(&g->toml, s, "layout", "words");

	if (strcmp(layout, "words") == 0)
		m->layout = WORDS;
	else if (strcmp(layout, "columns") == 0)
		m->layout = COLUMNS;
	else if (strcmp(layout, "planes") == 0)
		m->layout = PLANES;
	else
		toml_fail(&g->toml, s->line,
			  "\"layout\" is \"words\", \"columns\" or \"planes\"");
}

/* key = [across, down] */
static void read_pair(struct game *g, struct toml_section *s, const char *key,
		      u32 *across, u32 *down)
{
	const struct toml_key *k = toml_find(s, key);

	if (!k)
		return;
	if (k->value.kind != TOML_ARRAY || k->value.count != 2 ||
	    k->value.items[0].kind != TOML_INTEGER ||
	    k->value.items[1].kind != TOML_INTEGER)
		toml_fail(&g->toml, k->line,
			  "\"%s\" is made of two numbers, [across, down]", key);
	*across = k->value.items[0].number;
	*down = k->value.items[1].number;
}

static int is_side(u32 n)
{
	return n > 0 && n <= SIDE_MAX;
}

static void read_plane(struct game *g, struct toml_section *s, struct map *m)
{
	const struct toml *t = &g->toml;

	m->width = toml_integer(t, s, "width", 0);
	m->height = toml_integer(t, s, "height", 0);
	if (!is_side(m->width) || !is_side(m->height))
		toml_fail(t, s->line,
			  "\"width\" and \"height\" go from 1 to %u cells",
			  SIDE_MAX);
	m->plane_width = m->width;
	m->plane_height = m->height;
	read_pair(g, s, "plane", &m->plane_width, &m->plane_height);
	read_pair(g, s, "from", &m->x, &m->y);
	if (!is_side(m->plane_width) || !is_side(m->plane_height) ||
	    m->x > m->plane_width || m->width > m->plane_width - m->x ||
	    m->y > m->plane_height || m->height > m->plane_height - m->y)
		toml_fail(t, s->line, "the map goes out of its \"plane\"");
	m->screen_width = m->plane_width;
	m->screen_height = m->plane_height;
	read_pair(g, s, "screen", &m->screen_width, &m->screen_height);
	if (!is_side(m->screen_width) || !is_side(m->screen_height) ||
	    m->plane_width % m->screen_width != 0 ||
	    m->plane_height % m->screen_height != 0)
		toml_fail(t, s->line,
			  "the plane must hold a whole number of screens");
}

static void read_map(struct game *g, struct toml_section *s)
{
	const struct toml *t = &g->toml;
	struct map m = { 0 };

	m.name = toml_string(t, s, "name", NULL);
	m.line = s->line;
	check_map_name(g, &m);
	m.set = read_set(g, s);
	m.cells = read_reference(g, s, "cells");
	m.high = read_reference(g, s, "high");
	m.blocks = read_reference(g, s, "blocks");
	m.attributes = read_reference(g, s, "attributes");
	read_layout(g, s, &m);
	read_plane(g, s, &m);
	if (!m.cells)
		toml_fail(t, s->line, "[[map]] needs \"cells\"");
	if (m.high && m.blocks)
		toml_fail(t, s->line,
			  "\"high\" is for words: a block has a single byte");
	read_map_palette(g, s, &m);
	g->maps = add_item(g->maps, &g->num_maps, sizeof(*g->maps));
	g->maps[g->num_maps - 1] = m;
}

void maps_read(struct game *g)
{
	struct toml *t = &g->toml;

	for (u32 i = 0; i < t->count; i++)
		if (strcmp(t->sections[i].name, "tileset") == 0)
			read_tileset(g, &t->sections[i]);
	for (u32 i = 0; i < t->count; i++)
		if (strcmp(t->sections[i].name, "map") == 0)
			read_map(g, &t->sections[i]);
}

/* -------------------------------- sizes ------------------------------- */

static void check_spare(struct game *g, const struct item *i, u32 count)
{
	const struct toml_value *v = i->look.spare;

	for (u32 n = 0; v && n < v->count; n++)
		if (v->items[n].kind != TOML_INTEGER ||
		    v->items[n].number >= count)
			toml_fail(&g->toml, i->line,
				  "\"spare\" lists numbers from 0 to %u",
				  count - 1);
}

static void check_part(struct game *g, struct tileset *s, u32 n)
{
	struct tile_part *p = &s->parts[n];
	u32 tiles = p->item->size / data_tile_size(p->item),
	    next = n + 1 < s->num_parts ? s->parts[n + 1].at : TILES;

	if (p->first >= tiles)
		toml_fail(&g->toml, s->line, "\"%s\" has only %u tiles",
			  p->item->name, tiles);
	p->count = tiles - p->first;
	if (p->count > next - p->at)
		p->count = next - p->at;
	check_spare(g, p->item, tiles);
}

u32 map_plane(const struct map *m)
{
	return m->plane_width * m->plane_height;
}

/* Bytes of `cells`, and of `high`. */
static u32 cells_size(const struct map *m)
{
	return map_plane(m) * (m->blocks || m->high ? 1 : 2);
}

static void check_cells(struct game *g, const struct map *m,
			const struct item *i)
{
	if (i->size < cells_size(m) || i->original_size < cells_size(m))
		toml_fail(
			&g->toml, m->line,
			"\"%s\" has %u bytes, less than this width and height need",
			i->name, i->size);
}

void maps_check(struct game *g)
{
	for (u32 i = 0; i < g->num_tilesets; i++)
		for (u32 n = 0; n < g->tilesets[i].num_parts; n++)
			check_part(g, &g->tilesets[i], n);
	for (u32 i = 0; i < g->num_maps; i++) {
		const struct map *m = &g->maps[i];

		check_cells(g, m, m->cells);
		if (m->high)
			check_cells(g, m, m->high);
		if (m->blocks && (m->blocks->size < 8 * BLOCKS ||
				  m->blocks->original_size < 8 * BLOCKS))
			toml_fail(&g->toml, m->line,
				  "\"%s\" does not hold 256 blocks",
				  m->blocks->name);
		if (m->attributes &&
		    (m->attributes->size < 2 * BLOCKS ||
		     m->attributes->original_size != m->attributes->size))
			toml_fail(&g->toml, m->line,
				  "\"%s\" does not hold two bytes per block",
				  m->attributes->name);
		if (m->blocks)
			check_spare(g, m->blocks, BLOCKS);
	}
}

/* -------------------------------- cells ------------------------------- */

u32 map_columns(const struct map *m)
{
	return m->blocks ? 2 * m->width : m->width;
}

u32 map_rows(const struct map *m)
{
	return m->blocks ? 2 * m->height : m->height;
}

static u32 low_byte(const struct map *m, u32 block, u32 corner)
{
	if (m->layout == PLANES)
		return corner * BLOCKS + block;
	if (m->layout == COLUMNS)
		corner = corner % 2 * 2 + corner / 2;
	return 8 * block + 2 * corner;
}

static u32 high_byte(const struct map *m, u32 block, u32 corner)
{
	return low_byte(m, block, corner) +
	       (m->layout == PLANES ? 4 * BLOCKS : 1);
}

u32 block_get(const struct map *m, const u8 *blocks, u32 block, u32 corner)
{
	return blocks[low_byte(m, block, corner)] |
	       (u32)blocks[high_byte(m, block, corner)] << 8;
}

void block_set(const struct map *m, u8 *blocks, u32 block, u32 corner, u32 cell)
{
	blocks[low_byte(m, block, corner)] = (u8)cell;
	blocks[high_byte(m, block, corner)] = (u8)(cell >> 8);
}

static const u8 *item_data(const struct item *i, enum version version)
{
	return version == ORIGINAL ? i->original :
	       version == BASE	   ? i->base :
				     i->data;
}

u32 map_index(const struct map *m, u32 x, u32 y)
{
	u32 wide = m->screen_width, high = m->screen_height, screen;

	x += m->x;
	y += m->y;
	screen = y / high * (m->plane_width / wide) + x / wide;
	return (screen * high + y % high) * wide + x % wide;
}

u32 cell_get(const struct map *m, enum version version, u32 index)
{
	const u8 *cells = item_data(m->cells, version);

	if (m->blocks)
		return cells[index];
	if (m->high)
		return cells[index] | (u32)item_data(m->high, version)[index]
					      << 8;
	return cells[2 * index] | (u32)cells[2 * index + 1] << 8;
}

void cell_set(const struct map *m, u32 index, u32 cell)
{
	if (m->blocks || m->high)
		m->cells->data[index] = (u8)cell;
	if (m->high)
		m->high->data[index] = (u8)(cell >> 8);
	if (m->blocks || m->high)
		return;
	m->cells->data[2 * index] = (u8)cell;
	m->cells->data[2 * index + 1] = (u8)(cell >> 8);
}

u32 map_cell(const struct view *v, u32 x, u32 y)
{
	const struct map *m = v->map;

	if (!m->blocks)
		return cell_get(m, v->version, map_index(m, x, y));
	return block_get(m, item_data(m->blocks, v->version),
			 cell_get(m, v->version, map_index(m, x / 2, y / 2)),
			 y % 2 * 2 + x % 2);
}

int find_tile(const struct map *m, u32 tile, struct item **item, u32 *index)
{
	for (u32 i = 0; i < m->set->num_parts; i++) {
		const struct tile_part *p = &m->set->parts[i];

		if (tile >= p->at && tile - p->at < p->count) {
			*item = p->item;
			*index = p->first + tile - p->at;
			return 1;
		}
	}
	return 0;
}

/* ------------------------------- drawing ------------------------------ */

static int has_color(const struct view *v, u32 color)
{
	for (u32 i = 0; i < v->num_colors; i++)
		if (v->colors[i] == color)
			return 1;
	return 0;
}

/* The key is a color that the palette does not have: pink if possible. */
static void choose_key(struct view *v)
{
	u32 row = 1u << v->row_bits;

	/* never seen, so that they do not count */
	for (u32 i = 0; i < v->num_colors; i += row)
		v->colors[i] = NONE;
	v->key = 0xff00ff;
	while (has_color(v, v->key))
		v->key += 0x000100;
	for (u32 i = 0; i < v->num_colors; i += row)
		v->colors[i] = v->key;
}

void view_make(const struct game *g, const struct map *m, enum version version,
	       struct view *v)
{
	const u8 *p = palette_colors(g, m->palette, m->number);

	memset(v, 0, sizeof(*v));
	v->map = m;
	v->version = version;
	v->row_bits = row_bits(m->set->parts[0].item);
	for (u32 i = 0; i < m->set->num_parts; i++) {
		const struct tile_part *t = &m->set->parts[i];

		SolarCreatePixelMap(item_data(t->item, version) +
					    t->first * data_tile_size(t->item),
				    v->pixels + t->at * TILE_PIXELS, t->count,
				    t->item->look.bpp);
		memset(v->known + t->at, 1, t->count);
		if (v->tile_colors < 1u << t->item->look.bpp)
			v->tile_colors = 1u << t->item->look.bpp;
	}
	v->num_colors = m->palette->colors;
	for (u32 i = 0; i < v->num_colors; i++)
		v->colors[i] =
			SolarSNEStoPCRGB(p[2 * i] | (u32)p[2 * i + 1] << 8);
	choose_key(v);
}

/* Position in v->colors of pixel 0 of a cell, or NONE if it has no palette. */
static u32 first_color(const struct view *v, u32 cell)
{
	u32 row = cell >> CELL_ROW & 7, first;

	if (v->row_bits == 8)
		return 0;
	if (row < v->map->first_row)
		return NONE;
	first = (row - v->map->first_row) << v->row_bits;
	return first < v->num_colors ? first : NONE;
}

int view_knows(const struct view *v, u32 cell)
{
	return v->known[cell & CELL_TILE] && first_color(v, cell) != NONE;
}

static u32 flip_mask(u32 cell)
{
	return (cell & CELL_FLIP_X ? 7 : 0) | (cell & CELL_FLIP_Y ? 56 : 0);
}

u32 view_pixel(const struct view *v, u32 cell, u32 pixel)
{
	u32 color = v->pixels[(cell & CELL_TILE) * TILE_PIXELS +
			      (pixel ^ flip_mask(cell))];

	return color ? v->colors[first_color(v, cell) + color] : v->key;
}

/* Number in v->colors of each pixel; 0, the key, where nothing is drawn. */
static void draw_numbers(const struct view *v, u32 cell, u8 out[TILE_PIXELS])
{
	u32 tile = cell & CELL_TILE, first = first_color(v, cell);
	const u8 *p = v->pixels + tile * TILE_PIXELS;
	u32 flips = flip_mask(cell);

	for (u32 i = 0; i < TILE_PIXELS; i++) {
		u8 color = p[i ^ flips];

		out[i] = v->known[tile] && first != NONE && color ?
				 (u8)(first + color) :
				 0;
	}
}

void view_draw(const struct view *v, u32 cell, u32 out[TILE_PIXELS])
{
	u8 numbers[TILE_PIXELS];

	draw_numbers(v, cell, numbers);
	for (u32 i = 0; i < TILE_PIXELS; i++)
		out[i] = v->colors[numbers[i]];
}

char *map_file_name(const struct map *m, const char *folder)
{
	return make_text("%s/%s.png", folder, m->name);
}

void map_save(const struct game *g, const struct map *m, const char *name)
{
	u32 columns = map_columns(m), rows = map_rows(m);
	struct view *v = get_memory(sizeof(*v));
	u8 *image = get_memory((size_t)columns * rows * TILE_PIXELS),
	   cell[TILE_PIXELS];

	view_make(g, m, ORIGINAL, v);
	for (u32 y = 0; y < rows; y++)
		for (u32 x = 0; x < columns; x++) {
			u8 *p = image + ((size_t)y * columns * 8 + x) * 8;

			draw_numbers(v, map_cell(v, x, y), cell);
			for (u32 i = 0; i < 8; i++)
				memcpy(p + i * (size_t)columns * 8,
				       cell + 8 * i, 8);
		}
	if (!SolarSavePNG(name, image, 8 * columns, 8 * rows, v->colors,
			  v->num_colors, 0))
		fail("cannot write %s", name);
	free(image);
	free(v);
}
