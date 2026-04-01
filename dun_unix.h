#ifndef DUN_UNIX_H
#define DUN_UNIX_H

/*
 * dun_unix.h - Unix emulation interface for dunnet
 */

#include "dun_types.h"
#include "dun_state.h"

/* Entry point: handle the "type" command at the computer terminal */
void dun_unix_interface(struct game_state *s);

#endif /* DUN_UNIX_H */
