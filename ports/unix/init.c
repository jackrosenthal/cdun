/*
 * ports/unix/init.c - Platform initialization for Unix
 */

#include <stdlib.h>
#include <time.h>
#include "dun_types.h"
#include "dun_rng.h"
#include "dun_port.h"

void dun_port_init(void)
{
    const char *seed_env = getenv("DUNNET_SEED");
    if (seed_env)
        dun_rng_seed((uint16_t)strtoul(seed_env, NULL, 10));
    else
        dun_rng_seed((uint16_t)time(NULL));
}

const char *dun_port_time(void)
{
    static char buf[9];
    const char *fixed;
    time_t t;
    struct tm *tm_info;

    fixed = getenv("DUNNET_TIME");
    if (fixed)
        return fixed;

    t = time(NULL);
    if (t == (time_t)-1)
        return "0:00:00";
    tm_info = localtime(&t);
    if (!tm_info)
        return "0:00:00";

    buf[0] = (char)('0' + tm_info->tm_hour / 10);
    buf[1] = (char)('0' + tm_info->tm_hour % 10);
    buf[2] = ':';
    buf[3] = (char)('0' + tm_info->tm_min / 10);
    buf[4] = (char)('0' + tm_info->tm_min % 10);
    buf[5] = ':';
    buf[6] = (char)('0' + tm_info->tm_sec / 10);
    buf[7] = (char)('0' + tm_info->tm_sec % 10);
    buf[8] = '\0';
    return buf;
}
