#ifndef DUN_PORT_H
#define DUN_PORT_H

/*
 * dun_port.h - Platform-specific initialization interface
 *
 * Each port implements dun_port_init() in its own ports/<platform>/
 * directory.  It is called once at startup before the game loop.
 */

/* Seed the RNG and perform any other one-time platform setup. */
void dun_port_init(void);

/* Return the current time as "HH:MM:SS" for the DOS clock display. */
const char *dun_port_time(void);

#endif /* DUN_PORT_H */
