/*
 * insert.h - puts the modified files back in the ROM in memory.
 */
#ifndef SOLAR_INSERT_H
#define SOLAR_INSERT_H

#include "game.h"

/*
 * Reads the files of `folder`, and changes the ROM where they differ from it.
 * Returns the number of items changed. Any mistake ends the program.
 * `shared`: see redraw_maps.
 */
u32 insert_folder(struct game *g, const char *folder, int shared);

#endif
