#ifndef DUN_STR_H
#define DUN_STR_H

/* ============================================================
 * dun_str.h - String utilities for dunnet
 * ============================================================ */

#include "dun_types.h"

/* Output helpers */
void dun_print(const char *s);
void dun_println(const char *s);   /* s followed by newline */
void dun_newline(void);
void dun_print_char(char c);
void dun_print_int(int n);

/* Case-insensitive string comparison (no strcasecmp in C89) */
int dun_stricmp(const char *a, const char *b);

/* Lowercase a string in-place */
void dun_tolower_str(char *s);

/* Tokenize buf (modified in place) into an internal static array.
 * Splits on space, comma, semicolon, colon.
 * Array is NULL-terminated. Returns the array. */
char **dun_tokenize(char *buf);

/* Read a line from stdin into an internal static buffer.
 * Strips trailing newline. Returns pointer to that buffer, or NULL on EOF. */
char *dun_readline(void);

#endif /* DUN_STR_H */
