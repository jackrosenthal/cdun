/*
 * dun_wizard.c - Wizard-mode assignment support
 */

#include <string.h>
#include <ctype.h>
#include "dun_types.h"
#include "dun_state.h"
#include "dun_str.h"
#include "dun_wizard.h"

enum wizard_value_type {
    WIZVAL_INT,
    WIZVAL_BOOL,
    WIZVAL_STRING,
    WIZVAL_SYMBOL,
    WIZVAL_INT_LIST
};

struct wizard_value {
    enum wizard_value_type type;
    int int_value;
    int bool_value;
    char text[INPUT_BUF];
    int list_len;
    int list[NUM_ROOMS];
};

static void skip_spaces(const char **p)
{
    while (**p && isspace((unsigned char)**p))
        (*p)++;
}

static int parse_int_token(const char **p, int *out)
{
    const char *start = *p;
    int sign = 1;
    int value = 0;

    if (**p == '-') {
        sign = -1;
        (*p)++;
    }
    if (!isdigit((unsigned char)**p)) {
        *p = start;
        return FALSE;
    }
    while (isdigit((unsigned char)**p)) {
        value = (value * 10) + (**p - '0');
        (*p)++;
    }
    *out = sign * value;
    return TRUE;
}

static int parse_symbol_token(const char **p, char *out, int out_sz)
{
    int n = 0;

    while (**p &&
           !isspace((unsigned char)**p) &&
           **p != '(' &&
           **p != ')') {
        if (n + 1 >= out_sz)
            return FALSE;
        out[n++] = **p;
        (*p)++;
    }
    if (n == 0)
        return FALSE;
    out[n] = '\0';
    return TRUE;
}

static int parse_wizard_value(const char *text, struct wizard_value *out)
{
    const char *p = text;
    char sym[INPUT_BUF];

    skip_spaces(&p);
    if (*p == '\0')
        return FALSE;

    if (*p == '"') {
        int n = 0;

        p++;
        while (*p && *p != '"') {
            if (n + 1 >= INPUT_BUF)
                return FALSE;
            out->text[n++] = *p++;
        }
        if (*p != '"')
            return FALSE;
        p++;
        skip_spaces(&p);
        if (*p != '\0')
            return FALSE;
        out->text[n] = '\0';
        out->type = WIZVAL_STRING;
        return TRUE;
    }

    if (*p == '\'') {
        p++;
        skip_spaces(&p);
        if (*p == '(') {
            out->list_len = 0;
            p++;
            for (;;) {
                skip_spaces(&p);
                if (*p == ')') {
                    p++;
                    break;
                }
                if (out->list_len >= NUM_ROOMS)
                    return FALSE;
                if (!parse_int_token(&p, &out->list[out->list_len]))
                    return FALSE;
                out->list_len++;
                skip_spaces(&p);
            }
            skip_spaces(&p);
            if (*p != '\0')
                return FALSE;
            out->type = WIZVAL_INT_LIST;
            return TRUE;
        }
        if (!parse_symbol_token(&p, out->text, sizeof(out->text)))
            return FALSE;
        skip_spaces(&p);
        if (*p != '\0')
            return FALSE;
        out->type = WIZVAL_SYMBOL;
        return TRUE;
    }

    if (parse_int_token(&p, &out->int_value)) {
        skip_spaces(&p);
        if (*p != '\0')
            return FALSE;
        out->type = WIZVAL_INT;
        return TRUE;
    }

    if (!parse_symbol_token(&p, sym, sizeof(sym)))
        return FALSE;
    skip_spaces(&p);
    if (*p != '\0')
        return FALSE;
    if (strcmp(sym, "t") == 0) {
        out->type = WIZVAL_BOOL;
        out->bool_value = TRUE;
        return TRUE;
    }
    if (strcmp(sym, "nil") == 0) {
        out->type = WIZVAL_BOOL;
        out->bool_value = FALSE;
        return TRUE;
    }
    return FALSE;
}

static int wizard_set_bool(uint8_t *slot, const struct wizard_value *value)
{
    if (value->type != WIZVAL_BOOL)
        return FALSE;
    *slot = value->bool_value ? TRUE : FALSE;
    return TRUE;
}

