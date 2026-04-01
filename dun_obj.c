/*
 * dun_obj.c - Object manipulation functions
 */

#include <string.h>
#include "dun_types.h"
#include "dun_state.h"
#include "dun_data.h"
#include "dun_str.h"
#include "dun_obj.h"

/* ------------------------------------------------------------------ */
/* Room object queries                                                  */
/* ------------------------------------------------------------------ */

int obj_in_room(const struct game_state *s, int room, int8_t obj)
{
    int i;
    for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
        if (s->room_obj[room][i] == OBJ_EMPTY)
            break;
        if (s->room_obj[room][i] == obj)
            return TRUE;
    }
    return FALSE;
}

int obj_in_inv(const struct game_state *s, int8_t obj)
{
    int i;
    for (i = 0; i < MAX_INV; i++) {
        if (s->inventory[i] == obj)
            return TRUE;
    }
    return FALSE;
}

int obj_in_jar(const struct game_state *s, int8_t obj)
{
    int i;
    for (i = 0; i < MAX_JAR; i++) {
        if (s->jar[i] == obj)
            return TRUE;
    }
    return FALSE;
}

int obj_accessible(const struct game_state *s, int8_t obj)
{
    return obj_in_inv(s, obj) || obj_in_room(s, s->current_room, obj);
}

/* ------------------------------------------------------------------ */
/* Room object mutations                                                */
/* ------------------------------------------------------------------ */

int room_obj_add(struct game_state *s, int room, int8_t obj)
{
    int i;
    for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
        if (s->room_obj[room][i] == OBJ_EMPTY) {
            s->room_obj[room][i] = obj;
            return TRUE;
        }
    }
    return FALSE;
}

int room_obj_remove(struct game_state *s, int room, int8_t obj)
{
    int i, j;
    for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
        if (s->room_obj[room][i] == OBJ_EMPTY)
            break;
        if (s->room_obj[room][i] == obj) {
            /* Shift remaining entries left */
            for (j = i; j < MAX_OBJS_PER_ROOM - 1; j++)
                s->room_obj[room][j] = s->room_obj[room][j + 1];
            s->room_obj[room][MAX_OBJS_PER_ROOM - 1] = OBJ_EMPTY;
            return TRUE;
        }
    }
    return FALSE;
}

/* ------------------------------------------------------------------ */
/* Inventory mutations                                                  */
/* ------------------------------------------------------------------ */

int inv_add(struct game_state *s, int8_t obj)
{
    int i;
    for (i = 0; i < MAX_INV; i++) {
        if (s->inventory[i] == OBJ_EMPTY) {
            s->inventory[i] = obj;
            return TRUE;
        }
    }
    return FALSE;
}

int inv_remove(struct game_state *s, int8_t obj)
{
    int i, j;
    for (i = 0; i < MAX_INV; i++) {
        if (s->inventory[i] == obj) {
            for (j = i; j < MAX_INV - 1; j++)
                s->inventory[j] = s->inventory[j + 1];
            s->inventory[MAX_INV - 1] = OBJ_EMPTY;
            return TRUE;
        }
    }
    return FALSE;
}

int inv_count(const struct game_state *s)
{
    int i, n = 0;
    for (i = 0; i < MAX_INV; i++)
        if (s->inventory[i] != OBJ_EMPTY)
            n++;
    return n;
}

int inv_weight(const struct game_state *s)
{
    int i, w = 0;
    for (i = 0; i < MAX_INV; i++) {
        if (s->inventory[i] != OBJ_EMPTY && s->inventory[i] >= 0)
            w += obj_weight[(int)s->inventory[i]];
    }
    return w;
}

int total_weight(const struct game_state *s)
{
    int i, w = inv_weight(s);
    for (i = 0; i < MAX_JAR; i++) {
        if (s->jar[i] != OBJ_EMPTY && s->jar[i] >= 0)
            w += obj_weight[(int)s->jar[i]];
    }
    return w;
}

/* ------------------------------------------------------------------ */
/* Jar mutations                                                        */
/* ------------------------------------------------------------------ */

int jar_add(struct game_state *s, int8_t obj)
{
    int i;
    for (i = 0; i < MAX_JAR; i++) {
        if (s->jar[i] == OBJ_EMPTY) {
            s->jar[i] = obj;
            return TRUE;
        }
    }
    return FALSE;
}

