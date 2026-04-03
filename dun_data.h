#ifndef DUN_DATA_H
#define DUN_DATA_H

/*
 * dun_data.h - Declarations for all static (ROM-able) game data
 */

#include "dun_types.h"

/* ============================================================
 * Room definition
 * ============================================================ */
struct room_def {
    const char *name;                         /* short display name              */
    const char *full_desc;                    /* long description                */
    int8_t      exits[NUM_DIRS];              /* [dir] -> dest, ROOM_NONE, ROOM_SPECIAL */
    int8_t      silent[4];                    /* permanent pobjs; OBJ_EMPTY-terminated  */
    int8_t      init_objs[MAX_OBJS_PER_ROOM]; /* initial mutable objects; OBJ_EMPTY-term */
    int8_t      diggable;                     /* buried obj id, or OBJ_EMPTY    */
    uint8_t     always_lit;                   /* 1 = no lamp needed              */
};

extern const struct room_def rooms[NUM_ROOMS];

/* Derives the short hyphenated unix name for a room into buf.
 * Rule: lowercase; space and '/' become '-'; all other chars pass through. */
void room_short_name(int room, char *buf, int buflen);

/* ============================================================
 * Regular object definition (indices 0..NUM_OBJS-1)
 * ============================================================ */
struct obj_def {
    const char *stem;      /* short canonical name; "{stem}.o" is the unix filename */
    const char *inv_msg;   /* "A shovel"  (always explicit)                         */
    const char *room_msg;  /* NULL -> derive "There is {lowercase inv_msg} here."   */
    const char *phys_desc; /* NULL -> "I see nothing special about that."            */
    uint8_t     weight;
    uint8_t     pts;
};

extern const struct obj_def objs[NUM_OBJS];

/* Writes "{stem}.o" for object obj into buf. */
void obj_file_name(int obj, char *buf, int buflen);

/* ============================================================
 * Permanent object definition (index by abs(pobj_id), 1-based)
 * ============================================================ */
#define NUM_POBJS 33
struct pobj_def {
    const char *room_msg;  /* NULL = no room message                       */
    const char *exam_desc; /* NULL = "I see nothing special about that."   */
};

extern const struct pobj_def pobjs[NUM_POBJS];

/* ============================================================
 * Object name -> object number lookup table
 * ============================================================ */
struct obj_name_entry {
    const char *word;
    int8_t      num;   /* 0-27 regular, negative = permanent, OBJ_SPECIAL */
};
extern const struct obj_name_entry obj_name_table[];
extern const int obj_name_table_size;

/* Ignored words in verb parsing */
extern const char *ignore_words[];
extern const int ignore_words_size;

/* ============================================================
 * Endgame trivia questions
 * ============================================================ */
struct eg_question {
    const char *question;
    const char *answers[3]; /* up to 3 accepted answers, NULL terminated */
};
extern const struct eg_question endgame_questions[NUM_EG_QUESTIONS];

/* Sauna level descriptions */
extern const char *sauna_desc[5];

#endif /* DUN_DATA_H */