static int wizard_set_int8(int8_t *slot, const struct wizard_value *value,
                           int min_value, int max_value)
{
    if (value->type != WIZVAL_INT)
        return FALSE;
    if (value->int_value < min_value || value->int_value > max_value)
        return FALSE;
    *slot = (int8_t)value->int_value;
    return TRUE;
}

static int wizard_set_uint8(uint8_t *slot, const struct wizard_value *value,
                            int max_value)
{
    if (value->type != WIZVAL_INT)
        return FALSE;
    if (value->int_value < 0 || value->int_value > max_value)
        return FALSE;
    *slot = (uint8_t)value->int_value;
    return TRUE;
}

static int wizard_set_string(char *dst, int dst_sz,
                             const struct wizard_value *value)
{
    int i;

    if (value->type != WIZVAL_STRING)
        return FALSE;
    for (i = 0; value->text[i]; i++) {
        if (i + 1 >= dst_sz)
            return FALSE;
        dst[i] = value->text[i];
    }
    dst[i] = '\0';
    return TRUE;
}

static int wizard_set_int_list(int8_t *dst, int dst_sz,
                               const struct wizard_value *value)
{
    int i;

    if (value->type != WIZVAL_INT_LIST)
        return FALSE;
    if (value->list_len > dst_sz)
        return FALSE;
    for (i = 0; i < value->list_len; i++) {
        if (value->list[i] < 0 || value->list[i] >= NUM_OBJS)
            return FALSE;
    }
    for (i = 0; i < value->list_len; i++)
        dst[i] = (int8_t)value->list[i];
    for (; i < dst_sz; i++)
        dst[i] = OBJ_EMPTY;
    return TRUE;
}

static int wizard_set_visited(struct game_state *s, const struct wizard_value *value)
{
    uint8_t visited[NUM_ROOMS];
    uint8_t order[NUM_ROOMS];
    int count = 0;
    int i;

    if (value->type != WIZVAL_INT_LIST)
        return FALSE;
    for (i = 0; i < NUM_ROOMS; i++)
        visited[i] = FALSE;

    for (i = 0; i < value->list_len; i++) {
        int room = value->list[i];

        if (room < 0 || room >= NUM_ROOMS)
            return FALSE;
        visited[room] = TRUE;
    }

    for (i = value->list_len - 1; i >= 0; i--) {
        int room = value->list[i];
        int j;

        for (j = 0; j < count; j++) {
            if (order[j] == (uint8_t)room)
                break;
        }
        if (j == count)
            order[count++] = (uint8_t)room;
    }

    for (i = 0; i < NUM_ROOMS; i++)
        s->visited[i] = visited[i];
    for (i = 0; i < count; i++)
        s->visit_order[i] = order[i];
    for (; i < NUM_ROOMS; i++)
        s->visit_order[i] = 0;
    s->visit_count = (uint8_t)count;
    return TRUE;
}

