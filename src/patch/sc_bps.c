/*
 * sc_bps.c - creation and application of BPS patches (absent from the DLL).
 *
 * File: "BPS1", source size, target size, metadata size (variable-length
 * numbers), metadata, commands, then three little-endian CRC-32: source file,
 * target file, and the patch itself (without these last four bytes).
 *
 * Command: variable-length number (length - 1) << 2 | type.
 *   SOURCE_READ  copies the source at the current position of the target
 *   TARGET_READ  literal bytes, contained in the patch
 *   SOURCE_COPY  copies any place of the source
 *   TARGET_COPY  copies an already written place of the target (overlap
 *                allowed)
 * Both COPY are followed by a signed displacement (bit 0 = sign), relative to
 * the end of the previous copy of the same type.
 */
#include <stdlib.h>
#include <string.h>

#include "patch/sc_patch.h"

enum { SOURCE_READ, TARGET_READ, SOURCE_COPY, TARGET_COPY };

#define MAGIC_SIZE 4u
#define FOOTER_SIZE 12u /* three CRC-32 */
#define SMALLEST_PATCH (MAGIC_SIZE + 3u + FOOTER_SIZE)

/* ------------------------------ application ---------------------------- */

struct reader {
	const u8 *p;
	u32 at, end;
	int ok; /* 0: truncated or oversized number */
};

/*
 * Groups of 7 bits, low bits first; bit 7 marks the last one. Each additional
 * group adds 1, so that each number has only one encoding.
 */
static u32 read_number(struct reader *r)
{
	uint64_t value = 0, unit = 1;

	while (r->ok && r->at < r->end) {
		u8 b = r->p[r->at++];

		value += (b & 0x7f) * unit;
		if (value > 0xffffffffu)
			break;
		if (b & 0x80)
			return (u32)value;
		unit <<= 7;
		value += unit;
	}
	r->ok = 0;
	return 0;
}

static u32 read_le32(const u8 *p)
{
	return sc_pair(p) | sc_pair(p + 2) << 16;
}

/*
 * Move *at by the offset read, then check that n bytes fit there before
 * `limit`.
 */
static int move_cursor(struct reader *r, uint64_t *at, u32 n, uint64_t limit)
{
	u32 v = read_number(r), dist = v >> 1;

	if (!r->ok || ((v & 1) && dist > *at))
		return 0;
	*at = (v & 1) ? *at - dist : *at + dist;
	return *at < limit && n <= limit - *at;
}

/*
 * Rebuild the target, already allocated at its final size. 0 if a command is
 * invalid.
 */
static int run_commands(struct reader *r, const struct sc_buffer *source,
			struct sc_buffer *target)
{
	uint64_t source_at = 0, target_at = 0;
	u32 out = 0;

	while (r->at < r->end) {
		u32 command = read_number(r), n = (command >> 2) + 1;

		if (!r->ok || n > target->size - out)
			return 0;
		switch (command & 3) {
		case SOURCE_READ:
			if (out >= source->size || n > source->size - out)
				return 0;
			memcpy(target->data + out, source->data + out, n);
			break;
		case TARGET_READ:
			if (n > r->end - r->at)
				return 0;
			memcpy(target->data + out, r->p + r->at, n);
			r->at += n;
			break;
		case SOURCE_COPY:
			if (!move_cursor(r, &source_at, n, source->size))
				return 0;
			memcpy(target->data + out, source->data + source_at, n);
			source_at += n;
			break;
		default:
			/*
			 * The start must already be written; the rest may be
			 * written by the copy itself.
			 */
			if (!move_cursor(r, &target_at, 1, out))
				return 0;
			for (u32 i = 0; i < n; i++)
				target->data[out + i] =
					target->data[target_at++];
			break;
		}
		out += n;
	}
	return out == target->size;
}

struct bps_header {
	struct reader r; /* placed on the first command */
	u32 source_size, target_size;
	u32 source_crc, target_crc;
};

static const char bad_file[] = "This is not a valid BPS file!";

