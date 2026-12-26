/*
 * redraw.h - turns the modified pictures of the maps into cells, blocks and
 * tiles.
 */
#ifndef SOLAR_REDRAW_H
#define SOLAR_REDRAW_H

#include "game.h"

/*
 * Reads the pictures of `folder` and changes i->data of the items, whose own
 * files were read before. Nothing changes on a map whose picture was not
 * modified, except, with `shared`, the cells that it has in common with a
 * redrawn one: if that is not possible, or on any mistake, the program ends.
 * Returns the number of pictures that were found.
 */
u32 redraw_maps(struct game *g, const char *folder, int shared);

#endif
