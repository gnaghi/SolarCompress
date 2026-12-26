# Game files and the `solar` program

A game file says where the data of a game is, and what it looks like. With it, the `solar` program extracts the graphics of a ROM to PNG
pictures, and puts the modified ones back in a new ROM. The file holds addresses only, nothing that belongs to the game.

```sh
build/solar check   games/final_fantasy_iii_usa.toml rom.sfc
build/solar extract games/final_fantasy_iii_usa.toml rom.sfc folder
# edit the pictures of the folder
build/solar insert  games/final_fantasy_iii_usa.toml rom.sfc folder new.sfc
```

- `check` reads everything that the file describes, and prints a summary.
- `extract` writes one file per item, `folder/name.png` or `folder/table/entry.png`, and one picture per map. It refuses to replace existing files, which may be your
  work, unless `-f` is given.
- `insert` compares each file with the ROM and changes only what differs. Files that are missing from the folder are not changed. If no file was
  modified, the new ROM is the same as the original, byte for byte.

The original ROM is never written to. If anything goes wrong, `insert` writes no ROM at all: a picture with a wrong size, a color that is not in the
palette, no room left.

## Editing the pictures

- Keep the size of the picture, and use only the colors of its palette. An indexed PNG keeps the number of each color. An editor that converts
  it to 24 bits is fine too, except that colors which are twice in the palette cannot be told apart: a new pixel then takes the first one.
- The palettes are read, but not modified: changing the palette of the PNG does not change the game.

## Editing the maps

A map is drawn as a whole, one picture per layer. Pink (`FF00FF`) is where the layer below is seen; if a map has this color, the nearest one is
used instead. Draw on the picture, or copy parts of it; `insert` cuts it again into tiles:

1. Where the picture did not change, nothing changes.
2. Elsewhere, it looks for a block, or a tile, turned over if needed, that already looks like the new picture. So copying a part of the map, by
   multiples of the size of the blocks (16 pixels in most games), takes no room at all.
3. If there is none, it writes a new one over one that can be replaced: a tile or a block that the game file lists in `spare`, or, with
   `all_maps`, one that was seen only where the picture was redrawn. If there is none left, it says where, and writes nothing.

What a block does in the game (a wall, a floor...) comes with it: a copied tree blocks the way like the first one. If several
blocks look the same, one that does what the former block did is preferred. A new block does what the block that was there did.

Maps often share their data. `insert` draws again all the maps that use something modified, and accepts only the changes that were asked for.
When the same layer is used by several maps, for example in other colors, it lists them and stops: redraw them all, or add `-s` to accept that
they change too. Maps that are the same in every way have a single picture.

Each group of 8 x 8 pixels can only use the colors of one row of the palette. Tiles that move show their first picture.

If the sheets of tiles are modified too, they are read first: the maps follow, except where their own picture was redrawn.

## Where a modified block goes

1. If its new compressed form is not larger, it stays where it is.
2. Otherwise it goes to the `[[free]]` space, and all the pointers of the game file that led to it are corrected.
3. If there is no room there and `expand` is given, the ROM grows and the block goes to the new part.

The old place is left as it was. The program only knows the pointers that the game file gives: if the game has others, they still lead to the
old block, which is still there. After an insertion, every item of the file, modified or not, is read back from the new ROM and compared.

## Format of the file

A [TOML](https://toml.io) file. The program reads a part of the language: sections, texts on one line, whole numbers (`4096`, `0x1000`,
`0x10_0000`), `true` and `false`, arrays, and comments after `#`. A key that it does not know is refused, with the number of its line.

An address is a position in the ROM without copier header (`0x271650`), or a SNES address in a text (`"$E7:1650"`).

### `[game]`

| Key | |
|---|---|
| `title` | free text |
| `size`, `crc32` | of the ROM without copier header, required: any other ROM is refused. If they are missing, the program prints those of the ROM |
| `mapping` | `"lorom"`, `"hirom"`, `"exlorom"`, `"exhirom"` or `"superfx"`; only needed if the internal header of the ROM is wrong |
| `expand` | size that the ROM may reach, in whole megabytes, `0x400000` at most |
| `include` | other files to read after this one: `["maps.toml"]`, from the folder of this one. They have no `[game]` |
| `all_maps` | `true` if the file describes all the maps that use its tiles and blocks: what is not seen any more can then be replaced |

