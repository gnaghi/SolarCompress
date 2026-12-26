/*
 * sc_model.h - amount of information of a sequence of bytes.
 */
#ifndef SC_MODEL_H
#define SC_MODEL_H

#include "sc_internal.h"

struct sc_model;

struct sc_model *sc_model_new(void); /* NULL if memory runs out */
void sc_model_free(struct sc_model *m);
/*
 * Number of bits needed to write the n bytes of p, according to a model that
 * learns as it goes and knows the layout of tiles and tilemaps. Close to 8 * n
 * for noise or already compressed data.
 * bits[i], if bits is not NULL, receives the number of bits of the first i
 * bytes, for i from 0 to n.
 */
u32 sc_model_bits(struct sc_model *m, const u8 *p, u32 n, u32 *bits);
u32 sc_model_log2(u32 v); /* 256 * log2(v), v from 1 to 0xffffff */

#endif
