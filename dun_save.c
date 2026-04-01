/*
 * dun_save.c - Save and restore game state
 *
 * Format: 4-byte magic "CDUN" + 1-byte version + raw game_state struct.
 * Not compatible with original Emacs save files (which are ROT13 Lisp).
 */

#include <stdio.h>
#include <string.h>
#include "dun_types.h"
#include "dun_state.h"
#include "dun_str.h"
#include "dun_save.h"

#define SAVE_MAGIC   "CDUN"
#define SAVE_VERSION 1

void verb_save(struct game_state *s, int8_t obj, char **toks)
{
    FILE *f;
    int ok;
    (void)obj;

    if (!toks[1]) {
        dun_println("You must supply a filename for the save.");
        return;
    }

    f = fopen(toks[1], "wb");
    if (!f) {
        dun_println("Error saving to file.");
        return;
    }

    ok = (fwrite(SAVE_MAGIC, 4, 1, f) == 1) &&
         (fputc(SAVE_VERSION, f) != EOF) &&
         (fwrite(s, sizeof(*s), 1, f) == 1);

    fclose(f);

    if (!ok) {
        dun_println("Error saving to file.");
    } else {
        dun_println("Done.");
    }
}

void verb_restore(struct game_state *s, int8_t obj, char **toks)
{
    FILE *f;
    static char magic[4];
    int ver;
    static struct game_state new_s;
    (void)obj;

    if (!toks[1]) {
        dun_println("You must supply a filename.");
        return;
    }

    f = fopen(toks[1], "rb");
    if (!f) {
        dun_println("Could not load restore file.");
        return;
    }

    ver = 0;
    if (fread(magic, 4, 1, f) != 1 ||
        memcmp(magic, SAVE_MAGIC, 4) != 0 ||
        (ver = fgetc(f)) == EOF ||
        ver != SAVE_VERSION ||
        fread(&new_s, sizeof(new_s), 1, f) != 1) {
        fclose(f);
        dun_println("Could not load restore file.");
        return;
    }

    fclose(f);
    *s = new_s;
    s->redesc = TRUE;   /* force room re-description in main loop */
    dun_println("Done.");
}