/* Check the patch and read its header; 0, with a message, if it is wrong. */
static int read_header(u32 flags, const char *name,
		       const struct sc_buffer *patch, struct bps_header *h)
{
	struct reader *r = &h->r;
	const u8 *footer;
	u32 metadata_size;

	if (patch->size < SMALLEST_PATCH ||
	    memcmp(patch->data, "BPS1", MAGIC_SIZE) != 0)
		return sc_patch_message(flags, 0, bad_file, name);
	footer = patch->data + patch->size - FOOTER_SIZE;
	h->source_crc = read_le32(footer);
	h->target_crc = read_le32(footer + 4);
	if (sc_crc32(patch->data, patch->size - 4) != read_le32(footer + 8))
		return sc_patch_message(
			flags, 0, bad_file,
			"The patch is corrupted (wrong checksum).");
	r->p = patch->data;
	r->at = MAGIC_SIZE;
	r->end = patch->size - FOOTER_SIZE;
	r->ok = 1;
	h->source_size = read_number(r);
	h->target_size = read_number(r);
	metadata_size = read_number(r);
	if (!r->ok || metadata_size > r->end - r->at ||
	    h->target_size > SC_BUF_MAX)
		return sc_patch_message(flags, 0, bad_file, name);
	r->at += metadata_size;
	return 1;
}

static int check_source(u32 flags, const struct bps_header *h,
			const struct sc_buffer *source)
{
	u32 crc = sc_crc32(source->data, source->size);

	if (source->size == h->source_size && crc == h->source_crc)
		return 1;
	return sc_patch_message(
		flags, 0, "Wrong file!",
		source->size == h->target_size && crc == h->target_crc ?
			"This file has already been patched." :
			"The patch was made for a different file.");
}

static int build_target(u32 flags, struct bps_header *h,
			const struct sc_buffer *source,
			struct sc_buffer *target)
{
	target->ok = 1;
	if (!sc_buf_resize(target, h->target_size))
		return sc_patch_message(flags, 0, "Error!",
					"Not enough memory.");
	if (!run_commands(&h->r, source, target) ||
	    sc_crc32(target->data, target->size) != h->target_crc)
		return sc_patch_message(
			flags, 0, bad_file,
			"The result would be wrong; nothing was written.");
	return 1;
}

unsigned int SolarBPSApply(void *hwnd, const char *BPSFileName,
			   const char *ROMFileName, unsigned int Flags)
{
	struct sc_buffer patch = { 0 }, source = { 0 }, target = { 0 };
	struct bps_header h;
	int result;

	(void)hwnd;
	if (!BPSFileName || !ROMFileName)
		return 0;
	result = sc_patch_load(Flags, &patch, BPSFileName) &&
		 read_header(Flags, BPSFileName, &patch, &h) &&
		 sc_patch_load(Flags, &source, ROMFileName) &&
		 check_source(Flags, &h, &source) &&
		 build_target(Flags, &h, &source, &target) &&
		 sc_patch_save(Flags, &target, ROMFileName) &&
		 sc_patch_message(Flags, 1, "Patching Complete!",
				  "The file was successfully patched!");
	free(patch.data);
	free(source.data);
	free(target.data);
	return (unsigned int)result;
}

/* ------------------------------- creation ------------------------------ */

/*
 * Greedy search. The positions of both files are chained by the hash of their
 * first KEY_SIZE bytes. Changing these settings alters the size of the patch,
 * never its validity.
 */
#define KEY_SIZE 4u
#define HASH_BITS 18
#define HASH_COUNT (1u << HASH_BITS)
#define CHAIN_MAX 128u /* candidates examined per file and position */
/* length from which the search stops */
#define LONG_ENOUGH 1024u

struct chains {
	u32 *head; /* HASH_COUNT entries */
	u32 *next; /* one per byte of the file */
};

struct match {
	u32 type, len, from;
	u32 gain; /* bytes saved compared with literals */
};

