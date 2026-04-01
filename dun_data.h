#ifndef DUN_DATA_H
#define DUN_DATA_H

/*
 * dun_data.h - Declarations for all static (ROM-able) game data
 */

#include "dun_types.h"

/* Room descriptions and short names */
extern const char *room_full[NUM_ROOMS];
extern const char *room_name[NUM_ROOMS];

/* Short hyphenated names used by unix ls/cd (e.g. "dead-end") */
extern const char *room_short[NUM_ROOMS];

/* Dungeon map: [room][dir] -> dest room, ROOM_NONE, or ROOM_SPECIAL */
extern const int8_t dungeon_map[NUM_ROOMS][NUM_DIRS];

/* Which rooms are always lit (no lamp needed) */
extern const uint8_t light_rooms[];  /* terminated by 0xFF */

/* Regular object data (indices 0..NUM_OBJS-1) */
extern const char *obj_room_msg[NUM_OBJS];  /* "There is a X here." */
extern const char *obj_inv_msg[NUM_OBJS];   /* "A X"               */
extern const char *obj_phys_desc[NUM_OBJS]; /* examine text (may be NULL) */
extern const uint8_t obj_weight[NUM_OBJS];
extern const uint8_t obj_pts[NUM_OBJS];
extern const char *obj_file[NUM_OBJS];      /* unix filename "foo.o" */

/* Permanent object data (index by -(pobj_id), i.e. abs value) */
/* Index 0 unused; index 1 = POBJ_BOULDER, etc. up to 32 */
#define NUM_POBJS 33
extern const char *pobj_room_msg[NUM_POBJS];   /* room description (may be NULL) */
extern const char *pobj_exam_desc[NUM_POBJS];  /* examine description (may be NULL) */

/* Object name -> object number lookup table */
struct obj_name_entry {
    const char *word;
    int8_t      num;   /* 0-27 regular, negative = permanent, OBJ_SPECIAL */
};
extern const struct obj_name_entry obj_name_table[];
extern const int obj_name_table_size;

/* Ignored words in verb parsing */
extern const char *ignore_words[];
extern const int ignore_words_size;

/* Room silent objects (constant, never change) */
/* [room][slot], terminated by 0 (since all valid pobjs are negative) */
/* We store as int8_t: negative = pobj id, 0 = end of list */
extern const int8_t room_silent[NUM_ROOMS][4];

/* Initial room objects (copied to mutable g_room_obj at startup) */
/* Values: 0-27 regular obj, negative = pobj, OBJ_SPECIAL, OBJ_EMPTY=end */
extern const int8_t initial_room_obj[NUM_ROOMS][MAX_OBJS_PER_ROOM];

/* Diggable objects: for each room, what obj appears when you dig (-1=none) */
extern const int8_t diggable[NUM_ROOMS];

/* Endgame trivia questions */
struct eg_question {
    const char *question;
    const char *answers[3]; /* up to 3 accepted answers, NULL terminated */
};
extern const struct eg_question endgame_questions[NUM_EG_QUESTIONS];

/* Sauna level descriptions */
extern const char *sauna_desc[5];

#endif /* DUN_DATA_H */
