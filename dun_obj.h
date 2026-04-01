#ifndef DUN_OBJ_H
#define DUN_OBJ_H

/*
 * dun_obj.h - Object manipulation functions
 */

#include "dun_types.h"
#include "dun_state.h"

/* --- Room object queries --- */

/* Returns 1 if obj (regular or pobj) is present in room's mutable slot */
int  obj_in_room(const struct game_state *s, int room, int8_t obj);

/* Returns 1 if obj is in player inventory */
int  obj_in_inv(const struct game_state *s, int8_t obj);

/* Returns 1 if obj is in the jar */
int  obj_in_jar(const struct game_state *s, int8_t obj);

/* Returns 1 if obj is accessible (room or inventory) */
int  obj_accessible(const struct game_state *s, int8_t obj);

/* --- Room object mutations --- */

/* Add obj to room; returns 1 on success, 0 if room is full */
int  room_obj_add(struct game_state *s, int room, int8_t obj);

/* Remove obj from room; returns 1 if found and removed, 0 otherwise */
int  room_obj_remove(struct game_state *s, int room, int8_t obj);

/* --- Inventory mutations --- */

/* Add obj to inventory; returns 1 on success, 0 if full */
int  inv_add(struct game_state *s, int8_t obj);

/* Remove obj from inventory; returns 1 if found and removed, 0 otherwise */
int  inv_remove(struct game_state *s, int8_t obj);

/* Count items in inventory (non-EMPTY slots) */
int  inv_count(const struct game_state *s);

/* Total weight of inventory (excluding jar contents) */
int  inv_weight(const struct game_state *s);

/* Total weight of inventory + jar contents (matches original dun-inven-weight) */
int  total_weight(const struct game_state *s);

/* --- Jar mutations --- */

/* Add obj to jar; returns 1 on success, 0 if full */
int  jar_add(struct game_state *s, int8_t obj);

/* Remove obj from jar; returns 1 if found and removed, 0 otherwise */
int  jar_remove(struct game_state *s, int8_t obj);

/* --- Room lighting --- */

/* Returns 1 if room is currently lit (always-lit or lamp present). */
int  room_is_lit(const struct game_state *s, int room);

/* --- Object lookup --- */

/* Resolve a word to an object id; sets *obj_out and returns 1 on success.
 * Returns 0 if word is unrecognized. */
int  obj_lookup(const char *word, int8_t *obj_out);

/* Print "There is a X here." for all objects in room (mutable + silent) */
void room_print_objects(const struct game_state *s, int room);

/* Print inventory list */
void inv_print(const struct game_state *s);

/* Returns 1 if pobj (negative id) is in room's silent list */
int  pobj_in_silent(int room, int8_t pobj);

/* Returns 1 if OBJ_SPECIAL is in the room's mutable object list */
int  room_has_special(const struct game_state *s, int room);

/* Move all objects from src_room to dest_room (for break-cable scatter) */
void room_obj_move_all(struct game_state *s, int src_room, int dest_room);

#endif /* DUN_OBJ_H */
