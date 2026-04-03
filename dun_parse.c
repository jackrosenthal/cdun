/*
 * dun_parse.c - Input parsing and verb dispatch
 */

#include <string.h>
#include "dun_types.h"
#include "dun_state.h"
#include "dun_data.h"
#include "dun_str.h"
#include "dun_obj.h"
#include "dun_room.h"
#include "dun_move.h"
#include "dun_verbs.h"
#include "dun_save.h"
#include "dun_parse.h"

/* ------------------------------------------------------------------ */
/* Direction mapping                                                    */
/* ------------------------------------------------------------------ */

static const struct { const char *word; int dir; } dir_table[] = {
    { "north",     DIR_NORTH },
    { "n",         DIR_NORTH },
    { "south",     DIR_SOUTH },
    { "s",         DIR_SOUTH },
    { "east",      DIR_EAST  },
    { "e",         DIR_EAST  },
    { "west",      DIR_WEST  },
    { "w",         DIR_WEST  },
    { "northeast", DIR_NE    },
    { "ne",        DIR_NE    },
    { "southeast", DIR_SE    },
    { "se",        DIR_SE    },
    { "northwest", DIR_NW    },
    { "nw",        DIR_NW    },
    { "southwest", DIR_SW    },
    { "sw",        DIR_SW    },
    { "up",        DIR_UP    },
    { "u",         DIR_UP    },
    { "down",      DIR_DOWN  },
    { "d",         DIR_DOWN  },
    { "in",        DIR_IN    },
    { "out",       DIR_OUT   },
    { NULL, -1 }
};

int parse_direction(const char *word)
{
    int i;
    for (i = 0; dir_table[i].word != NULL; i++) {
        if (dun_stricmp(dir_table[i].word, word) == 0)
            return dir_table[i].dir;
    }
    return -1;
}

/* ------------------------------------------------------------------ */
/* Verb handler type                                                    */
/* ------------------------------------------------------------------ */

typedef void (*verb_fn)(struct game_state *, int8_t, char **);

struct verb_entry {
    const char *word;
    verb_fn     fn;
    int         is_dir;   /* 1 = direction alias, fn is NULL */
    int         dir;
};

/* ------------------------------------------------------------------ */
/* Built-in verb handlers (trivial verbs handled here)                  */
/* ------------------------------------------------------------------ */

static void v_inventory(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    inv_print(s);
}

static void v_score(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    if (!s->endgame_active)
        dun_print_score_total(dun_reg_score(s), FALSE);
    else
        dun_print_score_total(dun_endgame_score(s), TRUE);
}

static void v_help(struct game_state *s, int8_t obj, char **toks)
{
    (void)s;
    (void)obj;
    (void)toks;
    dun_println("Welcome\r\033dunnet by R\r\025Schnell (ronnie@driver-aces.com - @RonnieSchnell).");
    dun_println("Here\r\032some useful\r\013formati\r\025(read c\r\tfully because\r\026re\r,one");
    dun_println("or more clues\r \r\031):");
    dun_println("- If\r1have\r\003key\rAcan open\r\003door,\r1do\r( need\r\033explicitly");
    dun_println("  open it\r\r\r\030may just use 'in' or walk\redirecti\r\025\r]door.");
    dun_newline();
    dun_println("- If\r1have\r\003lamp, it\r2lways lit.");
    dun_newline();
    dun_println("- \r\030will\r( get\r\017y points until\r1manage\r\033get treasures\r\033a certain");
    dun_println("  place\r\rSimply finding\r+treasures\r\032not good enough\rbmore");
    dun_println("  than one way\r\033get\r\003treasure\rbspecial place\r\rIt\r2lso");
    dun_println("  important\rA\r\027objects get\rbspecial place *unharmed*\r\"");
    dun_println("  *untarnished*\r\r\rW tell if\r1have successfully transported\r\026");
    dun_println(" \r_ by looking\r%\r\024r score, as it changes immediately\r\rNote\r3");
    dun_println(" \r\017\r_\r' become harmed even after\r1have received points for it.");
    dun_println("  If th\r\ahappens,\rJscore will decrease\rF\r\016many cases\r1can never");
    dun_println("  get credit for it again.");
    dun_newline();
#ifndef DUN_NO_SAVE
    dun_println("- \rW save\rJgame with\r+'save' comm\r\022\rFrestore it");
    dun_println("  with\r+'restore' comm\r\022.");
    dun_newline();
#endif
    dun_println("-\rV\r\035no limits \r\025lengths\r\036object names.");
    dun_newline();
    dun_println("- Directions\r\034:\rC,\r7,east,west,\r5east,\r7east,\r5west,");
    dun_println("\a9\a3\r7west,up,down,in,out.");
    dun_newline();
    dun_println("-\r&se\r' be abbreviated: n,s,e,w,ne,se,nw,sw,u,d,in,out.");
    dun_newline();
    dun_println("- If\r1go down\r\003hole\refloor without\r\017 aid such as\r\003ladder,");
    dun_println(" \r1probably wo\r*be able\r\033get back up\r+way\r1came, if\r%all.");
    dun_newline();
    dun_println("- To run th\r\agame\r batch mode (no Emacs window), use:");
    dun_println("\a2emacs -batch -l dunnet");
    dun_println("NOTE: Th\r\agame *should* be run\r batch mode!");
    dun_newline();
    dun_println("If\r1have questions or comments, please contact ronnie@driver-aces.com");
    dun_println("My home page\r\032http://www.driver-aces.com/ronnie.html");
}

static void v_quit(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    dun_die(s, 0);
}

