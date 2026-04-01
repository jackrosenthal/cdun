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
    /* Score display is shared with dun_die; delegate to dun_score_print */
    char buf[8];
    int i, n, total;
    (void)obj;
    (void)toks;
    if (!s->endgame_active) {
        total = dun_reg_score(s);
        dun_print("You have scored ");
    } else {
        total = dun_endgame_score(s);
        dun_print("You have scored ");
    }
    /* print integer portably */
    i = 0; n = total;
    if (n == 0) { buf[i++] = '0'; }
    else {
        while (n > 0) { buf[i++] = (char)('0' + n % 10); n /= 10; }
        { int a = 0, b = i-1;
          while (a < b) { char t=buf[a];buf[a]=buf[b];buf[b]=t; a++;b--; } }
    }
    buf[i] = '\0';
    dun_print(buf);
    if (!s->endgame_active) {
        dun_println(" out of a possible 90 points.");
    } else {
        dun_println(" endgame points out of a possible 110.");
        if (total == 110)
            dun_println("\nCongratulations.  You have won.  The wizard password is 'moby'");
    }
}

static void v_help(struct game_state *s, int8_t obj, char **toks)
{
    (void)s;
    (void)obj;
    (void)toks;
    dun_println("Welcome to dunnet by Ron Schnell"
                " (ronnie@driver-aces.com - @RonnieSchnell).");
    dun_println("Here is some useful information (read carefully because"
                " there are one");
    dun_println("or more clues in here):");
    dun_println("- If you have a key that can open a door, you do not need"
                " to explicitly");
    dun_println("  open it.  You may just use 'in' or walk in the direction"
                " of the door.");
    dun_newline();
    dun_println("- If you have a lamp, it is always lit.");
    dun_newline();
    dun_println("- You will not get any points until you manage to get"
                " treasures to a certain");
    dun_println("  place.  Simply finding the treasures is not good enough."
                "  There is more");
    dun_println("  than one way to get a treasure to the special place.  It"
                " is also");
    dun_println("  important that the objects get to the special place"
                " *unharmed* and");
    dun_println("  *untarnished*.  You can tell if you have successfully"
                " transported the");
    dun_println("  object by looking at your score, as it changes"
                " immediately.  Note that");
    dun_println("  an object can become harmed even after you have received"
                " points for it.");
    dun_println("  If this happens, your score will decrease, and in many"
                " cases you can never");
    dun_println("  get credit for it again.");
    dun_newline();
#ifndef DUN_NO_SAVE
    dun_println("- You can save your game with the 'save' command, and"
                " restore it");
    dun_println("  with the 'restore' command.");
    dun_newline();
#endif
    dun_println("- There are no limits on lengths of object names.");
    dun_newline();
    dun_println("- Directions are: north,south,east,west,northeast,"
                "southeast,northwest,");
    dun_println("                  southwest,up,down,in,out.");
    dun_newline();
    dun_println("- These can be abbreviated: n,s,e,w,ne,se,nw,sw,u,d,"
                "in,out.");
    dun_newline();
    dun_println("- If you go down a hole in the floor without an aid such"
                " as a ladder,");
    dun_println("  you probably won't be able to get back up the way you"
                " came, if at all.");
    dun_newline();
    dun_println("- To run this game in batch mode (no Emacs window), use:");
    dun_println("     emacs -batch -l dunnet");
    dun_println("NOTE: This game *should* be run in batch mode!");
    dun_newline();
    dun_println("If you have questions or comments, please contact"
                " ronnie@driver-aces.com");
    dun_println("My home page is http://www.driver-aces.com/ronnie.html");
}

static void v_quit(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    dun_die(s, NULL);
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
        dun_println("I don't understand where you want me to go.");
        return;
    }
    dir = parse_direction(toks[1]);
    if (dir < 0) {
        dun_println("I don't understand where you want me to go.");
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
