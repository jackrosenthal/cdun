#ifndef DUN_MOVE_H
#define DUN_MOVE_H

/*
 * dun_move.h - Player movement
 */

#include "dun_types.h"
#include "dun_state.h"

/* Attempt to move in direction dir (DIR_NORTH etc.).
 * Prints appropriate messages.
 * Returns 1 if the player actually moved, 0 otherwise. */
int do_move(struct game_state *s, int dir);

/* Handle a ROOM_SPECIAL exit from `from_room` in direction `dir`.
 * Called by do_move when dungeon_map entry == ROOM_SPECIAL.
 * Returns the destination room, or -1 to cancel the move,
 * or -2 if the handler already moved the player directly. */
int special_move(struct game_state *s, int from_room, int dir);

#endif /* DUN_MOVE_H */
