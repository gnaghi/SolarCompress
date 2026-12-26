/*
 * sc_ips.c - creation and application of IPS patches.
 *
 * These functions work on their own files, independently of the current file of
 * the library.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "patch/sc_patch.h"

#define IPS_EOF 0x454f46u /* "EOF" */
#define IPS_MAX 0xffffffu /* last addressable position */

/*
 * Thresholds of the encoder, those of the DLL. A record costs 5 bytes, 8 if it
 * is a run.
 */
#define RUN_MIN 9u /* run that deserves its own record */
#define RUN_SPLIT 13u /* ... to the point of interrupting a literal */
#define SAME_MAX 5u /* unchanged bytes tolerated inside a literal */
/* below this, a run is written as a literal */
#define SHORT_RUN_MIN 4u
#define EMPTY_PATCH 8u /* "PATCH" + "EOF" */

static void append_be(struct sc_buffer *b, u32 v, u32 bytes)
{
	while (bytes-- > 0)
		sc_buf_append_u8(b, v >> (bytes * 8));
}

/* -------------------------- SNES copier header ------------------------- */

/*
 * Return 0 if nothing changed, 1 if the header was added, 2 if it was removed.
 */
static int apply_header_flags(struct sc_buffer *b, u32 flags)
{
	int present = sc_header_size(b->size) != 0;
	u32 rom = b->size;
	u8 map = 0;

	if (present && (flags & SC_IPS_REMOVE_HEADER)) {
		memmove(b->data, b->data + SC_HEADER_SIZE,
			rom - SC_HEADER_SIZE);
		b->size -= SC_HEADER_SIZE;
		return 2;
	}
	if (present || !(flags & SC_IPS_ADD_HEADER))
		return 0;

	for (u32 at = 0x7fd5; at <= 0xffd5; at += 0x8000) {
		if (rom >= at + 11 && (sc_pair(b->data + at + 7) ^
				       sc_pair(b->data + at + 9)) == 0xffff) {
			map = b->data[at];
			break;
		}
	}
	if (!sc_buf_resize(b, rom + SC_HEADER_SIZE))
		return 0;
	memmove(b->data + SC_HEADER_SIZE, b->data, rom);
	memset(b->data, 0, SC_HEADER_SIZE);
	b->data[0] = (u8)(rom >> 17 << 4);
	b->data[1] = (u8)(rom >> 17 >> 4);
	if (map & 1) { /* HiROM */
		b->data[2] = 0x30;
		b->data[3] = 0x80;
	}
	b->data[8] = 0xaa;
	b->data[9] = 0xbb;
	b->data[10] = 4;
	return 1;
}

/* ------------------------------- creation ------------------------------ */

static void put_literal(struct sc_buffer *out, u32 pos, const u8 *p, u32 n)
{
	append_be(out, pos, 3);
	append_be(out, n, 2);
	sc_buf_append(out, p, n);
}

static void put_run(struct sc_buffer *out, u32 pos, u8 v, u32 n)
{
	append_be(out, pos, 3);
	append_be(out, 0, 2);
	append_be(out, n, 2);
	sc_buf_append(out, &v, 1);
}

/*
 * Drop the final runs of at least 9 bytes: they will cost less in the next
 * record.
 */
static u32 trim_runs(const u8 *p, u32 n)
{
	while (n > RUN_MIN) {
		u32 i = n - 1;

		while (i != 1 && p[i] == p[i - 1])
			i--;
		if (n - i < RUN_MIN)
			break;
		n = i;
	}
	return n;
}

struct record {
	const u8 *p; /* first byte, in the new file */
	u32 len;
	u32 run; /* bytes equal to v, at the end */
	u8 v;
	int rle; /* the whole record is a run */
};

/*
 * Extend the record, to `limit` bytes at most. `o` is the old content, NULL
 * past its end. Return the number of unchanged bytes at the end.
 */
static u32 scan_record(struct record *r, const u8 *o, u32 limit)
{
	u32 same = 0;

	while (!r->rle && r->len < limit) {
		u8 b = r->p[r->len];

		same = o && o[r->len] == b ? same + 1 : 0;
		r->run = b == r->v ? r->run + 1 : 1;
		r->v = b;
		r->len++;
		if (r->len == r->run && r->run >= RUN_MIN) {
			r->rle = 1;
		} else if (r->run > RUN_SPLIT) {
			/* leave the run to the next one */
			r->len -= r->run;
			same = same > r->run ? same - r->run : 0;
			r->run = 0;
			break;
		} else if (same > SAME_MAX) {
			break;
		}
	}
	return same;
}

