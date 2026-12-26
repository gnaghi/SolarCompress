/*
 * main.c - extracts the data of a game to files, and puts them back.
 *
 *   solar check game.toml rom.sfc
 *   solar extract [-f] game.toml rom.sfc folder
 *   solar insert [-s] game.toml rom.sfc folder new.sfc
 *
 * The game file says where the data is: see docs/GAME_FILES.md.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "insert.h"
#include "maps.h"

static const char usage[] =
	"usage: solar check game.toml rom.sfc\n"
	"       solar extract [-f] game.toml rom.sfc folder\n"
	"       solar insert [-s] game.toml rom.sfc folder new.sfc\n"
	"\n"
	"check     reads all the data that the game file describes\n"
	"extract   writes it to a folder; -f replaces the files already there\n"
	"insert    writes a new ROM with the modified files; -s accepts that a redrawn\n"
	"          map changes the others that share its cells\n";

static void load(struct game *g, const char *file, const char *rom)
{
	u32 errors;

	game_load(g, file, rom);
	errors = data_read_all(g);
	if (errors)
		fail("%u item(s) of %s cannot be read", errors, file);
	if (g->num_items == 0)
		fail("%s describes no [[block]] and no [[table]]", file);
	maps_check(g);
}

/* --------------------------------- check ------------------------------ */

/* Size of the name of the table, or of the whole name for a block. */
static size_t group_size(const char *name)
{
	return strcspn(name, "/");
}

static u32 print_group(const struct game *g, u32 first)
{
	const char *name = g->items[first].name;
	size_t size = group_size(name);
	u32 stored = 0, total = 0, n = first;

	for (; n < g->num_items; n++) {
		const struct item *i = &g->items[n];

		if (n > first && (group_size(i->name) != size ||
				  memcmp(i->name, name, size) != 0))
			break;
		stored += i->end - i->address;
		total += i->size;
	}
	printf("%-32.*s %5u %10u %10u\n", (int)size, name, n - first, stored,
	       total);
	return n;
}

static int check(char **names)
{
	struct game g;
	u32 room = 0;

	load(&g, names[0], names[1]);
	printf("%-32s %5s %10s %10s\n", "name", "items", "in the ROM", "data");
	for (u32 n = 0; n < g.num_items;)
		n = print_group(&g, n);
	for (u32 n = 0; n < g.num_free; n++)
		room += g.free[n].end - g.free[n].start;
	if (g.num_maps)
		printf("%-32s %5u\n", "maps", g.num_maps);
	printf("%u items, %u more pointers to the same data, %u free bytes\n",
	       g.num_items, g.num_shared, room);
	game_free(&g);
	return 0;
}

/* -------------------------------- extract ----------------------------- */

/* The items come first, then the maps. */
static char *file_name(const struct game *g, u32 n, const char *folder)
{
	return n < g->num_items ?
		       data_file_name(&g->items[n], folder) :
		       map_file_name(&g->maps[n - g->num_items], folder);
}

static void refuse_existing(const struct game *g, const char *folder)
{
	for (u32 n = 0; n < g->num_items + g->num_maps; n++) {
		char *name = file_name(g, n, folder);

		if (file_exists(name))
			fail("%s already exists: add -f to replace it and the others",
			     name);
		free(name);
	}
}

/* The folder of the file, inside the main one. */
static void make_folder(const char *file)
{
	const char *slash = strrchr(file, '/');
	char *folder = copy_text(file, (size_t)(slash - file));

	if (!make_directory(folder))
		fail("cannot create the folder %s", folder);
	free(folder);
}

static int extract(char **names, int replace)
{
	const char *folder = names[2];
	struct game g;
	u32 count;

	load(&g, names[0], names[1]);
	if (!replace)
		refuse_existing(&g, folder);
	if (!make_directory(folder))
		fail("cannot create the folder %s", folder);
	count = g.num_items + g.num_maps;
	for (u32 n = 0; n < count; n++) {
		char *name = file_name(&g, n, folder);

		make_folder(name);
		if (n < g.num_items)
			data_save(&g, &g.items[n], name);
		else
			map_save(&g, &g.maps[n - g.num_items], name);
		free(name);
	}
	printf("%u files written in %s\n", count, folder);
	game_free(&g);
	return 0;
}

/* -------------------------------- insert ------------------------------ */

static int insert(char **names, int shared)
{
	struct game g;
	u32 count;

	if (same_file(names[1], names[3]))
		fail("%s is the original ROM: choose another name", names[3]);
	load(&g, names[0], names[1]);
	count = insert_folder(&g, names[2], shared);
	rom_save(&g.rom, names[3]);
	if (count)
		printf("%u item(s) modified in %s\n", count, names[3]);
	else
		printf("no file is modified: %s is the same as the original\n",
		       names[3]);
	game_free(&g);
	return 0;
}

int main(int argc, char **argv)
{
	int replace = argc > 2 && strcmp(argv[2], "-f") == 0,
	    shared = argc > 2 && strcmp(argv[2], "-s") == 0;

	if (argc == 4 && strcmp(argv[1], "check") == 0)
		return check(argv + 2);
	if (argc == 5 + replace && strcmp(argv[1], "extract") == 0)
		return extract(argv + 2 + replace, replace);
	if (argc == 6 + shared && strcmp(argv[1], "insert") == 0)
		return insert(argv + 2 + shared, shared);
	fputs(usage, stderr);
	return 2;
}
