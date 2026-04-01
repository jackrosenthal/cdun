/*
 * dun_str_common.c - String utilities (platform-independent)
 */

#include <string.h>
#include <ctype.h>
#include "dun_types.h"
#include "dun_str.h"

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
