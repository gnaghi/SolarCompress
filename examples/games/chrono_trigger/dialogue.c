/*
 * dialogue.c - prints a table of texts of Chrono Trigger (USA).
 *
 *   dialogue rom.sfc [table(hex)]        default table: 18D000
 *
 * SC_CHRONO_TRIGGER_TEXT replaces the codes that stand for a word. The rest is
 * the character set of the game; codes below 0x20 are commands, shown as <xx>.
 * docs/games/chrono_trigger_texts.md lists the ten tables.
 */
#include <stdio.h>
#include <stdlib.h>

#include "example.h"

#define BANK 0x10000u

/* Characters from 0xA0 on; the two quotes are different in the game. */
static const char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
				 "abcdefghijklmnopqrstuvwxyz"
				 "0123456789!?/\"\":&()'.,=-+%";

static void show(const u8 *text, unsigned int size)
{
	for (unsigned int i = 0; i + 1 < size; i++) {
		unsigned int c = text[i];

		if (c >= 0xa0 && c - 0xa0 < sizeof(characters) - 1)
			putchar(characters[c - 0xa0]);
		else if (c == 0xef)
			putchar(' ');
		else
			printf("<%02X>", c);
	}
	putchar('\n');
}

int main(int argc, char **argv)
{
	static u8 text[BLOCK_MAX];
	unsigned int table = 0x18d000, bank, first;
	const u8 *rom;

	if (argc < 2)
		fail("usage: %s rom.sfc [table]", argv[0]);
	if (argc > 2)
		table = (unsigned int)strtoul(argv[2], NULL, 16);
	rom = open_rom(argv[1], "Chrono Trigger (USA)", 0x400000);
	if (table + 2 > SolarGetFileSize())
		fail("this address is outside the ROM");
	bank = table / BANK * BANK;
	/* The first text starts where the table ends. */
	first = bank + get16(rom + table);
	for (unsigned int at = table; at < first; at += 2) {
		unsigned int address = bank + get16(rom + at);

		printf("%06X ", address);
		show(text, unpack(text, address, SC_CHRONO_TRIGGER_TEXT, 0));
	}
	SolarCloseFile();
	return 0;
}
