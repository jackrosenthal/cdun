/*
 * dun_unix.c - Unix emulation interface
 */

#include <string.h>
#include <ctype.h>
#include "dun_types.h"
#include "dun_state.h"
#include "dun_data.h"
#include "dun_str.h"
#include "dun_obj.h"
#include "dun_verbs.h"
#include "dun_unix.h"

/* ------------------------------------------------------------------ */
/* Constants                                                            */
/* ------------------------------------------------------------------ */

/* Number of objects with unix filenames (matching original dun-objfiles) */
#define UNIX_OBJFILES_MAX 25

/* Unix verb indices */
#define UVERB_LS         0
#define UVERB_FTP        1
#define UVERB_ECHO       2
#define UVERB_EXIT       3
#define UVERB_CD         4
#define UVERB_PWD        5
#define UVERB_RLOGIN     6
#define UVERB_SSH        7
#define UVERB_UNCOMPRESS 8
#define UVERB_CAT        9
#define NUM_UNIX_VERBS   10

static const char *unix_verb_names[NUM_UNIX_VERBS] = {
    "ls", "ftp", "echo", "exit", "cd",
    "pwd", "rlogin", "ssh", "uncompress", "cat"
};

#define UVERB_SENT(s, i) ((s)->unix_verb_sent & (uint16_t)(1u << (i)))
#define UVERB_MARK_SENT(s, i) ((s)->unix_verb_sent |= (uint16_t)(1u << (i)))

/* ------------------------------------------------------------------ */
/* Forward declarations                                                 */
/* ------------------------------------------------------------------ */

static int ucmd_ls(struct game_state *s, char **toks);
static int ucmd_ftp(struct game_state *s, char **toks);
static int ucmd_echo(struct game_state *s, char **toks);
static int ucmd_exit(struct game_state *s, char **toks);
static int ucmd_cd(struct game_state *s, char **toks);
static int ucmd_pwd(struct game_state *s, char **toks);
static int ucmd_rlogin(struct game_state *s, char **toks);
static int ucmd_uncompress(struct game_state *s, char **toks);
static int ucmd_cat(struct game_state *s, char **toks);

typedef int (*ucmd_fn)(struct game_state *, char **);
static const ucmd_fn unix_verb_fns[NUM_UNIX_VERBS] = {
    ucmd_ls,         /* ls         */
    ucmd_ftp,        /* ftp        */
    ucmd_echo,       /* echo       */
    ucmd_exit,       /* exit       */
    ucmd_cd,         /* cd         */
    ucmd_pwd,        /* pwd        */
    ucmd_rlogin,     /* rlogin     */
    ucmd_rlogin,     /* ssh        */
    ucmd_uncompress, /* uncompress */
    ucmd_cat         /* cat        */
};

/* ------------------------------------------------------------------ */
/* Helpers                                                              */
/* ------------------------------------------------------------------ */

/* Print string in lowercase */
static void print_lower(const char *s)
{
    while (*s) {
        dun_print_char((char)tolower((unsigned char)*s));
        s++;
    }
}

/* Return unix filename for object (matching original dun-objfiles range) */
static const char *get_obj_unix_file(int obj)
{
    if (obj >= 0 && obj < UNIX_OBJFILES_MAX)
        return obj_file[obj];
    return "nil";
}

/* Copy path safely into s->cdpath */
static void set_cdpath(struct game_state *s, const char *path)
{
    int i;
    for (i = 0; path[i] && i < MAX_CDPATH - 1; i++)
        s->cdpath[i] = path[i];
    s->cdpath[i] = '\0';
}

/* ------------------------------------------------------------------ */
/* ls helpers                                                           */
/* ------------------------------------------------------------------ */

static void ls_root(void)
{
    dun_println("total 4\n"
                "drwxr-xr-x  3 root     staff           512 Jan 1 1970 .\n"
                "drwxr-xr-x  3 root     staff          2048 Jan 1 1970 ..\n"
                "drwxr-xr-x  3 root     staff          2048 Jan 1 1970 usr\n"
                "drwxr-xr-x  3 root     staff          2048 Jan 1 1970 rooms");
}

static void ls_usr(void)
{
    dun_println("total 4\n"
                "drwxr-xr-x  3 root     staff           512 Jan 1 1970 .\n"
                "drwxr-xr-x  3 root     staff          2048 Jan 1 1970 ..\n"
                "drwxr-xr-x  3 toukmond restricted      512 Jan 1 1970 toukmond");
}

