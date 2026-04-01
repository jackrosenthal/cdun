#ifndef DUN_PARSE_H
#define DUN_PARSE_H

/*
 * dun_parse.h - Input parsing and verb dispatch
 */

#include "dun_types.h"
#include "dun_state.h"

/* Parse and execute one command.
 * toks: NULL-terminated array of lowercased tokens (ignore-words already
 *       present; parse filters them internally).
 * Returns 0 if the verb was recognized, -1 if not. */
int dun_parse(struct game_state *s, char **toks);

/* Map a direction word to a DIR_* constant.
 * Returns -1 if the word is not a direction. */
int parse_direction(const char *word);

#endif /* DUN_PARSE_H */
