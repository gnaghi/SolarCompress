/*
 * sprites.c - draws the frames of a sprite of Trials of Mana (Collection of
 * Mana, French version).
 *
 *   sprites rom.sfc number(hex) sheet.bmp
 *
 * A frame (SC_TRIALS_OF_MANA_FRAME) is a list of pieces of 16x16 pixels, whose
 * tiles are not compressed. A sprite may be a character, a monster or an
 * object. The picture shows color numbers in gray: the game chooses the palette
 * elsewhere.
 */
#include <stdio.h>
#include <stdlib.h>

#include "example.h"

#define SPRITES 162u
#define SPRITE_TABLE 0x112a40u /* 16 bits each: address / 4 */
#define SPRITE_DATA 0x150000u
#define TILE_BANKS 0x180000u /* bank $D8 */
#define BANK 0x10000u
#define PIECE_SIZE 12u
#define NO_TILE 0xffe0u
#define FRAMES_MAX 512u
#define PER_LINE 8u
#define BACKGROUND 0x203050u

struct box {
	int left, top, right, bottom;
};

static u8 frames[FRAMES_MAX][2 + 15 * PIECE_SIZE];
static const u8 *rom;

/* Positions count from the feet of the character. */
static int from_center(unsigned int v)
{
	return v < 0x80 ? (int)v : (int)v - 0x100;
}

static unsigned int pieces_of(const u8 *frame)
{
	return frame[0] & 15u;
}

static void grow(struct box *b, const u8 *frame)
{
	for (unsigned int i = 0; i < pieces_of(frame); i++) {
		const u8 *piece = frame + 2 + PIECE_SIZE * i;
		int x = from_center(piece[0]), y = from_center(piece[1]);

		b->left = x < b->left ? x : b->left;
		b->top = y < b->top ? y : b->top;
		b->right = x + 16 > b->right ? x + 16 : b->right;
		b->bottom = y + 16 > b->bottom ? y + 16 : b->bottom;
	}
}

static void draw_piece(struct picture *p, const u8 *piece, const u8 *source,
		       const u8 *tiles, int left, int top)
{
	static unsigned int gray[256];

	for (unsigned int i = 0; i < 16; i++)
		gray[128 + i] = i * 0x111111u;
	for (unsigned int i = 0; i < 4; i++) {
		unsigned int tile = get16(source + 4 + 2 * i);
		unsigned int flip_x = piece[2] >> 6 & 1u,
			     flip_y = piece[2] >> 7;
		unsigned int x = (i & 1) ^ flip_x, y = i >> 1 ^ flip_y;
		u8 pixels[TILE_PIXELS];

		if (tile == NO_TILE)
			continue;
		SolarCreatePixelMap(tiles + tile, pixels, 1, SC_4BPP);
		SolarRender8x8(p->pixels, (int)p->width, (int)p->height,
			       left + from_center(piece[0]) + 8 * (int)x,
			       top + from_center(piece[1]) + 8 * (int)y, pixels,
			       gray, flip_x << 14 | flip_y << 15,
			       SC_SPRITE | SC_DRAW);
	}
}

/* The first pieces are in front. A piece may show the tiles of another one. */
static void draw_frame(struct picture *p, const u8 *frame, const u8 *tiles,
		       int left, int top)
{
	for (unsigned int i = pieces_of(frame); i-- > 0;) {
		const u8 *piece = frame + 2 + PIECE_SIZE * i, *source = piece;

		if (!(piece[3] & 0x70)) /* never shown */
			continue;
		while (source[2] & 15) {
			unsigned int back = PIECE_SIZE * (source[2] & 15u);

			if (back > (size_t)(source - frame - 2))
				break; /* tiles of the previous frame */
			source -= back;
		}
		if (!(source[2] & 15))
			draw_piece(p, piece, source, tiles, left, top);
	}
}

/* The list of pointers ends where the first frame starts. */
static unsigned int load_frames(unsigned int data)
{
	unsigned int bank = data / BANK * BANK, end = BANK, count = 0;

	for (unsigned int at = data % BANK + 1; at < end && count < FRAMES_MAX;
	     at += 2) {
		unsigned int offset = get16(rom + bank + at), size;

		size = SolarDecompress(frames[count], bank + offset,
				       sizeof(frames[0]),
				       SC_TRIALS_OF_MANA_FRAME, 0, NULL);
		if (size == 0)
			fail("frame %u cannot be read", count);
		end = offset < end ? offset : end;
		count++;
	}
	return count;
}

int main(int argc, char **argv)
{
	struct box box = { 0, 0, 0, 0 };
	struct picture sheet;
	unsigned int number, data, count, width, height;
	const u8 *tiles;

	if (argc != 4)
		fail("usage: %s rom.sfc number sheet.bmp", argv[0]);
	number = (unsigned int)strtoul(argv[2], NULL, 16);
	if (number >= SPRITES)
		fail("sprites go from 0 to %X", SPRITES - 1);
	rom = open_rom(argv[1], "Trials of Mana (Collection of Mana, French)",
		       0x600000);
	data = SPRITE_DATA + 4 * get16(rom + SPRITE_TABLE + 2 * number);
	tiles = rom + TILE_BANKS + (rom[data] & 15u) * BANK;
	count = load_frames(data);
	for (unsigned int i = 0; i < count; i++)
		grow(&box, frames[i]);

	width = (unsigned int)(box.right - box.left) + 4;
	height = (unsigned int)(box.bottom - box.top) + 4;
	sheet = new_picture(width * PER_LINE,
			    height * ((count + PER_LINE - 1) / PER_LINE),
			    BACKGROUND);
	for (unsigned int i = 0; i < count; i++)
		draw_frame(&sheet, frames[i], tiles,
			   (int)(i % PER_LINE * width) + 2 - box.left,
			   (int)(i / PER_LINE * height) + 2 - box.top);
	printf("%u frames\n", count);
	save_picture(&sheet, argv[3]);
	SolarCloseFile();
	return 0;
}
