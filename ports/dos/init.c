/*
 * ports/dos/init.c - Platform initialization for DOS
 */

#include <time.h>
#include "dun_types.h"
#include "dun_rng.h"
#include "dun_port.h"

void dun_port_init(void)
{
    dun_rng_seed((uint16_t)time(NULL));
}

const char *dun_port_time(void)
{
    static char buf[9];
    time_t t = time(NULL);
    struct tm *tm_info;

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
