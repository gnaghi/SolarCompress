/*
 * sc_patch.c - messages common to IPS and BPS patches.
 */
#include <stdio.h>
#include <string.h>

#include "patch/sc_patch.h"

int sc_patch_message(u32 flags, int result, const char *title, const char *text)
{
	if ((flags & SC_IPS_CONSOLE) && !(flags & SC_IPSQUIET))
		printf("%s: %s\n", title, text);
	return result;
}

int sc_patch_cannot_read(u32 flags, const char *name)
{
	return sc_patch_message(flags, 0, "Couldn't open file for reading!",
				name);
}

int sc_patch_cannot_write(u32 flags, const char *name)
{
	return sc_patch_message(flags, 0, "Couldn't open file for writing!",
				name);
}

int sc_patch_names_differ(u32 flags, const char *patch, const char *rom,
			  const char *rom2, const char *text)
{
	if (strcmp(rom, rom2) != 0 && strcmp(patch, rom) != 0 &&
	    strcmp(patch, rom2) != 0)
		return 1;
	return sc_patch_message(flags, 0, "That's the exact same file!", text);
}

int sc_patch_load(u32 flags, struct sc_buffer *b, const char *name)
{
	return sc_buf_load(b, name) || sc_patch_cannot_read(flags, name);
}

int sc_patch_save(u32 flags, const struct sc_buffer *b, const char *name)
{
	return (b->ok && sc_buf_save(b, name)) ||
	       sc_patch_cannot_write(flags, name);
}