static void ls_rooms(const struct game_state *s)
{
    int i;
    dun_println("total 16\n"
                "drwxr-xr-x  3 root     staff           512 Jan 1 1970 .\n"
                "drwxr-xr-x  3 root     staff          2048 Jan 1 1970 ..");
    /* Original prepends new rooms, so list is most-recent-first; match by reversing */
    for (i = (int)s->visit_count - 1; i >= 0; i--) {
        int r = (int)s->visit_order[i];
        dun_print("drwxr-xr-x  3 root     staff           512 Jan 1 1970 ");
        dun_println(room_short[r]);
    }
}

static void ls_room(const struct game_state *s, int cdroom)
{
    int i;
    int8_t obj;
    dun_println("total 4\n"
                "drwxr-xr-x  3 root     staff           512 Jan 1 1970 .\n"
                "drwxr-xr-x  3 root     staff          2048 Jan 1 1970 ..\n"
                "-rwxr-xr-x  3 root     staff          2048 Jan 1 1970 description");
    for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
        obj = s->room_obj[cdroom][i];
        if (obj == OBJ_EMPTY) break;
        if (obj >= 0 && obj != (int8_t)OBJ_SPECIAL) {
            dun_print("-rwxr-xr-x  1 toukmond restricted        0 Jan 1 1970 ");
            dun_println(get_obj_unix_file((int)obj));
        }
    }
}

static void ls_inven(const struct game_state *s)
{
    int i;
    int8_t obj;
    dun_print("total 467\n"
              "drwxr-xr-x  3 toukmond restricted      512 Jan 1 1970 .\n"
              "drwxr-xr-x  3 root     staff          2048 Jan 1 1970 ..");
    for (i = 0; i < NUM_UNIX_VERBS; i++) {
        if (!UVERB_SENT(s, i)) {
            dun_print("\n-rwxr-xr-x  1 toukmond restricted    10423 Jan 1 1970 ");
            dun_print(unix_verb_names[i]);
        }
    }
    dun_print("\n");
    if (!s->uncompressed) {
        dun_println("-rwxr-xr-x  1 toukmond restricted        0 Jan 1 1970 paper.o.Z");
    }
    for (i = 0; i < MAX_INV; i++) {
        obj = s->inventory[i];
        if (obj == OBJ_EMPTY) continue;
        dun_print("-rwxr-xr-x  1 toukmond restricted        0 Jan 1 1970 ");
        dun_println(get_obj_unix_file((int)obj));
    }
}

static void ls_noargs(const struct game_state *s)
{
    int cdroom = (int)(int8_t)s->cdroom;
    if (cdroom == -10)      ls_inven(s);
    else if (cdroom == -2)  ls_rooms(s);
    else if (cdroom == -3)  ls_root();
    else if (cdroom == -4)  ls_usr();
    else if (cdroom > 0)    ls_room(s, cdroom);
}

/* ------------------------------------------------------------------ */
/* cd helper                                                            */
/* ------------------------------------------------------------------ */

/* Process one path component, updating s->cdroom and s->cdpath.
 * Returns 0 on success, -1 on "no such directory". */
static int cd_one(struct game_state *s, const char *pe)
{
    int cdroom = (int)(int8_t)s->cdroom;
    int i;

    if (pe[0] == '\0' || strcmp(pe, ".") == 0)
        return 0;

    if (strcmp(pe, "/") == 0) {
        s->cdroom = (int8_t)-3;
        set_cdpath(s, "/");
        return 0;
    }

    if (strcmp(pe, "..") == 0) {
        if (cdroom > 0) {
            s->cdroom = (int8_t)-2;
            set_cdpath(s, "/rooms");
        } else if (cdroom == -2 || cdroom == -3 || cdroom == -4) {
            s->cdroom = (int8_t)-3;
            set_cdpath(s, "/");
        } else if (cdroom == -10) {
            s->cdroom = (int8_t)-4;
            set_cdpath(s, "/usr");
        }
        /* else: already at top, no-op */
        return 0;
    }

    if (cdroom == -4) {
        if (strcmp(pe, "toukmond") == 0) {
            s->cdroom = (int8_t)-10;
            set_cdpath(s, "/usr/toukmond");
            return 0;
        }
        return -1;
    }

    if (cdroom == -10 || cdroom > 0) {
        /* No subdirectories */
        return -1;
    }

    if (cdroom == -3) {
        if (strcmp(pe, "rooms") == 0) {
            s->cdroom = (int8_t)-2;
            set_cdpath(s, "/rooms");
            return 0;
        }
        if (strcmp(pe, "usr") == 0) {
            s->cdroom = (int8_t)-4;
            set_cdpath(s, "/usr");
            return 0;
        }
        return -1;
    }

    if (cdroom == -2) {
        for (i = 0; i < NUM_ROOMS; i++) {
            if (s->visited[i] && strcmp(room_short[i], pe) == 0) {
                s->cdroom = (int8_t)i;
                /* path set by caller via fix_rooms_path after do_cd */
                return 0;
            }
        }
        return -1;
    }

    return -1;
}