static void extend_run(struct record *r, u32 limit)
{
	while (r->len < limit && r->p[r->len] == r->v)
		r->len++;
}

/* Remove the unchanged bytes at the end, and choose between run and literal. */
static void trim_record(struct record *r, const u8 *o, u32 same, u32 limit)
{
	if (!r->rle) {
		r->len -= same;
		if (r->len >= RUN_MIN)
			return;
		r->v = r->p[0];
		r->run = 1;
		while (r->run < r->len && r->p[r->run] == r->v)
			r->run++;
		if (r->run != r->len)
			return;
	}
	extend_run(r, limit);
	while (r->len != 1 && o[r->len - 1] == r->v)
		r->len--;
	r->rle = r->len >= SHORT_RUN_MIN;
}

/*
 * Write the record starting at the first difference. Return its length.
 */
static u32 put_record(struct sc_buffer *out, const struct sc_buffer *old,
		      const struct sc_buffer *new, u32 pos)
{
	struct record r = { new->data + pos, 1, 1, new->data[pos], 0 };
	u32 limit;

	if (pos + 1 < old->size) { /* part common to both files */
		const u8 *o = old->data + pos;
		u32 same;

		limit = sc_min(0xffff, sc_min(new->size, old->size) - pos);
		same = scan_record(&r, o, limit);
		if (pos + r.len < old->size) {
			trim_record(&r, o, same, limit);
			if (!r.rle) {
				r.len = trim_runs(r.p, r.len);
				put_literal(out, pos, r.p, r.len);
				return r.len;
			}
			if (pos + r.len < old->size) {
				put_run(out, pos, r.v, r.len);
				return r.len;
			}
		}
	}

	/* Past the end of the old file: everything must be written. */
	limit = sc_min(0xffff, new->size - pos);
	scan_record(&r, NULL, limit);
	if (r.rle) {
		extend_run(&r, limit);
		put_run(out, pos, r.v, r.len);
	} else {
		r.len = r.run < RUN_MIN ? trim_runs(r.p, r.len) : r.len - r.run;
		put_literal(out, pos, r.p, r.len);
	}
	return r.len;
}

/*
 * Position 0x454f46 would be mistaken for the end mark: start from the previous
 * byte, and require some progress (the DLL could loop forever here). Return the
 * position that follows.
 */
static u32 put_record_at_eof(struct sc_buffer *out, const struct sc_buffer *old,
			     const struct sc_buffer *new)
{
	u32 pos = IPS_EOF - 1, mark = out->size,
	    len = put_record(out, old, new, pos);

	if (len < 2 && out->ok) {
		out->size = mark;
		len = 2;
		put_literal(out, pos, new->data + pos, len);
	}
	return pos + len;
}

/* Write the patch. Return 0 if some differences are out of reach. */
static int put_patch(struct sc_buffer *out, const struct sc_buffer *old,
		     const struct sc_buffer *new)
{
	u32 pos = 0;
	int complete = 1;

	sc_buf_append(out, (const u8 *)"PATCH", 5);
	while (pos < new->size && out->ok) {
		if (pos < old->size && old->data[pos] == new->data[pos]) {
			pos++;
		} else if (pos > IPS_MAX) {
			complete = 0;
			break;
		} else if (pos == IPS_EOF) {
			pos = put_record_at_eof(out, old, new);
		} else {
			pos += put_record(out, old, new, pos);
		}
	}
	sc_buf_append(out, (const u8 *)"EOF", 3);
	if (new->size < old->size)
		append_be(out, new->size, 3);
	return complete;
}

/*
 * Load a ROM. As in the original, adding or removing a header also modifies the
 * file.
 */
static int load_rom(u32 flags, struct sc_buffer *b, const char *name)
{
	return sc_patch_load(flags, b, name) &&
	       (!apply_header_flags(b, flags) || sc_patch_save(flags, b, name));
}

