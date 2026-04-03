#ifndef DUN_STATE_H
#define DUN_STATE_H

/*
 * dun_state.h - Mutable game state struct and initialization
 */

#include "dun_types.h"

struct game_state {
    /* --- Location --- */
    int8_t   current_room;      /* room player is in */
    int8_t   last_room;         /* previous room (for "back") */
    int8_t   lastdir;           /* last direction index moved (0=north ...) */

    /* --- Object placement (mutable copy of initial_room_obj) --- */
    int8_t   room_obj[NUM_ROOMS][MAX_OBJS_PER_ROOM];

    /* --- Player inventory --- */
    int8_t   inventory[MAX_INV];

    /* --- Jar contents --- */
    int8_t   jar[MAX_JAR];

    /* --- Per-room diggable state (mutable copy; set to -1 once dug) --- */
    int8_t   diggable[NUM_ROOMS];

    /* --- Visited rooms (1=visited, 0=not) --- */
    uint8_t  visited[NUM_ROOMS];
    uint8_t  visit_count;               /* number of rooms ever first-visited */
    uint8_t  visit_order[NUM_ROOMS];    /* room indices in order of first visit */

    /* --- Sauna --- */
    uint8_t  sauna_level;       /* 0-4 */

    /* --- Bear --- */
    uint8_t  bear_fed;          /* 1 if bear has been fed */
    uint8_t  bear_following;    /* 1 if bear follows player */

    /* --- Combination lock for gamma room (3-digit string) --- */
    char     combination[4];    /* e.g. "472" */

    /* --- Egg --- */
    uint8_t  egg_room;          /* room where egg was placed (random, 60-77) */

    /* --- Endgame state --- */
    uint8_t  endgame_active;    /* 1 once endgame triggered */
    uint8_t  correct_answer;    /* 1 if waiting for endgame answer */
    uint8_t  eg_question_idx;   /* index into endgame_questions[] being asked */
    uint32_t eg_asked;          /* bitmask: which questions have been asked */

    /* --- Unix / DOS emulation --- */
    uint8_t  dmode;             /* DMODE_DUNGEON / DMODE_UNIX / DMODE_DOS */
    int8_t   cdroom;            /* cwd room in unix mode (-10=/usr/toukmond) */
    char     cdpath[MAX_CDPATH];/* current unix directory path */
    uint8_t  ethernet;          /* 1 if ethernet is up */
    uint8_t  gottago;           /* 1 if player needs the bathroom */
    uint8_t  cpu_in_computer;   /* 1 if CPU board inserted in computer */
    uint8_t  floppy_in_pc;      /* 1 if floppy inserted in PC */
    uint8_t  ftp_type;          /* FTPTYPE_ASCII or FTPTYPE_BINARY */
    uint8_t  nomail;            /* 1 if mail chute has been used (boarded bus) */
    uint8_t  inbus;             /* 1 if player is on the bus */
    uint8_t  key_level;         /* 0-2: how many doors the key has unlocked */
    uint8_t  logged_in;         /* 1 if logged into unix */
    uint8_t  uncompressed;      /* 1 if paper.o.Z has been uncompressed */
    uint8_t  wizard;            /* 1 if wizard mode enabled */
    char     anon_ftp_pw[16];   /* password supplied for anonymous ftp */
    uint16_t unix_verb_sent;    /* bitmask: which unix verbs have been ftp-sent */

    /* --- World state flags --- */
    uint8_t  hole;              /* 1 if hole exists at Fourth/Vermont */
    uint8_t  black;             /* 1 if black-light switch is on (marine area) */

    /* --- Display mode --- */
    uint8_t  gmode;             /* MODE_MOBY / MODE_LONG / MODE_SUPERB */

    /* --- Restore signal: set by verb_restore to force room re-description --- */
    uint8_t  redesc;
};

/* Initialize *s to new-game defaults */
void dun_state_init(struct game_state *s);

#endif /* DUN_STATE_H */
