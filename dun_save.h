#ifndef DUN_SAVE_H
#define DUN_SAVE_H

/*
 * dun_save.h - Save and restore game state
 */

#include "dun_types.h"
#include "dun_state.h"

void verb_save(struct game_state *s, int8_t obj, char **toks);
void verb_restore(struct game_state *s, int8_t obj, char **toks);

#endif /* DUN_SAVE_H */
