/*
 * dun_str_stdlib.c - Console I/O via stdio (hosted platforms)
 */

#include <stdio.h>
#include <string.h>
#include "dun_types.h"
#include "dun_str.h"

void dun_print(const char *s)
{
    fputs(s, stdout);
}

void dun_println(const char *s)
{
    fputs(s, stdout);
    putchar('\n');
}

void dun_newline(void)
{
    putchar('\n');
}

void dun_print_char(char c)
{
    putchar((unsigned char)c);
}

char *dun_readline(void)
{
    static char buf[INPUT_BUF];
    char *p;
    fflush(stdout);
    if (!fgets(buf, (int)sizeof(buf), stdin))
        return NULL;
    buf[INPUT_BUF - 1] = '\0';
    p = buf + strlen(buf) - 1;
    while (p >= buf && (*p == '\n' || *p == '\r'))
        *p-- = '\0';
    return buf;
}
