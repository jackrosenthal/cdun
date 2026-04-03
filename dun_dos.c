/*
 * dun_dos.c - DOS emulation interface
 */

#include <string.h>
#include <ctype.h>
#include "dun_types.h"
#include "dun_port.h"
#include "dun_state.h"
#include "dun_str.h"
#include "dun_dos.h"

/* ------------------------------------------------------------------ */
/* Helpers                                                              */
/* ------------------------------------------------------------------ */

/* Tokenize on spaces only (colons must not split "b:", "c:", "a:") */
static char **dos_tokenize(char *buf)
{
    static char *toks[MAX_TOKENS + 1];
    int n = 0;
    char *p = buf;
    while (*p && n < MAX_TOKENS) {
        while (*p == ' ') p++;
        if (!*p) break;
        toks[n++] = p;
        while (*p && *p != ' ') p++;
        if (*p) {
            *p = '\0';
            p++;
        }
    }
    toks[n] = NULL;
    return toks;
}

/* Print string in uppercase */
static void print_upper(const char *s)
{
    while (*s) {
        dun_print_char((char)toupper((unsigned char)*s));
        s++;
    }
}


/* ------------------------------------------------------------------ */
/* Boot message                                                          */
/* ------------------------------------------------------------------ */

static void dos_boot_msg(void)
{
    DUN_SLEEP(3);
    dun_print("Current time is ");
    dun_println(dun_port_time());
    dun_print("Enter new time: ");
    dun_readline();
}

/* ------------------------------------------------------------------ */
/* DOS command handlers (return 1 to exit shell, 0 to continue)        */
/* ------------------------------------------------------------------ */

static int dos_cmd_dir(char **toks)
{
    DUN_SLEEP(1);
    /* dir with no arg or arg "\" shows full listing */
    if (!toks[1] || strcmp(toks[1], "\\") == 0) {
        dun_println("\n Volume in drive A is FOO\n Volume Serial Number is 1A16-08C9\n Directory of A:\\\n\nCOMMAND  COM\a247845 04-09-91\a02:00a\nFOO\a3TXT\a540 01-20-93\a01:01a\n\a52 file(s)\a347845 bytes\n\a9\a61065280 bytes free\n");
    } else {
        dun_println("\n Volume in drive A is FOO\n"
                    " Volume Serial Number is 1A16-08C9\n"
                    " Directory of A:\\\n\n"
                    "File not found");
    }
    return 0;
}

static int dos_cmd_type(const struct game_state *s, char **toks)
{
    DUN_SLEEP(2);
    if (!toks[1]) {
        dun_println("Must supply file name");
        return 0;
    }
    if (strcmp(toks[1], "foo.txt") == 0) {
        DUN_SLEEP(2);
        dun_print("\nThe combination is ");
        dun_print(s->combination);
        dun_println(".");
    } else if (strcmp(toks[1], "command.com") == 0) {
        dun_println("Cannot type binary files");
    } else {
        dun_print("File not found - ");
        print_upper(toks[1]);
        dun_print("\n");
    }
    return 0;
}

static int dos_cmd_exit(void)
{
    dun_println("\nYou power down the machine and step back.");
    return 1;  /* exit shell */
}

static int dos_cmd_spawn(void)
{
    DUN_SLEEP(1);
    dun_println("Cannot spawn subshell");
    return 0;
}

static int dos_cmd_invd(void)
{
    DUN_SLEEP(1);
    dun_println("Invalid drive specification");
    return 0;
}

/* ------------------------------------------------------------------ */
/* No-disk boot failure                                                 */
/* ------------------------------------------------------------------ */

void dun_dos_no_disk(void)
{
    DUN_SLEEP(3);
    dun_println("Boot sector not found");
}

/* ------------------------------------------------------------------ */
/* DOS shell loop                                                        */
/* ------------------------------------------------------------------ */

void dun_dos_interface(struct game_state *s)
{
    char *buf;
    char **toks;
    int done;
    const char *verb;

    dos_boot_msg();

    done = 0;
    while (!done) {
        dun_print("A> ");
        buf = dun_readline();
        if (!buf)
            break;
        dun_tolower_str(buf);
        toks = dos_tokenize(buf);
        if (!toks[0]) continue;

        verb = toks[0];

        if (strcmp(verb, "dir") == 0) {
            done = dos_cmd_dir(toks);
        } else if (strcmp(verb, "type") == 0) {
            done = dos_cmd_type(s, toks);
        } else if (strcmp(verb, "exit") == 0) {
            done = dos_cmd_exit();
        } else if (strcmp(verb, "command") == 0) {
            done = dos_cmd_spawn();
        } else if (strcmp(verb, "b:") == 0 ||
                   strcmp(verb, "c:") == 0) {
            done = dos_cmd_invd();
        } else if (strcmp(verb, "a:") == 0) {
            /* no-op */
        } else {
            DUN_SLEEP(1);
            dun_println("Bad command or file name");
        }
    }

    /* Match original batch loop cleanup newline */
    dun_print("\n");
}