### `[[free]]`

`start`, and `end`, the position after the last byte. The bytes must all be the same. This proves nothing: a table of zeros looks like free
space. Only list space that you know is not used.

### `[[palette]]`

| Key | |
|---|---|
| `name`, `address` | |
| `colors` | per palette, 16 if missing |
| `count` | number of palettes in a row, 1 if missing |
| `step` | bytes from one palette to the next, if they do not touch |

When the game takes the colors of a palette from several places, leave out `address` and `count`, and write one `[[palette.part]]` after it for
each group of colors. What no part gives is black.

| Key of `[[palette.part]]` | |
|---|---|
| `address` | of the colors in the ROM |
| `to` | number, in the palette, of the first one; 0 if missing |
| `colors` | how many, 16 if missing |
| `rows` | number of such groups, 1 if missing: each one goes 16 colors after the previous one |
| `step` | bytes from one group to the next in the ROM, if they do not touch; 0 repeats the same colors |

```toml
[[palette]]
name = "level"
colors = 128

[[palette.part]] # colors 2 to 7 of rows 2 and 3
address = 0x183180
to = 0x22
colors = 6
rows = 2
```

### `[[block]]`: one piece of data

| Key | |
|---|---|
| `name` | letters, digits, `_` and `-` |
| `address` | |
| `format` | a name of [FORMATS.md](FORMATS.md) such as `"SC_LZ2"`, or `"raw"`. `SC_LZ15`, read backwards, is not supported |
| `format2` | for the formats that need it |
| `size` | in bytes, for raw data; also for `SC_RLE2`, which has no end mark: its decompressed size. This data keeps its size |
| `type` | `"tiles"`: a PNG picture; `"binary"`: the bytes as they are |
| `pointers` | addresses of the pointers to this block. Without them, the block cannot move |
| `pointer` | their size: 24 bits if missing, or 16; a 16-bit pointer keeps the block in its bank |

For tiles:

| Key | |
|---|---|
| `bpp` | 1, 2, 3, 4 or 8, required |
| `palette` | `"name"`, or `"name:12"` for palette 12 of a set. Gray if missing |
| `first_color` | where the colors of these tiles start in the palette, 0 if missing |
| `columns` | tiles per row of the picture, 16 if missing |
| `order` | when the game stores the tiles in another order: the tile to put at each place of the picture, row after row. The list is used again for each group of as many tiles; a last group that is not complete keeps its order |

For the tiles and the blocks of the maps:

| Key | |
|---|---|
| `spare` | numbers of the tiles, or blocks, that nothing uses: new ones can replace them |
| `fixed` | `true`: the maps never change this item |

### `[[tileset]]`: the tiles that a map finds in the video memory

`name`, and `tiles`, in increasing order: `"256:map_tiles/017"` puts the tiles of this item at number 256 and after, up to the next part.
`"256:map_tiles/017+64"` starts from its tile 64.

All the parts have the same `bpp`, except that 3 and 4 can be mixed: the console shows tiles of 3bpp as tiles of 4bpp. They use the first 8 colors
of a row of 16.

### `[[map]]`: one layer

| Key | |
|---|---|
| `name` | also that of its picture; it can have a folder: `"maps/055_1"` |
| `tileset` | name of a `[[tileset]]` |
| `cells` | name of the item, of type `"binary"`, that holds the map |
| `width`, `height` | in cells, 256 at most |
| `high` | without `blocks`: the item that holds the high bytes, when `cells` only has the low ones |
| `screen` | `[across, down]`: the cells are stored by screens of this size, one after the other, from left to right then from top to bottom |
| `plane`, `from` | the map is a part of a larger one: size of the latter, and first cell shown, both `[across, down]` |
| `palette` | `"name"` or `"name:12"`, with whole rows of colors |
| `first_row` | row of the console, from 0 to 7, where this palette starts; 0 if missing |
| `blocks` | without it, a cell is a 16-bit word of the console, for 8 x 8 pixels. With it, a cell is a byte, the number of a block of 2 x 2 tiles in this item |
| `layout` | of the blocks: `"words"`, the four words of a block one after the other: top left, top right, bottom left, bottom right; `"columns"`, the same with the two left ones first; or `"planes"`, the low bytes of the first corner of the 256 blocks, then of the other corners, then the high bytes |
| `attributes` | item with two bytes per block, 256 first ones then 256 second ones, that new blocks copy |

