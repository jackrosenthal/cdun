/*
 * dun_rng.c - Deterministic 16-bit LCG RNG
 *
 * Full-period LCG: state = (state * 25205 + 7517) mod 2^16
 * The identical algorithm is implemented in modified dunnet.el so both
 * produce the same sequence from the same seed.
 */

#include "dun_rng.h"

static uint16_t dun_rng_state;

void dun_rng_seed(uint16_t seed)
{
    dun_rng_state = seed;
}

uint16_t dun_rand_n(uint16_t n)
{
    dun_rng_state = (uint16_t)(dun_rng_state * 25205u + 7517u);
    return dun_rng_state % n;
}
