/*
 * dun_str_conio.c - Console I/O via conio (cc65 targets)
 */

#include <conio.h>
#include "dun_types.h"
#include "dun_str.h"

void dun_print(const char *s)
{
    cputs(s);
}

void dun_println(const char *s)
{
    cputs(s);
    cputc('\n');
}

void dun_newline(void)
{
    cputc('\n');
}

void dun_print_char(char c)
{
    cputc(c);
}

char *dun_readline(void)
{
    static char buf[INPUT_BUF];
    int i = 0;
    char c;
    while (i < INPUT_BUF - 1) {
        c = (char)cgetc();
        if (c == '\r' || c == '\n')
            break;
        cputc(c);
        buf[i++] = c;
    }
    buf[i] = '\0';
    cputc('\n');
    return buf;
}