int jar_remove(struct game_state *s, int8_t obj)
{
    int i, j;
    for (i = 0; i < MAX_JAR; i++) {
        if (s->jar[i] == obj) {
            for (j = i; j < MAX_JAR - 1; j++)
                s->jar[j] = s->jar[j + 1];
            s->jar[MAX_JAR - 1] = OBJ_EMPTY;
            return TRUE;
        }
    }
    return FALSE;
}

/* ------------------------------------------------------------------ */
/* Room lighting                                                        */
/* ------------------------------------------------------------------ */

int room_is_lit(const struct game_state *s, int room)
{
    int i;
    /* Check always-lit list */
    for (i = 0; light_rooms[i] != 0xFF; i++) {
        if (light_rooms[i] == (uint8_t)room)
            return TRUE;
    }
    if (obj_in_inv(s, OBJ_LAMP) || obj_in_room(s, room, OBJ_LAMP))
        return TRUE;
    return FALSE;
}

/* ------------------------------------------------------------------ */
/* Object lookup                                                        */
/* ------------------------------------------------------------------ */

int obj_lookup(const char *word, int8_t *obj_out)
{
    int i;
    for (i = 0; i < obj_name_table_size; i++) {
        if (dun_stricmp(obj_name_table[i].word, word) == 0) {
            *obj_out = obj_name_table[i].num;
            return TRUE;
        }
    }
    return FALSE;
}

/* ------------------------------------------------------------------ */
/* Printing                                                             */
/* ------------------------------------------------------------------ */

void room_print_objects(const struct game_state *s, int room)
{
    int i;
    int8_t obj;

    /* Mutable (takeable) objects in the room */
    for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
        obj = s->room_obj[room][i];
        if (obj == OBJ_EMPTY)
            break;
        if (obj >= 0 && obj < NUM_OBJS) {
            dun_println(obj_room_msg[(int)obj]);
        } else if (obj == OBJ_SPECIAL) {
            ; /* handled by caller */
        } else if (obj < 0) {
            int idx = -(int)obj;
            if (idx > 0 && idx < NUM_POBJS && pobj_room_msg[idx] != 0)
                dun_println(pobj_room_msg[idx]);
        }
    }

    /* Permanent silent objects */
    for (i = 0; i < 4; i++) {
        int8_t pobj = room_silent[room][i];
        int    idx;
        if (pobj == 0)
            break;
        idx = -(int)pobj;   /* pobj is negative; index = abs value */
        if (idx > 0 && idx < NUM_POBJS && pobj_room_msg[idx] != 0)
            dun_println(pobj_room_msg[idx]);
    }
}

int pobj_in_silent(int room, int8_t pobj)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (room_silent[room][i] == 0)
            break;
        if (room_silent[room][i] == pobj)
            return TRUE;
    }
    return FALSE;
}

int room_has_special(const struct game_state *s, int room)
{
    int i;
    for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
        if (s->room_obj[room][i] == OBJ_EMPTY)
            break;
        if (s->room_obj[room][i] == OBJ_SPECIAL)
            return TRUE;
    }
    return FALSE;
}

void room_obj_move_all(struct game_state *s, int src_room, int dest_room)
{
    int i;
    for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
        int8_t obj = s->room_obj[src_room][i];
        if (obj == OBJ_EMPTY)
            break;
        room_obj_add(s, dest_room, obj);
        s->room_obj[src_room][i] = OBJ_EMPTY;
    }
}

void inv_print(const struct game_state *s)
{
    int i, j;

    dun_println("You currently have:");
    for (i = 0; i < MAX_INV; i++) {
        int8_t obj = s->inventory[i];
        if (obj == OBJ_EMPTY)
            continue;
        if (obj >= 0 && obj < NUM_OBJS) {
            dun_println(obj_inv_msg[(int)obj]);
            /* If this is the jar, list jar contents */
            if (obj == OBJ_JAR) {
                int has_items = FALSE;
                for (j = 0; j < MAX_JAR; j++) {
                    if (s->jar[j] != OBJ_EMPTY) { has_items = TRUE; break; }
                }
                if (has_items) {
                    dun_println("The jar contains:");
                    for (j = 0; j < MAX_JAR; j++) {
                        int8_t jobj = s->jar[j];
                        if (jobj != OBJ_EMPTY && jobj >= 0 && jobj < NUM_OBJS) {
                            dun_print("     ");
                            dun_println(obj_inv_msg[(int)jobj]);
                        }
                    }
                }
            }
        }
    }
}