static int create_patch(u32 flags, const char *name,
			const struct sc_buffer *old,
			const struct sc_buffer *new, struct sc_buffer *out)
{
	int complete;

	if (new->size < old->size && new->size > IPS_MAX)
		return sc_patch_message(
			flags, 0, "Error!",
			"Sorry, but the IPS patch format does not allow truncating files to sizes that are 16 MB or higher.");
	out->ok = 1;
	complete = put_patch(out, old, new);
	if (!complete)
		sc_patch_message(
			flags, 0, "Failed to create patch for entire file!",
			"Your modified file has changes at or beyond the 16 MB mark.");
	if (!sc_patch_save(flags, out, name))
		return 0;
	if (out->size <= EMPTY_PATCH)
		return sc_patch_message(
			flags, 1, "The files are identical!",
			"The generated patch will do nothing...");
	return complete &&
	       sc_patch_message(flags, 1, "Patch Creation Complete!",
				"The IPS patch was successfully created!");
}

unsigned int SolarIPSCreate(void *hwnd, const char *IPSFileName,
			    const char *ROMFileName, const char *ROM2FileName,
			    unsigned int Flags)
{
	struct sc_buffer old = { 0 }, new = { 0 }, out = { 0 };
	int result;

	(void)hwnd;
	if (!IPSFileName || !ROMFileName || !ROM2FileName ||
	    !sc_patch_names_differ(
		    Flags, IPSFileName, ROMFileName, ROM2FileName,
		    "You should really choose two DIFFERENT file names to create a patch..."))
		return 0;
	result = load_rom(Flags, &old, ROMFileName) &&
		 load_rom(Flags, &new, ROM2FileName) &&
		 create_patch(Flags, IPSFileName, &old, &new, &out);
	free(old.data);
	free(new.data);
	free(out.data);
	return (unsigned int)result;
}

/* ------------------------------ application ---------------------------- */

static void log_line(FILE *log, const char *format, ...)
{
	va_list args;

	if (!log)
		return;
	va_start(args, format);
	vfprintf(log, format, args);
	va_end(args);
}

/* patch.ips -> patch.log */
static FILE *open_log(const char *ips_name)
{
	size_t n = strlen(ips_name), end = n;
	char *name = malloc(n + 5);
	FILE *f;

	if (!name)
		return NULL;
	memcpy(name, ips_name, n + 1);
	for (size_t i = n; i-- > 0 && name[i] != '/' && name[i] != '\\';) {
		if (name[i] == '.') {
			end = i;
			break;
		}
	}
	memcpy(name + end, ".log", 5);
	f = fopen(name, "wb");
	free(name);
	return f;
}

static u32 be(const u8 *p, u32 n)
{
	u32 v = 0;

	while (n-- > 0)
		v = v << 8 | *p++;
	return v;
}

struct ips_reader {
	const u8 *p;
	u32 at, size;
	FILE *log;
	u32 count; /* records applied */
	u32 hole; /* created area that the patch does not fill, or 0 */
};

/* Read an n-byte number, followed by at least `more` others; 0 if truncated. */
static int read_be(struct ips_reader *r, u32 n, u32 more, u32 *v)
{
	if (r->size - r->at < n + more)
		return 0;
	*v = be(r->p + r->at, n);
	r->at += n;
	return 1;
}

/* Note the area created between the old end and `pos`; track its filling. */
static void check_hole(struct ips_reader *r, u32 old_size, u32 pos, u32 n)
{
	if (r->hole != 0 && pos <= r->hole && r->hole < pos + n)
		r->hole = 0;
	if (pos <= old_size)
		return;
	for (u32 q = old_size; q < pos; q += 0xffff)
		log_line(r->log,
			 "%06X    %4X    SE!    xxxxxxxx-xxxxxxxx    xxxxx\r\n",
			 (unsigned int)q,
			 (unsigned int)sc_min(pos - q, 0xffff));
	if (r->hole == 0)
		r->hole = pos;
}

/*
 * Apply the record meant for `pos`, whose position has just been read. Return 0
 * if it is truncated or if memory runs out.
 */
static int apply_record(struct ips_reader *r, struct sc_buffer *rom, u32 pos)
{
	u32 begin = r->at - 3, old_size = rom->size, n;
	int rle;

	if (!read_be(r, 2, 1, &n))
		return 0;
	rle = n == 0;
	if (rle && !read_be(r, 2, 1, &n))
		return 0;
	if (!rle)
		n = sc_min(n, r->size - r->at);

	if (pos + n > rom->size && !sc_buf_resize(rom, pos + n))
		return 0;
	if (n != 0 && rle)
		memset(rom->data + pos, r->p[r->at], n);
	else if (n != 0)
		memcpy(rom->data + pos, r->p + r->at, n);
	r->at += rle ? 1 : n;
	r->count++;
	log_line(r->log, "%06X    %4X    %s    %08X-%08X    %5X\r\n",
		 (unsigned int)pos, (unsigned int)n, rle ? "Yes" : "No ",
		 (unsigned int)begin, (unsigned int)(r->at - 1),
		 (unsigned int)(r->at - begin));
	check_hole(r, old_size, pos, n);
	return 1;
}

