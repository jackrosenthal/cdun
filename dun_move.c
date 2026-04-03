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
            dun_println("\r\232");
            return -1;
        }
        if (dir == DIR_IN) {
            if (s->inbus) {
                dun_println("\rmlready\rebus!");
                return -1;
            }
            if (!obj_in_inv(s, OBJ_LICENSE)) {
                dun_println("\r`not licensed for th\r\atype\r\036vehicle.");
                return -1;
            }
            dun_println("\r\030board\r+bus\r.get\redriver's seat.");
            s->nomail = TRUE;
            s->inbus = TRUE;
            return -2;
        }
        if (!s->inbus) {
            dun_println("\rmlready\r\nf\r+bus!");
            return -1;
        }
        dun_println("\r\030hop\r\nf\r+bus.");
        s->inbus = FALSE;
        return -2;
    }

    switch (from_room) {

    case ROOM_BUILDING_FRONT:
        if (dir == DIR_IN) {
            if (obj_in_inv(s, OBJ_KEY))
                return ROOM_OLD_BUILDING;
            dun_println("\r\030do\r*have\r\003key\rAcan open th\r\adoor.");
            return -1;
        }
        break;

    case ROOM_BEAR_HANGOUT:
        if (obj_in_room(s, ROOM_BEAR_HANGOUT, (int8_t)POBJ_BEAR)) {
            dun_print(
"\r\021 bear\r\032very\r\017noyed\rA\r\024 would be so presumptuous as\r\033try\n\r!walk right by it\r\rHe tells\r1so by tearing\rJhead\r\nf.\n");
            dun_die(s, 1);
            return -1;
        }
        dun_println("\r\232");
        return -1;

    case ROOM_OLD_BUILDING:
        /* The special north exit leads to the meadow once the key is upgraded. */
        if (dir == DIR_NORTH) {
            if (obj_in_inv(s, OBJ_KEY) && s->key_level > 0)
                return ROOM_MEADOW;
            dun_println("\r\030do\r*have\r\003key\rAcan open th\r\adoor.");
            return -1;
        }
        break;

    case ROOM_NORTH_CAVE: {
        /* Combination lock to gamma */
        char *combo;
        char *p;
        dun_println("\r\030must type\r\0033 digit combinati\r\025code\r\033enter th\r\a\r).");
        dun_print("Enter it\r0: ");
        combo = dun_readline();
        if (!combo)
            combo = "";
        /* strip spaces */
        for (p = combo; *p == ' '; p++) ;
        if (dun_stricmp(p, s->combination) == 0)
            return ROOM_GAMMA;
        dun_println("Sorry,\rAcombinati\r\025\r\aincorrect.");
        return -1;
    }

    case ROOM_VERMONT_STATION:
        if (dir == DIR_IN) {
            dun_println(
"As\r1board\r+tra\r\016it immediately leaves\r+station\r\rIt\r?very\nbumpy ride\r\rIt\r\032shaking from side\r\033side\rFup\r.down\r\r\r\004\nsit down\r one\rkchairs\r order\r\033be more comfortable.");
            dun_println(
"\nFinally\r+tra\r\016comes\r\033a sudden stop\rF\r\027doors open\rFsome\nforce throws\r1out\rB tra\r\016speeds away.\n");
            return ROOM_MUSEUM_STATION;
        }
        break;

    case ROOM_FIFTH_OAKTREE:
        if (!s->inbus) {
            dun_println("\r\030fall down\r+cliff\r.l\r!\r\025\r\024r head.");
            dun_die(s, 1);
            return -1;
        }
        dun_println("\r\021 bus flies\r\nf\r+cliff\rFplunges\rbbottom, w\r-it explodes.");
        dun_die(s, 1);
        return -1;

    case ROOM_MAIN_MAPLE:
        if (!s->inbus) {
            dun_println("\r\021 gate will\r( open.");
            return -1;
        }
        dun_println("As\r+bus approaches,\r+gate opens\r.\r\024 drive through.");
        return ROOM_MUSEUM_ENTRANCE;

    case ROOM_RECEPTION:
        if (s->sauna_level != 3)
            return ROOM_HEALTH_FRONT;
        dun_println(
"As\r1exit\r+building,\r1notice some flames coming out\r\036one\rY\nwindows\r\rSuddenly,\r+building explodes\rIhuge ball\r\036fire\rB flames\nengulf\r\037\rF\r\024 burn\r\033death.");
        dun_die(s, 1);
        return -1;

    case ROOM_RED:
        if (!obj_in_room(s, ROOM_RED, OBJ_TOWEL))
            return ROOM_LONG_NS;
        dun_println("\r\232");
        return -1;

    case ROOM_CAVE_ENTRANCE:
        if (dir == DIR_IN || dir == DIR_SOUTH || dir == DIR_DOWN) {
            dun_println(
"As\r1enter\r+\r)\r1hear\r\003rumbling\r\023ise\r\r\r\030look back\r\033see\nhuge rocks sliding down from\r+ceiling\rFblocking\rJway out.\n");
            return ROOM_MISTY;
        }
        break;

    case ROOM_MAZE_BUTTON:
        if (dir == DIR_NW) {
            if (obj_in_room(s, ROOM_MAZE_BUTTON, OBJ_WEIGHT))
                return ROOM_MAZE;
            dun_println("\r\232");
            return -1;
        }
        if (dir == DIR_UP) {
            if (obj_in_room(s, ROOM_MAZE_BUTTON, OBJ_WEIGHT)) {
                dun_println("\r\232");
                return -1;
            }
            return ROOM_WEIGHT;
        }
        break;

    default:
        break;
    }

    dun_println("\r\232");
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
"\r\030trip over\r\003grue\r.fall\r\013\r\006a pit\r.break every bone\r \r\024r\nbody.");
        dun_die(s, 1);
        return FALSE;
    }

    if (dir < 0 || dir >= NUM_DIRS) {
        dun_println("\r\232");
        return FALSE;
    }

    dest_raw = rooms[from].exits[dir];

    if (dest_raw == ROOM_NONE) {
        dun_println("\r\232");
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
            dun_println("\r\021 bus\r'not go th\r\away.");
            return FALSE;
        }
        dun_println("\r\021 bus lurches ahead\r.comes\r\033a screeching halt.");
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
