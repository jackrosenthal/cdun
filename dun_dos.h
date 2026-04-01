#ifndef DUN_DOS_H
#define DUN_DOS_H

/*
 * dun_dos.h - DOS emulation interface for dunnet
 */

#include "dun_types.h"
#include "dun_state.h"

/* Entry point: boot the DOS PC interface (called from verb_power) */
void dun_dos_interface(struct game_state *s);

/* Boot failure: no floppy disk */
void dun_dos_no_disk(void);

#endif /* DUN_DOS_H */
