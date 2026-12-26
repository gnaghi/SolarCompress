/*
 * sc_patch.h - tools common to IPS and BPS patches (sc_patch.c).
 *
 * Patches work on their own files, loaded whole in memory, independently of the
 * current file of the library.
 */
#ifndef SC_PATCH_H
#define SC_PATCH_H

#include "rom/sc_buffer.h"

/* Show the message if SC_IPS_CONSOLE asks for it, then return `result`. */
int sc_patch_message(u32 flags, int result, const char *title,
		     const char *text);
int sc_patch_cannot_read(u32 flags, const char *name); /* return 0 */
int sc_patch_cannot_write(u32 flags, const char *name);

/* 0, with a message, if two of the three names are the same. */
int sc_patch_names_differ(u32 flags, const char *patch, const char *rom,
			  const char *rom2, const char *text);

/* Load or save a file; 0, with a message, on failure. */
int sc_patch_load(u32 flags, struct sc_buffer *b, const char *name);
int sc_patch_save(u32 flags, const struct sc_buffer *b, const char *name);

#endif
