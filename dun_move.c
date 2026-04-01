/*
 * dun_move.c - Player movement
 */

#include "dun_types.h"
#include "dun_state.h"
#include "dun_data.h"
#include "dun_str.h"
#include "dun_obj.h"
#include "dun_room.h"
#include "dun_verbs.h"
#include "dun_move.h"

/* ------------------------------------------------------------------ */
/* Special move handler                                                 */
/* ------------------------------------------------------------------ */

int special_move(struct game_state *s, int from_room, int dir)
{
    switch (from_room) {

    case ROOM_BUILDING_FRONT:
        if (dir == DIR_IN) {
            if (obj_in_inv(s, OBJ_KEY))
                return ROOM_OLD_BUILDING;
            dun_println("You don't have a key that can open this door.");
            return -1;
        }
        break;

    case ROOM_BEAR_HANGOUT:
        if (obj_in_room(s, ROOM_BEAR_HANGOUT, (int8_t)POBJ_BEAR)) {
            dun_print(
"The bear is very annoyed that you would be so presumptuous as to try\n"
"and walk right by it.  He tells you so by tearing your head off.\n");
            dun_die(s, "a bear");
            return -1;
        }
        dun_println("You can't go that way.");
        return -1;

    case ROOM_OLD_BUILDING:
        /* Going east (meadow) requires key_level > 0 */
        if (dir == DIR_EAST) {
            if (obj_in_inv(s, OBJ_KEY) && s->key_level > 0)
                return ROOM_MEADOW;
            dun_println("You don't have a key that can open this door.");
            return -1;
        }
        break;

    case ROOM_NORTH_CAVE: {
        /* Combination lock to gamma */
        char *combo;
        char *p;
        dun_println("You must type a 3 digit combination code to enter this room.");
        dun_print("Enter it here: ");
        combo = dun_readline();
        if (!combo)
            combo = "";
        /* strip spaces */
        for (p = combo; *p == ' '; p++) ;
        if (dun_stricmp(p, s->combination) == 0)
            return ROOM_GAMMA;
        dun_println("Sorry, that combination is incorrect.");
        return -1;
    }

    case ROOM_VERMONT_STATION:
        if (dir == DIR_IN) {
            if (!s->inbus) {
                dun_println("You are already in the bus!");
                return -1;
            }
        }
        /* fall through for other directions */
        break;

    case ROOM_FIFTH_OAKTREE:
        if (!s->inbus) {
            dun_println("You fall down the cliff and land on your head.");
            dun_die(s, "a cliff");
            return -1;
        }
        dun_println("The bus flies off the cliff, and plunges to the bottom, where it explodes.");
        dun_die(s, "a bus accident");
        return -1;

    case ROOM_MAIN_MAPLE:
        if (!s->inbus) {
            dun_println("The gate will not open.");
            return -1;
        }
        dun_println("As the bus approaches, the gate opens and you drive through.");
        room_obj_remove(s, ROOM_MAIN_MAPLE, (int8_t)POBJ_BUS);
        room_obj_add(s, ROOM_MUSEUM_ENTRANCE, (int8_t)POBJ_BUS);
        return ROOM_MUSEUM_ENTRANCE;

    case ROOM_CAVE_ENTRANCE:
        if (dir == DIR_IN || dir == DIR_DOWN) {
            dun_println(
"As you enter the room you hear a rumbling noise.  You look back to see\n"
"huge rocks sliding down from the ceiling, and blocking your way out.\n");
            return ROOM_MISTY;
        }
        break;

    case ROOM_MAZE_BUTTON:
        if (dir == DIR_NW) {
            if (obj_in_room(s, ROOM_MAZE_BUTTON, OBJ_WEIGHT))
                return ROOM_MAZE;
            dun_println("You can't go that way.");
            return -1;
        }
        if (dir == DIR_UP) {
            if (obj_in_room(s, ROOM_MAZE_BUTTON, OBJ_WEIGHT)) {
                dun_println("You can't go that way.");
                return -1;
            }
            return ROOM_WEIGHT;
        }
        break;

    default:
        break;
    }

    dun_println("You can't go that way.");
    return -1;
}

/* ------------------------------------------------------------------ */
/* Main movement function                                               */
/* ------------------------------------------------------------------ */

int do_move(struct game_state *s, int dir)
{
    int from = (int)(uint8_t)s->current_room;
    int8_t dest_raw;
    int dest;

    /* Moving in dark = grue death */
    if (!room_is_lit(s, from)) {
        dun_print(
"You trip over a grue and fall into a pit and break every bone in your\n"
"body.");
        dun_die(s, "a grue");
        return FALSE;
    }

    if (dir < 0 || dir >= NUM_DIRS) {
        dun_println("You can't go that way.");
        return FALSE;
    }

    dest_raw = dungeon_map[from][dir];

    if (dest_raw == ROOM_NONE) {
        dun_println("You can't go that way.");
        return FALSE;
    }

    if (dest_raw == ROOM_SPECIAL) {
        dest = special_move(s, from, dir);
        if (dest == -1)
            return FALSE;
        if (dest == -2)
            return TRUE;
    } else {
        dest = (int)(uint8_t)dest_raw;
    }

    s->last_room    = s->current_room;
    s->current_room = (int8_t)dest;
    s->lastdir      = (int8_t)dir;

    /* Bear follows if it's been fed and is in the original room */
    if (s->bear_following) {
        room_obj_remove(s, from, (int8_t)POBJ_BEAR);
        room_obj_add(s, dest, (int8_t)POBJ_BEAR);
    }

    return TRUE;
}