static int apply_wizard_assign(struct game_state *s, const char *varname,
                               const struct wizard_value *value)
{
    if (strcmp(varname, "dun-current-room") == 0)
        return wizard_set_int8(&s->current_room, value, 0, NUM_ROOMS - 1);
    if (strcmp(varname, "dun-key-level") == 0)
        return wizard_set_uint8(&s->key_level, value, 255);
    if (strcmp(varname, "dun-lastdir") == 0)
        return wizard_set_int8(&s->lastdir, value, 0, NUM_DIRS - 1);
    if (strcmp(varname, "dun-sauna-level") == 0)
        return wizard_set_uint8(&s->sauna_level, value, 255);
    if (strcmp(varname, "dun-cdroom") == 0)
        return wizard_set_int8(&s->cdroom, value, -10, NUM_ROOMS - 1);
    if (strcmp(varname, "dun-computer") == 0)
        return wizard_set_bool(&s->cpu_in_computer, value);
    if (strcmp(varname, "dun-floppy") == 0)
        return wizard_set_bool(&s->floppy_in_pc, value);
    if (strcmp(varname, "dun-hole") == 0)
        return wizard_set_bool(&s->hole, value);
    if (strcmp(varname, "dun-correct-answer") == 0)
        return wizard_set_bool(&s->correct_answer, value);
    if (strcmp(varname, "dun-wizard") == 0)
        return wizard_set_bool(&s->wizard, value);
    if (strcmp(varname, "dun-logged-in") == 0)
        return wizard_set_bool(&s->logged_in, value);
    if (strcmp(varname, "dun-uncompressed") == 0)
        return wizard_set_bool(&s->uncompressed, value);
    if (strcmp(varname, "dun-ethernet") == 0)
        return wizard_set_bool(&s->ethernet, value);
    if (strcmp(varname, "dun-endgame") == 0)
        return wizard_set_bool(&s->endgame_active, value);
    if (strcmp(varname, "dun-gottago") == 0)
        return wizard_set_bool(&s->gottago, value);
    if (strcmp(varname, "dun-black") == 0)
        return wizard_set_bool(&s->black, value);
    if (strcmp(varname, "dun-inbus") == 0)
        return wizard_set_bool(&s->inbus, value);
    if (strcmp(varname, "dun-nomail") == 0)
        return wizard_set_bool(&s->nomail, value);
    if (strcmp(varname, "dun-cdpath") == 0)
        return wizard_set_string(s->cdpath, MAX_CDPATH, value);
    if (strcmp(varname, "dun-combination") == 0)
        return wizard_set_string(s->combination, sizeof(s->combination), value);
    if (strcmp(varname, "dun-ftptype") == 0 &&
        value->type == WIZVAL_SYMBOL) {
        if (strcmp(value->text, "ascii") == 0) {
            s->ftp_type = FTPTYPE_ASCII;
            return TRUE;
        }
        if (strcmp(value->text, "binary") == 0) {
            s->ftp_type = FTPTYPE_BINARY;
            return TRUE;
        }
        return FALSE;
    }
    if (strcmp(varname, "dun-mode") == 0 &&
        value->type == WIZVAL_SYMBOL) {
        if (strcmp(value->text, "moby") == 0) {
            s->gmode = MODE_MOBY;
            return TRUE;
        }
        if (strcmp(value->text, "long") == 0) {
            s->gmode = MODE_LONG;
            return TRUE;
        }
        if (strcmp(value->text, "superb") == 0) {
            s->gmode = MODE_SUPERB;
            return TRUE;
        }
        return FALSE;
    }
    if (strcmp(varname, "dun-inventory") == 0)
        return wizard_set_int_list(s->inventory, MAX_INV, value);
    if (strcmp(varname, "dun-jar") == 0)
        return wizard_set_int_list(s->jar, MAX_JAR, value);
    if (strcmp(varname, "dun-visited") == 0)
        return wizard_set_visited(s, value);
    return FALSE;
}

int dun_try_wizard_assign(struct game_state *s, const char *line)
{
    char *passwd;
    const char *eq;
    const char *rhs;
    int i, name_len;
    char varname[INPUT_BUF];
    struct wizard_value value;

    eq = strchr(line, '=');
    if (!eq)
        return FALSE;

    if (!s->wizard) {
        dun_print("Enter wizard password: ");
        passwd = dun_readline();
        if (!passwd)
            passwd = "";
        if (strcmp(passwd, "moby") != 0) {
            dun_println("Incorrect.");
            return TRUE;
        }
        s->wizard = TRUE;
    }

    name_len = 0;
    for (i = 0; line + i < eq; i++) {
        if (!isspace((unsigned char)line[i])) {
            if (name_len + 1 >= INPUT_BUF) {
                dun_println("Invalid syntax.");
                return TRUE;
            }
            varname[name_len++] = line[i];
        }
    }
    varname[name_len] = '\0';
    rhs = eq + 1;
    skip_spaces(&rhs);

    if (name_len == 0 || *rhs == '\0') {
        dun_print(line);
        dun_println(" : not found.");
        return TRUE;
    }
    if (!parse_wizard_value(rhs, &value) ||
        !apply_wizard_assign(s, varname, &value)) {
        dun_println("Invalid syntax.");
    }
    return TRUE;
}
