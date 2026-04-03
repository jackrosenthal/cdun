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
    if (from_room > ROOM_GAMMA && from_room < ROOM_MUSEUM_LOBBY &&
        (dir == DIR_IN || dir == DIR_OUT)) {
        if (!obj_in_room(s, from_room, (int8_t)POBJ_BUS)) {
            dun_println("You can't go that way.");
            return -1;
        }
        if (dir == DIR_IN) {
            if (s->inbus) {
                dun_println("You are already in the bus!");
                return -1;
            }
            if (!obj_in_inv(s, OBJ_LICENSE)) {
                dun_println("You are not licensed for this type of vehicle.");
                return -1;
            }
            dun_println("You board the bus and get in the driver's seat.");
            s->nomail = TRUE;
            s->inbus = TRUE;
            return -2;
        }
        if (!s->inbus) {
            dun_println("You are already off the bus!");
            return -1;
        }
        dun_println("You hop off the bus.");
        s->inbus = FALSE;
        return -2;
    }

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
        /* The special north exit leads to the meadow once the key is upgraded. */
        if (dir == DIR_NORTH) {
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
            dun_println(
"As you board the train it immediately leaves the station.  It is a very\n"
"bumpy ride.  It is shaking from side to side, and up and down.  You\n"
"sit down in one of the chairs in order to be more comfortable.");
            dun_println(
"\nFinally the train comes to a sudden stop, and the doors open, and some\n"
"force throws you out.  The train speeds away.\n");
            return ROOM_MUSEUM_STATION;
        }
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
        return ROOM_MUSEUM_ENTRANCE;

    case ROOM_RECEPTION:
        if (s->sauna_level != 3)
            return ROOM_HEALTH_FRONT;
        dun_println(
"As you exit the building, you notice some flames coming out of one of the\n"
"windows.  Suddenly, the building explodes in a huge ball of fire.  The flames\n"
"engulf you, and you burn to death.");
        dun_die(s, "burning");
        return -1;

    case ROOM_RED:
        if (!obj_in_room(s, ROOM_RED, OBJ_TOWEL))
            return ROOM_LONG_NS;
        dun_println("You can't go that way.");
        return -1;

    case ROOM_CAVE_ENTRANCE:
        if (dir == DIR_IN || dir == DIR_SOUTH || dir == DIR_DOWN) {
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

    dest_raw = rooms[from].exits[dir];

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
    if (s->inbus) {
        if (dest < ROOM_POST_OFFICE || dest > ROOM_MUSEUM_ENTRANCE) {
            dun_println("The bus cannot go this way.");
            return FALSE;
        }
        dun_println("The bus lurches ahead and comes to a screeching halt.");
        room_obj_remove(s, from, (int8_t)POBJ_BUS);
        s->current_room = (int8_t)dest;
        room_obj_add(s, dest, (int8_t)POBJ_BUS);
    } else {
        s->current_room = (int8_t)dest;
    }
    s->lastdir = (int8_t)dir;

    /* Bear follows if it's been fed and is in the original room */
    if (s->bear_following) {
        room_obj_remove(s, from, (int8_t)POBJ_BEAR);
        room_obj_add(s, dest, (int8_t)POBJ_BEAR);
    }

    return TRUE;
}