/* After the end mark: final size (extension), then unknown data. */
static void apply_end(struct ips_reader *r, struct sc_buffer *rom)
{
	u32 final;

	log_line(r->log, "------    ----    EOF    %08X-%08X    %5X\r\n",
		 (unsigned int)(r->at - 3), (unsigned int)(r->at - 1), 3u);
	if (read_be(r, 3, 0, &final)) {
		sc_buf_resize(rom, final);
		log_line(r->log, "%06X    ----    CHS    %08X-%08X    %5X\r\n",
			 (unsigned int) final, (unsigned int)(r->at - 3),
			 (unsigned int)(r->at - 1), 3u);
	}
	if (r->at < r->size)
		log_line(r->log,
			 "------    ----    ???    %08X-%08X    %5X\r\n",
			 (unsigned int)r->at, (unsigned int)(r->size - 1),
			 (unsigned int)(r->size - r->at));
}

/* Apply the whole patch. Return 0 if it is truncated. */
static int apply_records(struct ips_reader *r, struct sc_buffer *rom)
{
	int complete = 0;
	u32 pos;

	while (read_be(r, 3, 0, &pos)) {
		if (pos == IPS_EOF) {
			apply_end(r, rom);
			complete = 1;
			break;
		}
		if (!apply_record(r, rom, pos))
			break;
	}
	if (rom->ok)
		log_line(r->log, "\r\nTotal Patches: %X (%i)\r\n",
			 (unsigned int)r->count, (int)r->count);
	return complete;
}

static void log_header(FILE *log, int header)
{
	log_line(log, "Solar IPS %s\r\n", "Version 1.03");
	log_line(log, "Apply IPS Patch Log\r\n\r\n");
	if (header)
		log_line(log,
			 "**SNES copier header %s before patching**\r\n\r\n",
			 header == 1 ? "added" : "removed");
	log_line(
		log,
		"Offset    Size    RLE    IPS_File_Range       IPS_File_Size\r\n");
	log_line(log,
		 "------    ----    ID     00000000-00000004        5\r\n");
}

static int apply_patch(u32 flags, const char *ips_name, const char *rom_name,
		       const struct sc_buffer *ips, struct sc_buffer *rom)
{
	struct ips_reader r = { ips->data, 5, ips->size, NULL, 0, 0 };
	int header = apply_header_flags(rom, flags), complete;

	if (flags & SC_IPSLOG)
		r.log = open_log(ips_name);
	log_header(r.log, header);
	complete = apply_records(&r, rom);
	if (r.log)
		fclose(r.log);

	if (!sc_patch_save(flags, rom, rom_name))
		return 0;
	if (!complete)
		return sc_patch_message(
			flags, 1, "Possible IPS File Problem",
			"The file has been patched, but the data in the IPS file appears to be truncated or misaligned...");
	if (r.hole != 0 && (flags & SC_IPSEXTRA_WARNINGS))
		return sc_patch_message(
			flags, 1, "The file was patched, however...",
			"The patch doesn't define what to put in one or more of the expanded areas of the file.");
	return sc_patch_message(flags, 1, "Patching Complete!",
				"The file was successfully patched!");
}

unsigned int SolarIPSApply(void *hwnd, const char *IPSFileName,
			   const char *ROMFileName, unsigned int Flags)
{
	struct sc_buffer ips = { 0 }, rom = { 0 };
	int result = 0;

	(void)hwnd;
	if (!IPSFileName || !ROMFileName)
		return 0;
	if (!sc_patch_load(Flags, &ips, IPSFileName))
		result = 0;
	else if (ips.size < 5 || memcmp(ips.data, "PATCH", 5) != 0)
		sc_patch_message(Flags, 0, "This is not an IPS file!",
				 IPSFileName);
	else if (!sc_buf_load(&rom, ROMFileName))
		sc_patch_cannot_write(Flags, ROMFileName);
	else
		result = apply_patch(Flags, IPSFileName, ROMFileName, &ips,
				     &rom);
	free(ips.data);
	free(rom.data);
	return (unsigned int)result;
}
