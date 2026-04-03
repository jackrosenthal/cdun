/*
 * ports/dos/console.c - Console I/O via conio (DOS targets)
 */

#include <conio.h>
#include "dun_types.h"
#include "dun_str.h"

void dun_print_char(char c)
{
    if (c == '\n')
        putch('\r');
    putch(c);
}

char *dun_readline(void)
{
    static char buf[INPUT_BUF];
    int i = 0;
    int c;
    while (i < INPUT_BUF - 1) {
        c = getch();
        if (c == '\r' || c == '\n')
            break;
        putch(c);
        buf[i++] = (char)c;
    }
    buf[i] = '\0';
    putch('\n');
    return buf;
}
