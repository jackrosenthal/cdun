#ifndef DUN_ROOM_H
#define DUN_ROOM_H

/*
 * dun_room.h - Room description and display
 */

#include "dun_types.h"
#include "dun_state.h"

/* Print the full description of a room, including objects and exits.
 * Respects gmode (MODE_MOBY skips long desc if already visited).
 * Prints darkness message if room is unlit. */
void room_look(struct game_state *s);

/* Force-print the full description regardless of visited/gmode */
void room_describe(const struct game_state *s, int room);

/* Print only the short room name (e.g. for compact displays) */
void room_print_name(int room);

#endif /* DUN_ROOM_H */