struct creator {
	const struct sc_buffer *source, *target;
	struct sc_buffer *out;
	struct chains in_source, in_target;
	u32 pos; /* current position in the target */
	u32 lit; /* first byte not emitted yet */
	u32 indexed; /* the target is indexed up to here */
	u32 source_at, target_at; /* end of the last copy of each type */
};

static void put_number(struct sc_buffer *out, u32 v)
{
	while (v > 0x7f) {
		sc_buf_append_u8(out, v & 0x7f);
		v = (v >> 7) - 1;
	}
	sc_buf_append_u8(out, v | 0x80);
}

static u32 number_size(u32 v)
{
	u32 n = 1;

	for (; v > 0x7f; v = (v >> 7) - 1)
		n++;
	return n;
}

static void put_le32(struct sc_buffer *out, u32 v)
{
	for (u32 i = 0; i < 32; i += 8)
		sc_buf_append_u8(out, v >> i);
}

static void put_command(struct sc_buffer *out, u32 type, u32 len)
{
	put_number(out, (len - 1) << 2 | type);
}

static u32 signed_offset(u32 from, u32 to)
{
	return to < from ? (from - to) << 1 | 1 : (to - from) << 1;
}

static int alloc_chains(struct chains *c, u32 size)
{
	c->head = malloc(HASH_COUNT * sizeof(*c->head));
	c->next = malloc(((size_t)size + 1) * sizeof(*c->next));
	if (!c->head || !c->next)
		return 0;
	/* SC_NIL everywhere */
	memset(c->head, 0xff, HASH_COUNT * sizeof(*c->head));
	return 1;
}

static void free_chains(struct chains *c)
{
	free(c->head);
	free(c->next);
}

static u32 hash(const u8 *p)
{
	return (read_le32(p) * 2654435761u & 0xffffffffu) >> (32 - HASH_BITS);
}

/*
 * Add position `at` at the head of its chain. The inside of a run is left out:
 * it would clutter the chains, and the start of the run is enough.
 */
static void index_position(struct chains *c, const struct sc_buffer *file,
			   u32 at)
{
	const u8 *p = file->data + at;
	u32 k;

	if (file->size - at < KEY_SIZE ||
	    (at != 0 && memcmp(p - 1, p, KEY_SIZE) == 0))
		return;
	k = hash(p);
	c->next[at] = c->head[k];
	c->head[k] = at;
}

static void consider(struct creator *c, struct match *best, u32 type, u32 from)
{
	/*
	 * In TARGET_COPY, the source may overlap the target: it is bounded only
	 * by `max`.
	 */
	const struct sc_buffer *file = type == TARGET_COPY ? c->target :
							     c->source;
	u32 max = sc_min(c->target->size - c->pos, file->size - from), len,
	    cost;

	len = sc_match(file->data + from, c->target->data + c->pos, 0, max);
	if (len == 0)
		return;
	cost = number_size((len - 1) << 2);
	if (type == SOURCE_COPY)
		cost += number_size(signed_offset(c->source_at, from));
	else if (type == TARGET_COPY)
		cost += number_size(signed_offset(c->target_at, from));
	/*
	 * Interrupting literals forces a new series of them to be opened: one
	 * more byte.
	 */
	if (c->pos != c->lit)
		cost++;
	if (len > cost && len - cost > best->gain) {
		best->type = type;
		best->len = len;
		best->from = from;
		best->gain = len - cost;
	}
}

static void search_chain(struct creator *c, struct match *best, u32 type)
{
	const struct chains *chains = type == TARGET_COPY ? &c->in_target :
							    &c->in_source;
	u32 p = chains->head[hash(c->target->data + c->pos)];

	for (u32 i = 0; i < CHAIN_MAX && p != SC_NIL && best->len < LONG_ENOUGH;
	     i++) {
		consider(c, best, type, p);
		p = chains->next[p];
	}
}

static struct match find_match(struct creator *c)
{
	struct match best = { TARGET_READ, 0, 0, 0 };

