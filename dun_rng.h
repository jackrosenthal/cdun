#ifndef DUN_RNG_H
#define DUN_RNG_H

/*
 * dun_rng.h - Deterministic 16-bit LCG RNG
 *
 * Both this C implementation and modified dunnet.el use the same LCG so
 * their random outputs match when given the same seed via DUNNET_SEED.
 * Algorithm: state = (state * 25205 + 7517) mod 2^16  (full-period LCG)
 */

#include "dun_types.h"

/* Seed the LCG.  Call once at startup before any dun_rand_n() calls. */
void dun_rng_seed(uint16_t seed);

/* Return a random integer in [0, n).
   Note: result is slightly biased when 65536 is not divisible by n. */
uint16_t dun_rand_n(uint16_t n);

#endif /* DUN_RNG_H */