static void v_long(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    s->gmode = MODE_LONG;
}

static void v_superb(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    s->gmode = MODE_SUPERB;
}

static void v_go(struct game_state *s, int8_t obj, char **toks)
{
    int dir;
    (void)obj;
    /* "go <direction>" */
    if (!toks[1]) {
        dun_println("I\r[underst\r!w\r-\r\024 want me\r\033go.");
        return;
    }
    dir = parse_direction(toks[1]);
    if (dir < 0) {
        dun_println("I\r[underst\r!w\r-\r\024 want me\r\033go.");
        return;
    }
    do_move(s, dir);
}

/* Direction aliases */
static void v_dir(struct game_state *s, int8_t obj, char **toks)
{
    /* Not used directly; directions are handled by the dir_table path */
    (void)s;
    (void)obj;
    (void)toks;
}

/* ------------------------------------------------------------------ */
/* Verb table                                                           */
/* ------------------------------------------------------------------ */

static const struct verb_entry verb_table[] = {
    /* word          fn              is_dir  dir */
    { "go",          v_go,           0,      0         },
    { "look",        verb_examine,   0,      0         },
    { "l",           verb_examine,   0,      0         },
    { "examine",     verb_examine,   0,      0         },
    { "x",           verb_examine,   0,      0         },
    { "describe",    verb_examine,   0,      0         },
    { "read",        verb_examine,   0,      0         },
    { "inventory",   v_inventory,    0,      0         },
    { "i",           v_inventory,    0,      0         },
    { "take",        verb_take,      0,      0         },
    { "get",         verb_take,      0,      0         },
    { "drop",        verb_drop,      0,      0         },
    { "throw",       verb_drop,      0,      0         },
    { "put",         verb_put,       0,      0         },
    { "insert",      verb_put,       0,      0         },
    { "eat",         verb_eat,       0,      0         },
    { "feed",        verb_feed,      0,      0         },
    { "dig",         verb_dig,       0,      0         },
    { "shake",       verb_shake,     0,      0         },
    { "wave",        verb_shake,     0,      0         },
    { "climb",       verb_climb,     0,      0         },
    { "break",       verb_break,     0,      0         },
    { "chop",        verb_break,     0,      0         },
    { "cut",         verb_break,     0,      0         },
    { "turn",        verb_turn,      0,      0         },
    { "press",       verb_press,     0,      0         },
    { "push",        verb_press,     0,      0         },
    { "switch",      verb_press,     0,      0         },
    { "flick",       verb_press,     0,      0         },
    { "type",        verb_type,      0,      0         },
    { "drive",       verb_drive,     0,      0         },
    { "swim",        verb_swim,      0,      0         },
    { "urinate",     verb_piss,      0,      0         },
    { "piss",        verb_piss,      0,      0         },
    { "flush",       verb_flush,     0,      0         },
    { "sleep",       verb_sleep,     0,      0         },
    { "lie",         verb_sleep,     0,      0         },
    { "reset",       verb_power,     0,      0         },
    { "answer",      verb_answer,    0,      0         },
    { "die",         verb_die,       0,      0         },
    { "board",       v_dir,          1,      DIR_IN    },
    { "enter",       v_dir,          1,      DIR_IN    },
    { "on",          v_dir,          1,      DIR_IN    },
    { "exit",        v_dir,          1,      DIR_OUT   },
    { "leave",       v_dir,          1,      DIR_OUT   },
    { "off",         v_dir,          1,      DIR_OUT   },
#ifndef DUN_NO_SAVE
    { "save",        verb_save,      0,      0         },
    { "restore",     verb_restore,   0,      0         },
#endif
    { "score",       v_score,        0,      0         },
    { "help",        v_help,         0,      0         },
    { "quit",        v_quit,         0,      0         },
    { "q",           v_quit,         0,      0         },
    { "long",        v_long,         0,      0         },
    { "verbose",     v_long,         0,      0         },
    { "superb",      v_superb,       0,      0         },
    { NULL,          NULL,           0,      0         }
};

/* ------------------------------------------------------------------ */
/* dun_parse                                                            */
/* ------------------------------------------------------------------ */

int dun_parse(struct game_state *s, char **toks)
{
    int i, j, dir;
    const char *verb;
    int8_t obj;
    /* filtered token array (ignore-words stripped) */
    static char *ftoks[MAX_TOKENS + 1];
    int fntoks = 0;

    /* Strip ignore words */
    for (i = 0; toks[i]; i++) {
        int ignore = FALSE;
        for (j = 0; j < ignore_words_size; j++) {
            if (dun_stricmp(toks[i], ignore_words[j]) == 0) {
                ignore = TRUE;
                break;
            }
        }
        if (!ignore)
            ftoks[fntoks++] = toks[i];
    }
    ftoks[fntoks] = NULL;

    if (!ftoks[0])
        return 0;

    verb = ftoks[0];

    /* Check direction words first */
    dir = parse_direction(verb);
    if (dir >= 0) {
        do_move(s, dir);
        return 0;
    }

    /* Look up verb in table */
    for (i = 0; verb_table[i].word != NULL; i++) {
        if (dun_stricmp(verb_table[i].word, verb) == 0) {
            if (verb_table[i].is_dir) {
                do_move(s, verb_table[i].dir);
            } else {
                /* Resolve object from second filtered token */
                obj = OBJ_EMPTY;
                if (ftoks[1]) {
                    obj_lookup(ftoks[1], &obj);
                }
                verb_table[i].fn(s, obj, ftoks);
            }
            return 0;
        }
    }

    return -1;
}
