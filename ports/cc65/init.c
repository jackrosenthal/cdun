/*
 * ports/cc65/init.c - Platform initialization for cc65 targets
 *
 * cc65 targets have no usable environment or real-time clock, so the
 * RNG is seeded with a fixed value.
 */

#include "dun_rng.h"
#include "dun_port.h"

void dun_port_init(void)
{
    dun_rng_seed(1);
}

const char *dun_port_time(void)
{
    return "0:00:00";
}
