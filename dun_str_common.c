/*
 * dun_str_common.c - String utilities (platform-independent)
 */

#include <string.h>
#include <ctype.h>
#include "dun_types.h"
#include "dun_str.h"
#include "dun_pack.h"

void dun_print(const char *s)
{
    while (*s) {
        if (*s == DUN_PACK_SPACE) {
            int count = (s[1] - '0') + 3;
            while (count-- > 0)
                dun_print_char(' ');
            s += 2;
        } else if (*s == DUN_PACK_DICT) {
            int idx = (s[1] - '0') * 10 + (s[2] - '0');
            dun_print(dun_pack_dict[idx]);
            s += 3;
        } else {
            dun_print_char(*s++);
        }
    }
}

void dun_println(const char *s)
{
    dun_print(s);
    dun_print_char('\n');
}

void dun_newline(void)
{
    dun_print_char('\n');
}

void dun_print_int(int n)
{
    char buf[8];
    int i = 0;

    if (n == 0) {
        dun_print("0");
        return;
    }
    while (n > 0) {
        buf[i++] = (char)('0' + n % 10);
        n /= 10;
    }
    while (i-- > 0)
        dun_print_char(buf[i]);
}

int dun_stricmp(const char *a, const char *b)
{
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

void dun_tolower_str(char *s)
{
    while (*s) {
        *s = (char)tolower((unsigned char)*s);
        s++;
    }
}

char **dun_tokenize(char *buf)
{
    static char *toks[MAX_TOKENS + 1];
    int count = 0;
    char *p = buf;

    while (*p && count < MAX_TOKENS) {
        while (*p && (isspace((unsigned char)*p) ||
                      *p == ',' || *p == ';' || *p == ':'))
            p++;
        if (!*p) break;
        toks[count++] = p;
        while (*p && !isspace((unsigned char)*p) &&
               *p != ',' && *p != ';' && *p != ':')
            p++;
        if (*p) {
            *p = '\0';
            p++;
        }
    }
    toks[count] = NULL;
    return toks;
}