/* cd to a path string; return 0 on success, -1 on failure */
static int do_cd(struct game_state *s, const char *path)
{
    static char pathbuf[MAX_CDPATH];
    char *p, *start;
    int ok = 1;
    int i;

    for (i = 0; path[i] && i < MAX_CDPATH - 1; i++)
        pathbuf[i] = path[i];
    pathbuf[i] = '\0';

    p = pathbuf;

    /* Handle leading "/" (absolute path) */
    if (*p == '/') {
        if (cd_one(s, "/") != 0) { ok = 0; }
        while (*p == '/') p++;  /* skip multiple slashes */
    }

    /* Process remaining components split by "/" */
    while (*p && ok) {
        start = p;
        while (*p && *p != '/') p++;
        if (p > start) {
            char saved = *p;
            *p = '\0';
            if (cd_one(s, start) != 0) ok = 0;
            *p = saved;
        }
        if (*p == '/') {
            while (*p == '/') p++;
        } else {
            break;
        }
    }

    return ok ? 0 : -1;
}

/* Fix the path string when cdroom is a specific room (after do_cd) */
static void fix_rooms_path(struct game_state *s)
{
    int cdroom = (int)(int8_t)s->cdroom;
    if (cdroom > 0) {
        static char newpath[MAX_CDPATH];
        const char *sname = room_short[cdroom];
        int i = 0;
        const char *pre = "/rooms/";
        while (pre[i] && i < MAX_CDPATH - 1) {
            newpath[i] = pre[i];
            i++;
        }
        {
            int j = 0;
            while (sname[j] && i < MAX_CDPATH - 1)
                newpath[i++] = sname[j++];
        }
        newpath[i] = '\0';
        set_cdpath(s, newpath);
    }
}

/* ------------------------------------------------------------------ */
/* FTP sub-session                                                      */
/* ------------------------------------------------------------------ */

static void ftp_send(struct game_state *s, const char *args)
{
    int i;
    int counter;
    int foo;
    const char *ftpname;

    if (!args || args[0] == '\0') {
        dun_println("Usage: send <filename>");
        return;
    }

    /* Check if it's a unix verb name */
    for (i = 0; i < NUM_UNIX_VERBS; i++) {
        if (strcmp(unix_verb_names[i], args) == 0) {
            UVERB_MARK_SENT(s, i);
            ftpname = (s->ftp_type == FTPTYPE_BINARY) ? "binary" : "ascii";
            dun_print("Sending ");
            dun_print(ftpname);
            dun_print(" file for ");
            dun_println(args);
            dun_println("Transfer complete.");
            return;
        }
    }

    /* Check object files (original range: 0-24) */
    foo = FALSE;
    for (counter = 0; counter < UNIX_OBJFILES_MAX; counter++) {
        if (strcmp(args, obj_file[counter]) == 0) {
            if (!obj_in_inv(s, (int8_t)counter)) {
                dun_println("No such file.");
                foo = TRUE;
            } else {
                ftpname = (s->ftp_type == FTPTYPE_BINARY) ? "binary" : "ascii";
                dun_print("Sending ");
                dun_print(ftpname);
                dun_print(" file for ");
                print_lower(obj_inv_msg[counter]);
                dun_println(", (0 bytes)");
                if (s->ftp_type != FTPTYPE_BINARY) {
                    /* ASCII transfer: place protoplasm in receiving room */
                    if (!obj_in_room(s, ROOM_RECEIVING, (int8_t)POBJ_PROTOPLASM)) {
                        room_obj_add(s, ROOM_RECEIVING, (int8_t)POBJ_PROTOPLASM);
                    }
                } else {
                    /* Binary transfer: place actual object in receiving room */
                    room_obj_add(s, ROOM_RECEIVING, (int8_t)counter);
                }
                inv_remove(s, (int8_t)counter);
                dun_println("Transfer complete.");
                foo = TRUE;
            }
            break;
        }
    }

    if (!foo) {
        dun_println("No such file.");
    }
}

