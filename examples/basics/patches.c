/*
 * patches.c - creates and applies patches.
 *
 *   patches create original.sfc modified.sfc patch.bps
 *   patches apply  patch.bps game.sfc            changes game.sfc
 *
 * The extension chooses the format: .ips, or BPS for any other one. BPS checks
 * that the patch is meant for this file, IPS cannot.
 */
#include <stdio.h>
#include <string.h>

#include "example.h"

static int is_ips(const char *name)
{
	const char *dot = strrchr(name, '.');

	return dot && (!strcmp(dot, ".ips") || !strcmp(dot, ".IPS"));
}

static unsigned int create(const char *patch, const char *original,
			   const char *modified)
{
	if (is_ips(patch))
		return SolarIPSCreate(NULL, patch, original, modified,
				      SC_IPS_CONSOLE);
	return SolarBPSCreate(NULL, patch, original, modified, SC_IPS_CONSOLE);
}

static unsigned int apply(const char *patch, const char *game)
{
	if (is_ips(patch))
		return SolarIPSApply(NULL, patch, game, SC_IPS_CONSOLE);
	return SolarBPSApply(NULL, patch, game, SC_IPS_CONSOLE);
}

int main(int argc, char **argv)
{
	unsigned int done = 0;

	if (argc == 5 && !strcmp(argv[1], "create"))
		done = create(argv[4], argv[2], argv[3]);
	else if (argc == 4 && !strcmp(argv[1], "apply"))
		done = apply(argv[2], argv[3]);
	else
		fail("usage: %s create original modified patch\n"
		     "       %s apply patch game",
		     argv[0], argv[0]);
	return done ? 0 : 1;
}
