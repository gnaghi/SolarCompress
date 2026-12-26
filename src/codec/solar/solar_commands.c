/*
 * solar_commands.c - commands common to LZ1, LZ2, LZ3, LZ5, LZ19 and LZ20.
 */
#include "codec/solar/solar.h"

u32 sc_dec_command(struct sc_dec *d, struct sc_operands *o, u32 *type)
{
	*type = o->cmd >> 5;
	if (*type != 7)
		return (o->cmd & 0x1fu) + 1;
	/* Long form: 111 ttt ll llllllll */
	*type = o->cmd >> 2 & 7;
	sc_dec_u8(d, &o->a);
	return ((o->cmd & 3u) << 8 | o->a) + 1;
}

void sc_dec_basic(struct sc_dec *d, struct sc_operands *o, u32 type, u32 len)
{
	if (type == SC_CMD_RAW) {
		sc_dec_literal(d, len);
		return;
	}
	sc_dec_u8(d, &o->a);
	if (type == SC_CMD_RUN) {
		sc_dec_fill(d, o->a, len);
	} else if (type == SC_CMD_ALT) {
		sc_dec_u8(d, &o->b);
		sc_dec_alternate(d, o->a, o->b, len);
	} else {
		sc_dec_ramp(d, o->a, 1, len);
	}
}

void sc_enc_command(struct sc_enc *e, u32 type, u32 len)
{
	len--;
	if (len < 0x20) {
		sc_enc_put(e, type << 5 | len);
	} else if (len < SC_CMD_LONGEST) {
		sc_enc_put(e, 0xe0 | type << 2 | (len >> 8 & 3));
		sc_enc_put(e, len);
	} else {
		sc_enc_put(e, 0xc0 | type << 2);
		sc_enc_put16(e, len, e->big_endian);
	}
}

void sc_enc_basic(struct sc_enc *e, u32 type, u32 len, const u8 *s)
{
	sc_enc_command(e, type, len);
	if (type == SC_CMD_RAW)
		sc_enc_block(e, s, len);
	else
		sc_enc_block(e, s, type == SC_CMD_ALT ? 2 : 1);
}

void sc_enc_command_literals(struct sc_enc *e, u32 end, u32 longest)
{
	/* In several commands if needed: see sc_enc_short_literals. */
	while (e->lit < end) {
		u32 n = sc_min(end - e->lit, longest);

		sc_enc_basic(e, SC_CMD_RAW, n, e->src + e->lit);
		e->lit += n;
	}
}

void sc_enc_command_skip(struct sc_enc *e, u32 longest)
{
	e->pos++;
	if (e->pos - e->lit == longest)
		sc_enc_command_literals(e, e->pos, longest);
}

void sc_enc_advance(struct sc_enc *e, u32 len)
{
	e->pos += len;
	e->lit = e->pos;
}

struct sc_fills sc_find_fills(const u8 *cur, u32 max)
{
	struct sc_fills f = { 0, 0, 0 };

	if (cur[0] == cur[1])
		f.run = sc_run_length(cur, max);
	else
		f.alt = sc_alternate_length(cur, max);
	if (cur[1] == (u8)(cur[0] + 1))
		f.inc = sc_ramp_length(cur, max, 1);
	/* Below this, nothing is gained. */
	if (f.run < 3)
		f.run = 0;
	if (f.alt < 4)
		f.alt = 0;
	if (f.inc < 3)
		f.inc = 0;
	return f;
}

u32 sc_enc_fill(struct sc_enc *e, const struct sc_fills *f, const u8 *cur)
{
	u32 type = f->run ? SC_CMD_RUN : f->alt ? SC_CMD_ALT : SC_CMD_INC;
	u32 len = f->run ? f->run : f->alt ? f->alt : f->inc;

	sc_enc_basic(e, type, len, cur);
	return len;
}