	if (c->pos < c->source->size)
		consider(c, &best, SOURCE_READ, c->pos);
	if (best.len >= LONG_ENOUGH)
		return best;
	if (c->source_at < c->source->size) /* continues the last copy */
		consider(c, &best, SOURCE_COPY, c->source_at);
	if (c->pos != 0) /* run of one byte */
		consider(c, &best, TARGET_COPY, c->pos - 1);
	if (c->target->size - c->pos >= KEY_SIZE) {
		search_chain(c, &best, SOURCE_COPY);
		search_chain(c, &best, TARGET_COPY);
	}
	return best;
}

static void flush_literals(struct creator *c)
{
	u32 n = c->pos - c->lit;

	if (n == 0)
		return;
	put_command(c->out, TARGET_READ, n);
	sc_buf_append(c->out, c->target->data + c->lit, n);
	c->lit = c->pos;
}

static void put_match(struct creator *c, const struct match *m)
{
	u32 *cursor = m->type == SOURCE_COPY ? &c->source_at : &c->target_at;

	flush_literals(c);
	put_command(c->out, m->type, m->len);
	if (m->type != SOURCE_READ) {
		put_number(c->out, signed_offset(*cursor, m->from));
		*cursor = m->from + m->len;
	}
	c->pos += m->len;
	c->lit = c->pos;
}

/* Write all the commands. Return 0 if memory runs out. */
static int put_commands(const struct sc_buffer *source,
			const struct sc_buffer *target, struct sc_buffer *out)
{
	struct creator c = { 0 };
	int ok;

	c.source = source;
	c.target = target;
	c.out = out;
	ok = alloc_chains(&c.in_source, source->size) &&
	     alloc_chains(&c.in_target, target->size);
	if (ok) {
		for (u32 i = source->size; i-- > 0;)
			index_position(&c.in_source, source, i);
		while (c.pos < target->size && out->ok) {
			struct match m;

			while (c.indexed < c.pos)
				index_position(&c.in_target, target,
					       c.indexed++);
			m = find_match(&c);
			if (m.gain != 0)
				put_match(&c, &m);
			else
				c.pos++;
		}
		flush_literals(&c);
	}
	free_chains(&c.in_source);
	free_chains(&c.in_target);
	return ok && out->ok;
}

static int create_patch(u32 flags, const struct sc_buffer *source,
			const struct sc_buffer *target, struct sc_buffer *out)
{
	/* A command encodes (length - 1) << 2 on 32 bits. */
	if (source->size > SC_BPS_SIZE_MAX || target->size > SC_BPS_SIZE_MAX)
		return sc_patch_message(flags, 0, "Error!",
					"The files are too large.");
	out->ok = 1;
	sc_buf_append(out, (const u8 *)"BPS1", MAGIC_SIZE);
	put_number(out, source->size);
	put_number(out, target->size);
	put_number(out, 0); /* no metadata */
	if (!put_commands(source, target, out))
		return sc_patch_message(flags, 0, "Error!",
					"Not enough memory.");
	put_le32(out, sc_crc32(source->data, source->size));
	put_le32(out, sc_crc32(target->data, target->size));
	put_le32(out, out->ok ? sc_crc32(out->data, out->size) : 0);
	return 1;
}

unsigned int SolarBPSCreate(void *hwnd, const char *BPSFileName,
			    const char *ROMFileName, const char *ROM2FileName,
			    unsigned int Flags)
{
	struct sc_buffer source = { 0 }, target = { 0 }, out = { 0 };
	int result;

	(void)hwnd;
	if (!BPSFileName || !ROMFileName || !ROM2FileName ||
	    !sc_patch_names_differ(Flags, BPSFileName, ROMFileName,
				   ROM2FileName,
				   "The three file names must be different."))
		return 0;
	result = sc_patch_load(Flags, &source, ROMFileName) &&
		 sc_patch_load(Flags, &target, ROM2FileName) &&
		 create_patch(Flags, &source, &target, &out) &&
		 sc_patch_save(Flags, &out, BPSFileName) &&
		 sc_patch_message(Flags, 1, "Patch Creation Complete!",
				  "The BPS patch was successfully created!");
	free(source.data);
	free(target.data);
	free(out.data);
	return (unsigned int)result;
}
