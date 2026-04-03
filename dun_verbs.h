#ifndef DUN_VERBS_H
#define DUN_VERBS_H

/*
 * dun_verbs.h - Verb handler declarations
 *
 * Each handler receives the game state, the resolved object id (OBJ_EMPTY
 * if none), and the full token array + count for handlers that need more
 * than one argument (e.g. "put X in Y").
 */

#include "dun_types.h"
#include "dun_state.h"

void verb_take   (struct game_state *s, int8_t obj, char **toks);
void verb_drop   (struct game_state *s, int8_t obj, char **toks);
void verb_examine(struct game_state *s, int8_t obj, char **toks);
void verb_put    (struct game_state *s, int8_t obj, char **toks);
void verb_eat    (struct game_state *s, int8_t obj, char **toks);
void verb_feed   (struct game_state *s, int8_t obj, char **toks);
void verb_dig    (struct game_state *s, int8_t obj, char **toks);
void verb_shake  (struct game_state *s, int8_t obj, char **toks);
void verb_climb  (struct game_state *s, int8_t obj, char **toks);
void verb_break  (struct game_state *s, int8_t obj, char **toks);
void verb_turn   (struct game_state *s, int8_t obj, char **toks);
void verb_press  (struct game_state *s, int8_t obj, char **toks);
void verb_type   (struct game_state *s, int8_t obj, char **toks);
void verb_drive  (struct game_state *s, int8_t obj, char **toks);
void verb_swim   (struct game_state *s, int8_t obj, char **toks);
void verb_piss   (struct game_state *s, int8_t obj, char **toks);
void verb_flush  (struct game_state *s, int8_t obj, char **toks);
void verb_sleep  (struct game_state *s, int8_t obj, char **toks);
void verb_power  (struct game_state *s, int8_t obj, char **toks);
void verb_answer (struct game_state *s, int8_t obj, char **toks);
void verb_die    (struct game_state *s, int8_t obj, char **toks);

/* Score computation helpers (also used by endgame) */
int dun_reg_score   (const struct game_state *s);
int dun_endgame_score(const struct game_state *s);
void dun_print_score_total(int total, int endgame_active);

/* Death handler: print "\n", if murdered print "You are dead.", then score, exit */
void dun_die(struct game_state *s, int murdered);

/* Handle OBJ_SPECIAL room object for current room */
void special_object(struct game_state *s);

#endif /* DUN_VERBS_H */