static void ftp_shell(struct game_state *s)
{
    char *buf;
    char **toks;
    int done;

    done = 0;
    while (!done) {
        dun_print("ftp> ");
        buf = dun_readline();
        if (!buf)
            break;
        dun_tolower_str(buf);
        toks = dun_tokenize(buf);
        if (!toks[0]) continue;

        if (strcmp(toks[0], "quit") == 0) {
            done = 1;
        } else if (strcmp(toks[0], "binary") == 0 ||
                   strcmp(toks[0], "bin") == 0) {
            s->ftp_type = FTPTYPE_BINARY;
            dun_println("Type set to binary.");
        } else if (strcmp(toks[0], "ascii") == 0) {
            s->ftp_type = FTPTYPE_ASCII;
            dun_println("Type set to ascii.");
        } else if (strcmp(toks[0], "type") == 0) {
            if (!toks[1]) {
                dun_println("Usage: type [binary | ascii]");
            } else if (strcmp(toks[1], "binary") == 0) {
                s->ftp_type = FTPTYPE_BINARY;
                dun_println("Type set to binary.");
            } else if (strcmp(toks[1], "ascii") == 0) {
                s->ftp_type = FTPTYPE_ASCII;
                dun_println("Type set to ascii.");
            } else {
                dun_println("Unknown type.");
            }
        } else if (strcmp(toks[0], "send") == 0 ||
                   strcmp(toks[0], "put") == 0) {
            ftp_send(s, toks[1]);
        } else if (strcmp(toks[0], "help") == 0) {
            dun_println("Possible commands are:\n"
                        "send    quit    type   ascii  binary   help");
        } else {
            dun_println("No such command.  Try help.");
        }
    }

    /* Reset type to ascii on exit */
    s->ftp_type = FTPTYPE_ASCII;
}

/* ------------------------------------------------------------------ */
/* Unix verb implementations                                            */
/* ------------------------------------------------------------------ */

static int ucmd_ls(struct game_state *s, char **toks)
{
    int8_t  saved_cdroom;
    static char saved_cdpath[MAX_CDPATH];

    if (toks[1]) {
        /* ls <dir>: temporarily cd there, list, restore */
        saved_cdroom = s->cdroom;
        {
            int i;
            for (i = 0; i < MAX_CDPATH; i++)
                saved_cdpath[i] = s->cdpath[i];
        }
        if (do_cd(s, toks[1]) == 0) {
            fix_rooms_path(s);
            ls_noargs(s);
        }
        s->cdroom = saved_cdroom;
        {
            int i;
            for (i = 0; i < MAX_CDPATH; i++)
                s->cdpath[i] = saved_cdpath[i];
        }
    } else {
        ls_noargs(s);
    }
    return 0;
}

static int ucmd_ftp(struct game_state *s, char **toks)
{
    char *line;
    int is_anon;

    if (!toks[1]) {
        dun_println("ftp: hostname required on command line.");
        return 0;
    }

    if (strcmp(toks[1], "gamma") != 0) {
        if (strcmp(toks[1], "endgame") == 0) {
            dun_println("ftp: connection to endgame not allowed");
        } else {
            dun_println("ftp: Unknown host.");
        }
        return 0;
    }

    /* gamma */
    if (!s->ethernet) {
        dun_println("ftp: host not responding.");
        return 0;
    }

    dun_println("Connected to gamma. FTP ver 0.9 00:00:00 01/01/70");
    dun_print("Username: ");
    line = dun_readline();
    if (!line)
        line = "";

    if (strcmp(line, "toukmond") == 0) {
        dun_println("toukmond ftp access not allowed.");
        return 0;
    }

    is_anon = (strcmp(line, "anonymous") == 0);
    if (!is_anon) {
        dun_print("Password required for ");
        dun_println(line);
        dun_print("Password: ");
        dun_readline();
        dun_println("Login failed.");
        return 0;
    }

    /* anonymous login */
    dun_println("Guest login okay, send your user ident as password.");
    dun_print("Password: ");
    line = dun_readline();
    if (!line || line[0] == '\0') {
        dun_println("Password is required.");
        return 0;
    }

    dun_println("Guest login okay, user access restrictions apply.");
    ftp_shell(s);
    return 0;
}

