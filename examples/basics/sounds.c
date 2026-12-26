/*
 * sounds.c - converts a sound sample of any Super Nintendo game to a WAV file.
 *
 *   sounds rom.sfc offset(hex) sample.wav [rate]        default rate: 16000 Hz
 *
 * SC_SNES_BRR is the format of the sound chip. The documents of docs/games/
 * list the samples of each game. The rate is chosen by the music, not stored
 * with the sample.
 */
#include <stdio.h>
#include <stdlib.h>

#include "example.h"

#define WAV_HEADER 44u

static void put(u8 *p, unsigned int v, unsigned int bytes)
{
	for (unsigned int i = 0; i < bytes; i++)
		p[i] = (u8)(v >> 8 * i);
}

static int save_sound(const char *name, const u8 *samples, unsigned int size,
		      unsigned int rate)
{
	u8 h[WAV_HEADER] = "RIFF....WAVEfmt ....................data";
	FILE *f = fopen(name, "wb");
	int ok;

	if (!f)
		return 0;
	put(h + 4, WAV_HEADER - 8 + size, 4);
	put(h + 16, 16, 4);
	put(h + 20, 1, 2); /* not compressed */
	put(h + 22, 1, 2); /* one channel */
	put(h + 24, rate, 4);
	put(h + 28, 2 * rate, 4);
	put(h + 32, 2, 2);
	put(h + 34, 16, 2);
	put(h + 40, size, 4);
	ok = fwrite(h, sizeof(h), 1, f) == 1 &&
	     fwrite(samples, size, 1, f) == 1;
	return fclose(f) == 0 && ok;
}

int main(int argc, char **argv)
{
	/* samples of 16 bits, least significant byte first, as in a WAV file */
	static u8 samples[BLOCK_MAX];
	unsigned int size, end, at, rate = 16000;

	if (argc < 4)
		fail("usage: %s rom.sfc offset sample.wav [rate]", argv[0]);
	at = (unsigned int)strtoul(argv[2], NULL, 16);
	if (argc > 4)
		rate = (unsigned int)strtoul(argv[4], NULL, 10);
	if (!SolarOpenFile(argv[1], SC_READONLY))
		fail("cannot read %s", argv[1]);
	size = SolarDecompress(samples, at, sizeof(samples), SC_SNES_BRR, 0,
			       &end);
	SolarCloseFile();
	if (size == 0)
		fail("no sample at 0x%06X", at);
	if (size > sizeof(samples))
		size = sizeof(samples);
	printf("%u samples, %u bytes in the ROM\n", size / 2, end - at);
	if (!save_sound(argv[3], samples, size, rate))
		fail("cannot write %s", argv[3]);
	return 0;
}
