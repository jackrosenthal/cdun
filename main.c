/*
 * dunnet.c - Dunnet text adventure, ported to portable C89
 * Original Emacs Lisp version by Ron Schnell <ronnie@driver-aces.com>
 * Copyright (C) 1992-1993, 2001-2026 Free Software Foundation, Inc.
 * License: GPL v3+
 *
 * Compile: make
 * cc65:    make dunnet.cc65 CC65TARGET=c64
 */

#include "dun_types.h"
#include "dun_str.h"
#include "dun_port.h"
#include "dun_state.h"
#include "dun_room.h"
#include "dun_parse.h"

int main(void)
{
    static struct game_state gs;
    char *buf;
    char **toks;
    int8_t last_room;

    dun_port_init();
    dun_state_init(&gs);

    dun_println("");

    last_room = -1;  /* sentinel: no room displayed yet */

    for (;;) {
        /* Describe room when entering a new one or after restore */
        if (gs.current_room != last_room || gs.redesc) {
            gs.redesc = FALSE;
            room_look(&gs, 0);
            last_room = gs.current_room;
        }

        dun_print(">");

        buf = dun_readline();
        if (!buf)
            break;

        dun_tolower_str(buf);
        toks = dun_tokenize(buf);
        if (!toks[0])
            continue;

        if (dun_parse(&gs, toks) == -1)
            dun_print("I don't understand that.\n");
    }

    return 0;
}
