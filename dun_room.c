/*
 * dun_room.c - Room description and display
 */

#include "dun_types.h"
#include "dun_state.h"
#include "dun_data.h"
#include "dun_str.h"
#include "dun_obj.h"
#include "dun_room.h"
#include "dun_verbs.h"

void room_print_name(int room)
{
    dun_println(room_name[room]);
}

void room_describe(const struct game_state *s, int room)
{
    dun_println(room_full[room]);
    room_print_objects(s, room);
}

void room_look(struct game_state *s)
{
    int room = (int)(uint8_t)s->current_room;
    int lit  = room_is_lit(s, room);

    if (!lit) {
        dun_println("It is pitch dark.  You are likely to be eaten by a grue.");
        return;
    }

    room_print_name(room);

    /* In MODE_MOBY, skip long desc after first visit */
    if (s->gmode == MODE_MOBY && s->visited[room]) {
        room_print_objects(s, room);
    } else {
        room_describe(s, room);
    }

    /* Mark room as visited (track order for unix ls /rooms) */
    if (!s->visited[room]) {
        s->visited[room] = 1;
        s->visit_order[s->visit_count++] = (uint8_t)room;
    } else {
        s->visited[room] = 1;
    }

    /* Handle OBJ_SPECIAL in this room */
    if (room_has_special(s, room))
        special_object(s);

    /* Bus display */
    if (obj_in_room(s, room, (int8_t)POBJ_BUS) && s->inbus)
        dun_println("You are on the bus.");
}
