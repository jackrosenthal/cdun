/*
 * dun_state.c - Game state initialization
 */

#include <string.h>
#include "dun_types.h"
#include "dun_rng.h"
#include "dun_state.h"
#include "dun_data.h"
#include "dun_obj.h"

void dun_state_init(struct game_state *s)
{
    int i, j, combo;

    memset(s, 0, sizeof(*s));

    /* Copy mutable room objects from ROM table, stopping at OBJ_EMPTY.
     * This avoids treating zero-filled trailing storage as OBJ_SHOVEL
     * when MAX_OBJS_PER_ROOM is increased. */
    for (i = 0; i < NUM_ROOMS; i++) {
        for (j = 0; j < MAX_OBJS_PER_ROOM; j++)
            s->room_obj[i][j] = OBJ_EMPTY;
        for (j = 0; j < MAX_OBJS_PER_ROOM; j++) {
            if (rooms[i].init_objs[j] == OBJ_EMPTY)
                break;
            s->room_obj[i][j] = rooms[i].init_objs[j];
        }
    }

    /* Copy diggable table */
    for (i = 0; i < NUM_ROOMS; i++)
        s->diggable[i] = rooms[i].diggable;

    /* Empty inventory and jar */
    for (i = 0; i < MAX_INV; i++)
        s->inventory[i] = OBJ_EMPTY;
    for (i = 0; i < MAX_JAR; i++)
        s->jar[i] = OBJ_EMPTY;

    /* Player starts with lamp in inventory */
    s->inventory[0] = OBJ_LAMP;

    /* Starting room */
    s->current_room = ROOM_DEAD_END;
    s->last_room    = ROOM_DEAD_END;

    /* Unix mode defaults */
    s->dmode      = DMODE_DUNGEON;
    s->cdroom     = -10;
    s->ethernet   = TRUE;
    s->gottago    = TRUE;
    s->logged_in  = FALSE;
    s->uncompressed = FALSE;
    s->wizard     = FALSE;
    s->unix_verb_sent = 0;
    s->ftp_type   = FTPTYPE_ASCII;
    s->anon_ftp_pw[0] = '\0';
    /* Initial path matches cdroom=-10 */
    {
        const char *p = "/usr/toukmond";
        int i;
        for (i = 0; p[i] && i < MAX_CDPATH - 1; i++)
            s->cdpath[i] = p[i];
        s->cdpath[i] = '\0';
    }

    /* Display mode */
    s->gmode = MODE_MOBY;

    /* Room 27 (ROOM_HIDDEN) counts as visited at game start */
    s->visited[ROOM_HIDDEN] = 1;
    s->visit_count = 0;
    s->visit_order[s->visit_count++] = ROOM_HIDDEN;

    /* Random 3-digit combination (100-998) */
    combo = 100 + dun_rand_n(899);
    s->combination[0] = (char)('0' + combo / 100);
    s->combination[1] = (char)('0' + (combo / 10) % 10);
    s->combination[2] = (char)('0' + combo % 10);
    s->combination[3] = '\0';

    /* Egg placed in a random room 60-77 */
    s->egg_room = (uint8_t)(60 + dun_rand_n(18));
    room_obj_add(s, (int)s->egg_room, OBJ_EGG);
}
