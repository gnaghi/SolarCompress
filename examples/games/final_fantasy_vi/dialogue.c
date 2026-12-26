/*
 * dialogue.c - prints the dialogue of Final Fantasy VI.
 *
 *   dialogue rom.sfc            American (Final Fantasy III) or Japanese ROM
 *
 * Both versions keep their pointers at the same place, but the American one
 * packs pairs of letters (SC_FF6_TEXT) and the Japanese one 24 words
 * (SC_FF6_JAPAN_TEXT). The Japanese characters are printed as codes: the game
 * has no standard character set.
 */
#include <stdio.h>
#include <string.h>

#include "example.h"

#define SPLIT 0xce600u /* first text of the second bank */
#define POINTERS 0xce602u
#define TEXTS 3080u
#define FIRST_BANK 0xd0000u
#define SECOND_BANK 0xe0000u
#define COUNTRY 0xffd9u /* byte of the internal header: 0 = Japan */

static const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
			      "abcdefghijklmnopqrstuvwxyz0123456789!?";

static void show_english(const u8 *text, unsigned int size)
{
	for (unsigned int i = 0; i + 1 < size; i++) {
		unsigned int c = text[i];

		if (c == 0x01)
			fputs(" / ", stdout); /* new line */
		else if (c >= 0x20 && c - 0x20 < strlen(letters))
			putchar(letters[c - 0x20]);
		else if (c == 0x7f)
			putchar(' ');
		else if (c == 0x61)
			putchar(':');
		else if (c == 0x63)
			putchar('\'');
		else if (c == 0x64)
			putchar('-');
		else if (c == 0x65)
			putchar('.');
		else if (c == 0x66)
			putchar(',');
		else if (c == 0x67)
			fputs("...", stdout);
		else if (c == 0x62)
			putchar('"');
		else
			printf("<%02X>", c);
	}
	putchar('\n');
}

/* Codes 1C to 1F start a character of two bytes. */
static void show_japanese(const u8 *text, unsigned int size)
{
	for (unsigned int i = 0; i + 1 < size; i++) {
		if (text[i] >= 0x1c && text[i] < 0x20) {
			printf("%02X", text[i]);
			i++;
		}
		printf("%02X ", text[i]);
	}
	putchar('\n');
}

int main(int argc, char **argv)
{
	static u8 text[BLOCK_MAX];
	unsigned int split, format;
	const u8 *rom;

	if (argc != 2)
		fail("usage: %s rom.sfc", argv[0]);
	rom = open_rom(argv[1], "Final Fantasy III (USA) or VI (Japan)",
		       0x300000);
	format = rom[COUNTRY] ? SC_FF6_TEXT : SC_FF6_JAPAN_TEXT;
	split = get16(rom + SPLIT);
	for (unsigned int i = 0; i < TEXTS; i++) {
		unsigned int bank = i < split ? FIRST_BANK : SECOND_BANK;
		unsigned int size = unpack(
			text, bank + get16(rom + POINTERS + 2 * i), format, 0);

		printf("%4u ", i);
		if (format == SC_FF6_TEXT)
			show_english(text, size);
		else
			show_japanese(text, size);
	}
	SolarCloseFile();
	return 0;
}