static int ucmd_echo(struct game_state *s, char **toks)
{
    static const char *restricted[] = {
        "dun-room-objects", "dungeon-map", "dun-rooms",
        "dun-room-silents", "dun-combination", NULL
    };
    int i, j, nomore;
    (void)s;

    nomore = 0;
    for (i = 1; toks[i] && !nomore; i++) {
        const char *x = toks[i];
        if (x[0] != '$') {
            dun_print(x);
            dun_print(" ");
        } else {
            const char *var = x + 1;
            int is_restricted = 0;
            for (j = 0; restricted[j] != NULL; j++) {
                if (strcmp(restricted[j], var) == 0) {
                    is_restricted = 1;
                    break;
                }
            }
            if (is_restricted) {
                dun_print(var);
                dun_print(": Permission denied");
                nomore = 1;
            } else {
                dun_print(" ");
            }
        }
    }
    dun_print("\n");
    return 0;
}

static int ucmd_exit(struct game_state *s, char **toks)
{
    (void)s;
    (void)toks;
    dun_println("\nYou step back from the console.");
    return 1;  /* signal shell exit */
}

static int ucmd_cd(struct game_state *s, char **toks)
{
    int result;

    if (!toks[1]) {
        dun_println("Usage: cd <path>");
        return 0;
    }

    result = do_cd(s, toks[1]);
    if (result != 0) {
        dun_println("No such directory.");
    } else {
        fix_rooms_path(s);
    }
    return 0;
}

static int ucmd_pwd(struct game_state *s, char **toks)
{
    (void)toks;
    dun_println(s->cdpath);
    return 0;
}

static int ucmd_rlogin(struct game_state *s, char **toks)
{
    char *p;
    int i;

    if (!toks[1]) {
        dun_println("Usage: rlogin <hostname>");
        return 0;
    }

    if (strcmp(toks[1], "endgame") == 0) {
        /* Endgame rlogin */
        if (dun_reg_score(s) != 90) {
            dun_println("You have not achieved enough points to connect to endgame.");
            return 0;
        }
        dun_println("\nWelcome to the endgame.  You are a truly noble adventurer.");
        s->current_room = (int8_t)ROOM_TREASURE;
        s->endgame_active = TRUE;
        /* Place bill in endgame treasure room */
        room_obj_add(s, ROOM_ENDGAME_TREAS, (int8_t)OBJ_BILL);
        dun_println("\nYou step back from the console.");
        return 1;  /* exit unix shell */
    }

    if (strcmp(toks[1], "gamma") != 0) {
        if (strcmp(toks[1], "pokey") == 0) {
            dun_println("Can't rlogin back to localhost");
        } else {
            dun_println("No such host.");
        }
        return 0;
    }

    /* rlogin gamma */
    if (!s->ethernet) {
        dun_println("Host not responding.");
        return 0;
    }

    dun_print("Password: ");
    p = dun_readline();
    if (!p)
        p = "";

    if (strcmp(p, "worms") != 0) {
        dun_println("\nlogin incorrect");
        return 0;
    }

    dun_print("\nYou begin to feel strange for a moment, and you lose your items.");

    /* Move all inventory to computer room */
    for (i = 0; i < MAX_INV; i++) {
        int8_t obj = s->inventory[i];
        if (obj != OBJ_EMPTY) {
            room_obj_add(s, ROOM_COMPUTER, obj);
            s->inventory[i] = OBJ_EMPTY;
        }
    }

    s->current_room = (int8_t)ROOM_RECEIVING;
    dun_println("\nYou step back from the console.");
    return 1;  /* exit unix shell */
}

static int ucmd_uncompress(struct game_state *s, char **toks)
{
    const char *args;

    if (!toks[1]) {
        dun_println("Usage: uncompress <filename>");
        return 0;
    }
    args = toks[1];

    if (s->uncompressed ||
        (strcmp(args, "paper.o") != 0 && strcmp(args, "paper.o.z") != 0)) {
        dun_println("Uncompress command failed.");
        return 0;
    }

    s->uncompressed = TRUE;
    inv_add(s, (int8_t)OBJ_PAPER);
    return 0;
}