### `[[table]]`: many pieces of data

The keys of `[[block]]` that say how to read the data apply to all the entries, except `pointers`. `palette = "name:*"` gives to each entry the
palette that has its number. `count` is the number of entries. Then, one of:

| Table | Keys |
|---|---|
| Pointers of 24 bits | `address` of the table |
| Pointers of 16 bits | `address`, `pointer = 16`, and `bank`, the bank they lead to |
| Distances from a place | `address`, `pointer`, and `base`, the address that is added to them |
| Low, high and bank bytes in separate tables | `split = [low, high, bank]`; without the last one, `bank` or `base` as above |
| No pointers: data of the same size in a row | `address` of the first one, `stride`, the size of each |

| Optional key | |
|---|---|
| `step` | bytes from one pointer to the next, if there is something else between them |
| `skip` | numbers of the entries to ignore: `[3, 7]` |
| `end` | for raw data without `size`: each entry then goes up to the next one, and the last one up to this address |

Entries that lead to the same data give one file, the first one, and all their pointers are corrected together.

### `[[table.entry]]`: one entry that differs

After its `[[table]]`: `number`, from 0, then `name`, or any of the keys that say how to read the data.

```toml
[[table]]
name = "portraits"
address = "$ED:1D00"
stride = 800
count = 19
format = "raw"
type = "tiles"
bpp = 4
columns = 5
palette = "portraits:*"

[[table.entry]]
number = 0
name = "terra"
```

## Writing a file for another game

[narshe.toml](../examples/game_file/narshe.toml) is a small file to start from, with a comment for each part.

1. Write `[game]` alone and run `check`: it prints the size and the CRC-32 to copy.
2. Find the blocks: `examples/tools/scan`, or the lists of [games/](games/README.md).
3. Find what leads to them. Consecutive blocks whose pointers are 3 bytes apart make a `[[table]]`.
4. Find the palettes: a save state shows the colors on the screen (`examples/tools/state`), to be looked for in the ROM.
5. Describe the maps, and look at their pictures: a wrong tileset or palette is seen at once.
6. Run `check` after each change.

## Files provided

| File | Game | Content |
|---|---|---|
| [final_fantasy_iii_usa.toml](../games/final_fantasy_iii_usa.toml) | Final Fantasy III (USA), that is Final Fantasy VI | portraits, characters and tiles; 403 layers of maps and 56 screens of battle scenes as whole pictures, described in [final_fantasy_iii_usa_maps.toml](../games/final_fantasy_iii_usa_maps.toml) |
| [super_mario_all_stars_and_world_europe.toml](../games/super_mario_all_stars_and_world_europe.toml) | Super Mario All-Stars + Super Mario World (Europe) | tiles of the five games; title and menu; world maps of Super Mario Bros. 3 and Super Mario World; 17 backgrounds of the levels of Super Mario World |
| [narshe.toml](../examples/game_file/narshe.toml) | the first one | example: the portraits and one map |

Not described yet: monsters, the three world maps, the third layer of the maps, menus and fonts of Final Fantasy VI. The spare blocks of its maps
are those that no map shows; the events that change a map during the game were not studied, and may use some of them.

In the Mario file, a sheet is gray when its tiles were not seen on the screen while the file was made. The levels are lists of objects: no map
shows them. No tile is listed as `spare`, and `all_maps` is missing: the maps can only be redrawn with the tiles and blocks that they have. To
draw new tiles, edit the sheets. Half of world 5 of Super Mario Bros. 3, in the sky, may use other colors in the game.