static int ucmd_cat(struct game_state *s, char **toks)
{
    const char *args;
    const char *doto;
    int8_t obj;
    int cdroom;
    int i;
    char name[64];
    int namelen;

    if (!toks[1]) {
        dun_println("Usage: cat <ascii-file-name>");
        return 0;
    }
    args = toks[1];

    if (strchr(args, '/') != NULL) {
        dun_println("cat: only files in current directory allowed.");
        return 0;
    }

    cdroom = (int)(int8_t)s->cdroom;

    if (cdroom > 0 && strcmp(args, "description") == 0) {
        dun_println(room_full[cdroom]);
        return 0;
    }

    /* Check for .o extension */
    doto = strstr(args, ".o");
    if (doto != NULL) {
        namelen = (int)(doto - args);
        if (namelen >= (int)sizeof(name)) namelen = (int)sizeof(name) - 1;
        strncpy(name, args, (unsigned)namelen);
        name[namelen] = '\0';

        if (obj_lookup(name, &obj)) {
            int found_in_list = FALSE;
            if (cdroom == -10) {
                found_in_list = obj_in_inv(s, obj);
            } else if (cdroom > 0) {
                found_in_list = obj_in_room(s, cdroom, obj);
            }
            if (found_in_list) {
                dun_println("Ascii files only.");
            } else {
                dun_println("File not found.");
            }
        } else {
            dun_println("File not found.");
        }
        return 0;
    }

    /* Check unix verb names (non-sent only, matching original assq behavior) */
    for (i = 0; i < NUM_UNIX_VERBS; i++) {
        if (!UVERB_SENT(s, i) && strcmp(unix_verb_names[i], args) == 0) {
            dun_println("Ascii files only.");
            return 0;
        }
    }

    dun_println("File not found.");
    return 0;
}

/* ------------------------------------------------------------------ */
/* Variable assignment (wizard feature)                                 */
/* ------------------------------------------------------------------ */

static void do_assign(struct game_state *s, const char *line)
{
    char *p;

    if (!s->wizard) {
        dun_print("Enter wizard password: ");
        p = dun_readline();
        if (!p)
            p = "";
        if (strcmp(p, "moby") != 0) {
            dun_println("Incorrect.");
            return;
        }
        s->wizard = TRUE;
    }
    /* In wizard mode: silently succeed (cannot eval Lisp in C) */
    (void)line;
}

/* ------------------------------------------------------------------ */
/* Login                                                                */
/* ------------------------------------------------------------------ */

static void dun_login(struct game_state *s)
{
    int tries = 4;
    char *line;
    int is_toukmond;

    while (!s->logged_in && --tries > 0) {
        dun_print("\n\nUNIX System V, Release 2.2 (pokey)\n\nlogin: ");
        line = dun_readline();
        is_toukmond = (line != NULL && strcmp(line, "toukmond") == 0);
        dun_print("password: ");
        line = dun_readline();

        if (!is_toukmond || !line || strcmp(line, "robert") != 0) {
            dun_println("login incorrect");
        } else {
            s->logged_in = TRUE;
            dun_println("\nWelcome to Unix\n\n"
                "Please clean up your directories.  The filesystem is getting full.\n"
                "Our tcp/ip link to gamma is a little flaky, but seems to work.\n"
                "The current version of ftp can only send files from your home\n"
                "directory, and deletes them after they are sent!  Be careful.\n\n"
                "Note: Restricted bourne shell in use.");
        }
    }
}

/* ------------------------------------------------------------------ */
/* Unix shell loop                                                       */
/* ------------------------------------------------------------------ */

static void unix_shell(struct game_state *s)
{
    char *buf;
    char **toks;
    int i, found, result;
    const char *verb;

    for (;;) {
        dun_print("$ ");
        buf = dun_readline();
        if (!buf)
            break;
        dun_tolower_str(buf);
        toks = dun_tokenize(buf);
        if (!toks[0]) continue;

        verb = toks[0];

        /* Look up verb in unix verb table (skip sent verbs) */
        found = FALSE;
        result = 0;
        for (i = 0; i < NUM_UNIX_VERBS; i++) {
            if (!UVERB_SENT(s, i) && strcmp(unix_verb_names[i], verb) == 0) {
                result = unix_verb_fns[i](s, toks);
                found = TRUE;
                break;
            }
        }

        if (result != 0) break;  /* exit signal from command */

        if (!found) {
            /* Check if line contains '=' (variable assignment) */
            if (strchr(buf, '=') != NULL) {
                do_assign(s, buf);
            } else {
                dun_print(verb);
                dun_println(": not found.");
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/* Entry point                                                           */
/* ------------------------------------------------------------------ */

void dun_unix_interface(struct game_state *s)
{
    if (!s->logged_in) {
        dun_login(s);
        if (!s->logged_in)
            return;
    }
    unix_shell(s);
}
