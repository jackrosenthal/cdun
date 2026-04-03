/*
 * dun_verbs.c - Verb handler implementations
 */

#include <stdlib.h>
#include <string.h>
#include "dun_types.h"
#include "dun_state.h"
#include "dun_data.h"
#include "dun_str.h"
#include "dun_obj.h"
#include "dun_room.h"
#include "dun_move.h"
#include "dun_rng.h"
#include "dun_verbs.h"
#include "dun_unix.h"
#include "dun_dos.h"

/* ------------------------------------------------------------------ */
/* Score helpers                                                        */
/* ------------------------------------------------------------------ */

int dun_reg_score(const struct game_state *s)
{
    int i, total = 0;
    int8_t obj;

    for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
        obj = s->room_obj[ROOM_TREASURE][i];
        if (obj == OBJ_EMPTY)
            break;
        if (obj == (int8_t)POBJ_URINE)
            return 0;
        if (obj >= 0 && obj < NUM_OBJS)
            total += (int)objs[(int)obj].pts;
    }
    return total;
}

int dun_endgame_score(const struct game_state *s)
{
    int i, total = 0;
    int8_t obj;

    for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
        obj = s->room_obj[ROOM_ENDGAME_TREAS][i];
        if (obj == OBJ_EMPTY)
            break;
        if (obj >= 0 && obj < NUM_OBJS)
            total += (int)objs[(int)obj].pts;
    }
    return total;
}

void dun_print_score_total(int total, int endgame_active)
{
    dun_print("\r\034have scored ");
    dun_print_int(total);
    if (!endgame_active) {
        dun_println(" out\r]possible 90 points.");
    } else {
        dun_println(" endgame points out\r]possible 110.");
        if (total == 110)
            dun_println("\nCongratulations\r\017\r\034have won\rP wizard password\r\036'moby'");
    }
}

/* ------------------------------------------------------------------ */
/* Death handler                                                        */
/* ------------------------------------------------------------------ */

void dun_die(struct game_state *s, const char *murderer)
{
    dun_print("\n");
    if (murderer)
        dun_println("\rqdead.");
    if (!s->endgame_active)
        dun_print_score_total(dun_reg_score(s), FALSE);
    else
        dun_print_score_total(dun_endgame_score(s), TRUE);
    exit(0);
}

/* ------------------------------------------------------------------ */
/* Endgame question                                                     */
/* ------------------------------------------------------------------ */

static void endgame_ask_question(struct game_state *s)
{
    int i, count, which, idx;

    /* Count remaining questions */
    count = 0;
    for (i = 0; i < NUM_EG_QUESTIONS; i++)
        if (!(s->eg_asked & (1u << i)))
            count++;

    dun_println("\r\006r questi\r\031is:");

    if (count == 0) {
        dun_println("No more questions, just do 'answer foo'.");
        s->correct_answer  = TRUE;
        s->eg_question_idx = NUM_EG_QUESTIONS; /* sentinel: "foo" answers */
        return;
    }

    /* Pick a random unanswered question */
    which = (int)dun_rand_n((uint16_t)count);
    idx   = 0;
    for (i = 0; i < NUM_EG_QUESTIONS; i++) {
        if (!(s->eg_asked & (1u << i))) {
            if (which == 0) { idx = i; break; }
            which--;
        }
    }

    dun_println(endgame_questions[idx].question);
    s->eg_asked        |= (1u << idx);
    s->eg_question_idx  = (uint8_t)idx;
    s->correct_answer   = TRUE;
}

/* ------------------------------------------------------------------ */
/* Special object handler (OBJ_SPECIAL in current room)               */
/* ------------------------------------------------------------------ */

void special_object(struct game_state *s)
{
    int room = (int)(uint8_t)s->current_room;

    if (room == ROOM_COMPUTER) {
        if (s->cpu_in_computer)
            dun_println("\r\023 panel lights\r2flash\r\027\rWseem\r\027ly organized pattern.");
        else
            dun_println("\r\023 panel lights\r2steady\r9motionless.");

    } else if (room == ROOM_RED) {
        if (!obj_in_room(s, ROOM_RED, OBJ_TOWEL))
            dun_println("\r\211hole\rwfloor\rO");

    } else if (room == ROOM_MARINE) {
        if (s->black)
            dun_println(
"\r\023\rC\r\036lit by\r\005black light, caus\r\027\r1fish\rVsome\r\016\n\r\030r\ros,\r give\r\016f\r\024 eerie glow.");

    } else if (room == ROOM_FOURTH_VERMONT) {
        if (s->hole) {
            if (!s->inbus) {
                dun_println("\r\034fall\r\r\r\ta hole\rwground.");
                s->current_room = ROOM_VERMONT_STATION;
            } else {
                dun_println("\r\023 bus falls down\r\005hole\rwground\r9explodes.");
                dun_die(s, "a bus accident");
            }
        }

    } else if (room > ROOM_ENDGAME_COMPUTER) {
        if (!s->correct_answer)
            endgame_ask_question(s);
        else {
            dun_println("\r\006r questi\r\031is:");
            dun_println(endgame_questions[s->eg_question_idx].question);
        }

    } else if (room == ROOM_SAUNA) {
        static const char *sauna_msgs[] = {
            "It is normal room temperature in here.",
            "It is luke warm in here.",
            "It is comfortably hot in here.",
            "It is refreshingly hot in here.",
            "You are dead now."
        };
        int lvl = s->sauna_level < 5 ? s->sauna_level : 4;
        dun_println(sauna_msgs[lvl]);
        if (s->sauna_level == 3) {
            /* RMS statuette melts into diamond */
            if (obj_in_inv(s, OBJ_RMS) || obj_in_room(s, room, OBJ_RMS)) {
                dun_println(
"\r\034notice\r1wax \r\031\r\030r statuette beginn\r\027\r melt, until it completely\nmelts\r\016f\r\017\rqleft with\r\005beautiful diamond!");
                if (obj_in_inv(s, OBJ_RMS)) {
                    inv_remove(s, OBJ_RMS);
                    inv_add(s, OBJ_DIAMOND);
                } else {
                    room_obj_remove(s, room, OBJ_RMS);
                    room_obj_add(s, room, OBJ_DIAMOND);
                }
            }
            /* Floppy melts */
            if (obj_in_inv(s, OBJ_FLOPPY) || obj_in_room(s, room, OBJ_FLOPPY)) {
                dun_println(
"\r\034notice\r\\floppy disk beginn\r\027\r melt\r\017As\r<grab for it,\r\032\ndisk bursts\r\r\r\tflames\rVdisintegrates.");
                inv_remove(s, OBJ_FLOPPY);
                room_obj_remove(s, room, OBJ_FLOPPY);
                s->floppy_in_pc = FALSE;
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/* Shared argument helpers                                              */
/* ------------------------------------------------------------------ */

/* Returns TRUE and fills *obj if a valid known object was given.
 * Prints error and returns FALSE otherwise.
 * toks[0]=verb, toks[1]=object (NULL-terminated). */
static int std_obj(int8_t obj, char **toks, int8_t *out)
{
    if (!toks[1]) {
        dun_println("\r\034must supply\r\024\ro.");
        return FALSE;
    }
    if (obj == OBJ_EMPTY) {
        dun_println("I\rlknow wh\r\020\rAis.");
        return FALSE;
    }
    *out = obj;
    return TRUE;
}

/* ------------------------------------------------------------------ */
/* verb_examine                                                         */
/* ------------------------------------------------------------------ */

void verb_examine(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;

    /* No argument: describe current room in full */
    if (!toks[1] || obj == OBJ_EMPTY) {
        if (toks[1]) {
            /* Word given but unrecognized */
            dun_println("I\rlknow wh\r\020\rAis.");
            return;
        }
        /* Force full description (clear visited flag) */
        s->visited[room] = 0;
        room_look(s);
        return;
    }

    /* computer → pc redirect in pc-area */
    if (obj == (int8_t)POBJ_COMPUTER &&
        pobj_in_silent(room, (int8_t)POBJ_PC)) {
        obj = (int8_t)POBJ_PC;
    }

    /* Check that the object is accessible */
    {
        int in_room    = obj_in_room(s, room, obj);
        int in_inv     = obj_in_inv(s, obj);
        int in_silent  = (obj < 0) ? pobj_in_silent(room, obj) : FALSE;
        int in_jar     = obj_in_jar(s, obj) && obj_in_inv(s, OBJ_JAR);

        if (!in_room && !in_inv && !in_silent && !in_jar) {
            dun_println("I\rlsee\rQ\r@");
            return;
        }
    }

    /* Regular object */
    if (obj >= 0 && obj < NUM_OBJS) {
        /* Special: bone in marine area with light on */
        if (obj == OBJ_BONE && room == ROOM_MARINE && s->black) {
            dun_println(
"In\r\001\r\nlight\r<can see some writ\r\027\rzbone\r\017It says:\nFor\r\024 explosive time, go\r Fourth St.\r9Vermont.");
            return;
        }
        if (objs[(int)obj].phys_desc)
            dun_println(objs[(int)obj].phys_desc);
        else
            dun_println("I see\r/h\r\027 special about\r>.");
        return;
    }

    /* Permanent object */
    {
        int idx = -(int)obj;
        if (idx > 0 && idx < NUM_POBJS && pobjs[idx].exam_desc)
            dun_println(pobjs[idx].exam_desc);
        else
            dun_println("I see\r/h\r\027 special about\r>.");
    }
}

/* ------------------------------------------------------------------ */
/* verb_take                                                            */
/* ------------------------------------------------------------------ */

static void take_object(struct game_state *s, int8_t objnum)
{
    int room = (int)(uint8_t)s->current_room;

    /* Taking from jar */
    if (obj_in_jar(s, objnum) && obj_in_inv(s, OBJ_JAR)) {
        dun_println("\r\034remove it from\r1jar.");
        jar_remove(s, objnum);
        inv_add(s, objnum);
        return;
    }

    /* Not in room */
    if (!obj_in_room(s, room, objnum)) {
        if (objnum < 0 || !pobj_in_silent(room, objnum))
            dun_print("I do\r/ see\rQ\r@");
        else
            dun_print("\rpnot take\r>.");
        dun_print("\n");
        return;
    }

    /* Regular object */
    if (objnum >= 0) {
        if (inv_count(s) > 0 &&
            total_weight(s) + (int)objs[(int)objnum].weight > 11) {
            dun_print("\r\006r load would be\r\010o heavy.");
        } else {
            inv_add(s, objnum);
            room_obj_remove(s, room, objnum);
            dun_print("Taken\r\017");
            if (objnum == OBJ_TOWEL && room == ROOM_RED)
                dun_print("Tak\r\027\r1towel reveals\r\005hole\rwfloor.");
        }
    } else {
        dun_print("\rpnot take\r>.");
    }
    dun_print("\n");
}

void verb_take(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int i;

    if (!toks[1]) {
        dun_println("\r\034must supply\r\024\ro.");
        return;
    }

    if (s->inbus && !(obj_in_jar(s, obj) && obj_in_inv(s, OBJ_JAR))) {
        dun_println("\rp't take\r\024yth\r\027 while\rzbus.");
        return;
    }

    /* "take all" */
    if (dun_stricmp(toks[1], "all") == 0) {
        int gotsome = FALSE;
        if (s->inbus) {
            dun_println("\rp't take\r\024yth\r\027 while\rzbus.");
            return;
        }
        for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
            int8_t o = s->room_obj[room][i];
            if (o == OBJ_EMPTY) break;
            if (o >= 0 && o != (int8_t)OBJ_SPECIAL) {
                gotsome = TRUE;
                dun_print(objs[(int)o].inv_msg);
                dun_print(": ");
                take_object(s, o);
                /* room array shifts on success; restart only then */
                if (!obj_in_room(s, room, o))
                    i = -1;
            }
        }
        if (!gotsome)
            dun_println("Noth\r\027\r;ake.");
        return;
    }

    if (obj == OBJ_EMPTY) {
        dun_println("I\rlknow wh\r\020\rAis.");
        return;
    }

    take_object(s, obj);
}

/* ------------------------------------------------------------------ */
/* verb_drop                                                            */
/* ------------------------------------------------------------------ */

static void drop_check(struct game_state *s, int8_t objnum)
{
    int room = (int)(uint8_t)s->current_room;

    if (objnum == OBJ_FOOD && room == ROOM_BEAR_HANGOUT &&
        obj_in_room(s, ROOM_BEAR_HANGOUT, (int8_t)POBJ_BEAR)) {
        dun_println(
"\r\023 bear takes\r1food\r9runs away with it. He left someth\r\027 behind.");
        room_obj_remove(s, room, (int8_t)POBJ_BEAR);
        room_obj_remove(s, room, OBJ_FOOD);
        room_obj_add(s, room, OBJ_KEY);
        s->bear_fed      = TRUE;
        s->bear_following = FALSE;

    } else if (objnum == OBJ_JAR &&
               obj_in_jar(s, OBJ_NITRIC) && obj_in_jar(s, OBJ_GLYCERINE)) {
        dun_println("As\r1jar impacts\r1ground it explodes\r\r\r\tmany pieces.");
        /* Clear jar */
        {
            int i;
            for (i = 0; i < MAX_JAR; i++) s->jar[i] = OBJ_EMPTY;
        }
        room_obj_remove(s, room, OBJ_JAR);
        if (room == ROOM_FOURTH_VERMONT) {
            s->hole         = TRUE;
            s->current_room = ROOM_VERMONT_STATION;
            dun_println(
"\r\023 explosi\r\031causes\r\005hole\r open up\rwground, which\r<fall\nthrough.");
        }

    } else if (objnum == OBJ_WEIGHT && room == ROOM_MAZE_BUTTON) {
        dun_println("A\r{way opens.");
    }
}

void verb_drop(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int8_t objnum;

    if (!std_obj(obj, toks, &objnum)) return;

    if (s->inbus) {
        dun_println("\rp't drop\r\024yth\r\027 while\rzbus.");
        return;
    }

    if (!obj_in_inv(s, objnum)) {
        dun_println("\r\034don't\r^\r+.");
        return;
    }

    inv_remove(s, objnum);
    room_obj_add(s, room, objnum);
    dun_println("Done.");

    if (objnum == OBJ_FOOD || objnum == OBJ_WEIGHT || objnum == OBJ_JAR)
        drop_check(s, objnum);
}

/* ------------------------------------------------------------------ */
/* verb_put                                                             */
/* ------------------------------------------------------------------ */

static void put_objs(struct game_state *s, int8_t obj1, int8_t obj2)
{
    int room = (int)(uint8_t)s->current_room;

    /* mail drop → chute */
    if (obj2 == (int8_t)POBJ_MAIL && !s->nomail)
        obj2 = (int8_t)POBJ_CHUTE;
    if (obj2 == (int8_t)POBJ_DISPOSAL)
        obj2 = (int8_t)POBJ_CHUTE;

    if (obj1 == OBJ_CPU && obj2 == (int8_t)POBJ_COMPUTER) {
        inv_remove(s, OBJ_CPU);
        s->cpu_in_computer = TRUE;
        dun_println(
"As\r<put\r1CPU board\rwcomputer, it immediately spr\r\027s\r life.\n\r\023 lights start flash\r\027\rV\r\033fans seem\r startup.");

    } else if (obj1 == OBJ_WEIGHT && obj2 == (int8_t)POBJ_BUTTON) {
        /* Dropping weight on button = drop weight */
        inv_remove(s, OBJ_WEIGHT);
        room_obj_add(s, room, OBJ_WEIGHT);
        dun_println("Done.");
        drop_check(s, OBJ_WEIGHT);

    } else if (obj2 == OBJ_JAR) {
        /* Must be a jar-able item */
        static const int8_t jarrable[] = {
            OBJ_PAPER, OBJ_DIAMOND, OBJ_EMERALD, OBJ_LICENSE,
            OBJ_COINS, OBJ_EGG, OBJ_NITRIC, OBJ_GLYCERINE, -1
        };
        int i, ok = FALSE;
        for (i = 0; jarrable[i] >= 0; i++) {
            if (obj1 == jarrable[i]) { ok = TRUE; break; }
        }
        if (!ok) {
            dun_println("Th\r\020will\r/ fit\rwjar.");
        } else {
            inv_remove(s, obj1);
            jar_add(s, obj1);
            dun_println("Done.");
        }

    } else if (obj2 == (int8_t)POBJ_CHUTE) {
        int oscore = dun_reg_score(s);
        inv_remove(s, obj1);
        dun_println("\r\034hear it slide dow\rJchute\r9off\r\r\r`distance.");
        room_obj_add(s, ROOM_TREASURE, obj1);
        if (dun_reg_score(s) != oscore) {
            dun_print_score_total(dun_reg_score(s), FALSE);
        }

    } else if (obj2 == (int8_t)POBJ_BOX) {
        if (obj1 != OBJ_KEY) {
            dun_println("\rp't put\rQ\rekey box!");
        } else {
            dun_println(
"As\r<drop\r1key,\r1box begins\r shake\r\017Finally it explodes\nwith\r\005bang\rP key seems\r have vanished!");
            inv_remove(s, OBJ_KEY);
            room_obj_add(s, ROOM_COMPUTER, OBJ_KEY);
            room_obj_remove(s, room, (int8_t)POBJ_BOX);
            if (s->key_level < 2) s->key_level++;
        }

    } else if (obj1 == OBJ_FLOPPY && obj2 == (int8_t)POBJ_PC) {
        s->floppy_in_pc = TRUE;
        inv_remove(s, OBJ_FLOPPY);
        dun_println("Done.");

    } else if (obj2 == (int8_t)POBJ_URINAL) {
        inv_remove(s, obj1);
        room_obj_add(s, ROOM_URINAL, obj1);
        dun_println("\r\034hear it plop down\r#some water below.");

    } else if (obj2 == (int8_t)POBJ_MAIL) {
        dun_println("\r\023 mail chut\r5locked.");

    } else if (obj_in_inv(s, obj1)) {
        dun_println(
"I\rlknow how\r combine\r\001ose\ros\r\017Perhaps\r<should\njust try dropp\r\027 it.");

    } else {
        dun_println("\rp't put\rQ\r\002re.");
    }
    (void)room;
}

void verb_put(struct game_state *s, int8_t obj, char **toks)
{
    /* Syntax: put <obj> in <container>
     * toks[0]=verb toks[1]=obj toks[2]="in"(ignored) toks[3]=container */
    int8_t obj1, obj2;
    int room = (int)(uint8_t)s->current_room;

    if (!toks[1]) {
        dun_println("\r\034must supply\r\024\ro");
        return;
    }
    if (obj == OBJ_EMPTY) {
        dun_println("I\rlknow wh\r\020\rAobject\r\013.");
        return;
    }
    obj1 = obj;
    if (!obj_in_inv(s, obj1)) {
        dun_println("\r\034don't\r^\r+.");
        return;
    }

    /* Find container (skip "in"/"on" tokens) */
    {
        int ci;
        obj2 = OBJ_EMPTY;
        for (ci = 2; toks[ci]; ci++) {
            if (dun_stricmp(toks[ci], "in") == 0 ||
                dun_stricmp(toks[ci], "on") == 0 ||
                dun_stricmp(toks[ci], "into") == 0)
                continue;
            obj_lookup(toks[ci], &obj2);
            if (obj2 != OBJ_EMPTY) break;
        }
    }

    if (obj2 == OBJ_EMPTY) {
        if (!toks[2]) {
            dun_println("\r\034must supply\r\024\r\rdirect\ro.");
        } else {
            dun_println("I\rlknow wh\r\020\rAindirect\ro\r\013.");
        }
        return;
    }

    /* computer in pc-area → redirect to pc */
    if (obj2 == (int8_t)POBJ_COMPUTER && room == ROOM_PC_AREA)
        obj2 = (int8_t)POBJ_PC;

    /* Container must be accessible */
    {
        int ok = obj_in_room(s, room, obj2) ||
                 pobj_in_silent(room, obj2)  ||
                 obj_in_inv(s, obj2);
        if (!ok) {
            dun_println("Th\r\020indirect\ro\r\036not\rO");
            return;
        }
    }

    put_objs(s, obj1, obj2);
}

/* ------------------------------------------------------------------ */
/* verb_eat                                                             */
/* ------------------------------------------------------------------ */

void verb_eat(struct game_state *s, int8_t obj, char **toks)
{
    int8_t objnum;
    if (!std_obj(obj, toks, &objnum)) return;

    if (!obj_in_inv(s, objnum)) {
        dun_println("\r\034don't\r^\r+.");
        return;
    }
    if (objnum != OBJ_FOOD) {
        dun_print("\r\034forcefully shove ");
        dun_print(objs[(int)objnum].inv_msg);
        dun_println(" down\r\\throat\rVstart chok\r\027.");
        dun_die(s, "choking");
        return;
    }
    dun_println("Th\r\020tasted horrible.");
    inv_remove(s, OBJ_FOOD);
}

/* ------------------------------------------------------------------ */
/* verb_feed                                                            */
/* ------------------------------------------------------------------ */

void verb_feed(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int8_t objnum;
    if (!toks[1]) {
        if (room == ROOM_BEAR_HANGOUT && obj_in_inv(s, OBJ_FOOD)) {
            inv_remove(s, OBJ_FOOD);
            dun_println("Done.");
            drop_check(s, OBJ_FOOD);
            return;
        }
        dun_println("\r\034must supply\r\024\ro.");
        return;
    }
    if (!std_obj(obj, toks, &objnum)) return;

    if (objnum == (int8_t)POBJ_BEAR &&
        obj_in_room(s, room, (int8_t)POBJ_BEAR)) {
        if (!obj_in_inv(s, OBJ_FOOD)) {
            dun_println("\r\034have\r/h\r\027 with which\r feed it.");
        } else {
            inv_remove(s, OBJ_FOOD);
            dun_println("Done.");
            drop_check(s, OBJ_FOOD);
        }
        return;
    }

    if (!obj_in_room(s, room, objnum) &&
        !obj_in_inv(s, objnum) &&
        !(objnum < 0 && pobj_in_silent(room, objnum))) {
        dun_println("I\rlsee\rQ\r@");
        return;
    }
    dun_println("\rpnot feed\r>.");
}

/* ------------------------------------------------------------------ */
/* verb_dig                                                             */
/* ------------------------------------------------------------------ */

void verb_dig(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    (void)obj;
    (void)toks;

    if (s->inbus) {
        dun_println("Digg\r\027\r6 reveals\r/h\r\027.");
        return;
    }
    if (!obj_in_inv(s, OBJ_SHOVEL)) {
        dun_println("\r\034have\r/h\r\027 with which\r dig.");
        return;
    }
    if (s->diggable[room] < 0) {
        dun_println("Digg\r\027\r6 reveals\r/h\r\027.");
        return;
    }
    dun_println("I\r\001ink\r<found someth\r\027.");
    room_obj_add(s, room, s->diggable[room]);
    s->diggable[room] = OBJ_EMPTY;
}

/* ------------------------------------------------------------------ */
/* verb_shake                                                           */
/* ------------------------------------------------------------------ */

void verb_shake(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int8_t objnum;
    if (!std_obj(obj, toks, &objnum)) return;

    if (obj_in_inv(s, objnum)) {
        dun_print("Shak\r\027 ");
        dun_print(objs[(int)objnum].inv_msg);
        dun_println(" seems\r have\r\025 effect.");
        return;
    }
    if (!obj_in_room(s, room, objnum) &&
        !(objnum < 0 && pobj_in_silent(room, objnum))) {
        dun_println("I\rlsee\rQ\r@");
        return;
    }
    if (objnum == (int8_t)POBJ_TREE) {
        dun_print(
"\r\034beg\r\021\r\tshake\r\005tree\rVnotice\r\005coconut beg\r\021\r\tfall from\r1air.\nAs\r<try\r get\r\\h\r%up\r block it,\r<feel\r1impact as it l\r\026s\n\r\031\r\030r head.");
        dun_die(s, "a coconut");
        return;
    }
    if (objnum == (int8_t)POBJ_BEAR) {
        dun_print(
"As\r<go up\rsbear, it removes\r\\head\r9places it\rzground.");
        dun_die(s, "a bear");
        return;
    }
    if (objnum < 0) {
        dun_println("\rpnot shake\r>.");
        return;
    }
    dun_println("\r\034don't\r^\r+.");
}

/* ------------------------------------------------------------------ */
/* verb_climb                                                           */
/* ------------------------------------------------------------------ */

void verb_climb(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;

    /* No arg = try to climb something in room */
    if (!toks[1] || obj == OBJ_EMPTY) {
        if (!pobj_in_silent(room, (int8_t)POBJ_TREE)) {
            dun_println("\r}noth\r\027\r6\r climb.");
            return;
        }
        /* Fall through to tree climb */
    } else {
        int in_room   = obj_in_room(s, room, obj);
        int in_inv    = obj_in_inv(s, obj);
        int in_silent = (obj < 0) ? pobj_in_silent(room, obj) : FALSE;
        int in_jar    = obj_in_jar(s, obj) && obj_in_inv(s, OBJ_JAR);

        if (!in_room && !in_inv && !in_silent && !in_jar) {
            dun_println("I\rlsee\rQ\r@");
            return;
        }
        if (obj != (int8_t)POBJ_TREE) {
            dun_println("\rp't climb\r>.");
            return;
        }
    }

    dun_println(
"\r\034manage\r get about two feet up\r1tree\r9fall back down\r\017\r\006\nnotice\rQ\r\033tre\r5very unsteady.");
}

/* ------------------------------------------------------------------ */
/* verb_break                                                           */
/* ------------------------------------------------------------------ */

void verb_break(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int8_t objnum;

    if (!obj_in_inv(s, OBJ_AXE)) {
        dun_println("\r\034have\r/h\r\027\r<can use\r break\r\001\r\027s.");
        return;
    }
    if (!std_obj(obj, toks, &objnum)) return;

    if (obj_in_inv(s, objnum)) {
        dun_println(
"\r\034take\r1object\r#\r\030r h\r\026s\r9sw\r\027\r1axe\r\017Unfortunately,\r<miss\n\r\033object\r9slice\r\016f\r\\h\r\026\r\017\r\034bleed\r death.");
        dun_die(s, "an axe");
        return;
    }
    if (!obj_in_room(s, room, objnum) &&
        !(objnum < 0 && pobj_in_silent(room, objnum))) {
        dun_println("I\rlsee\rQ\r@");
        return;
    }
    if (objnum == (int8_t)POBJ_CABLE) {
        dun_println(
"As\r<break\r1e\r\002rnet cable, everyth\r\027 starts\r blur\r\017\r\034collapse\nfor\r\005moment,\r\032n straighten\r$rself up.\n");
        /* Scatter inventory to gamma room */
        {
            int i;
            int8_t key_held = obj_in_inv(s, OBJ_KEY);
            for (i = 0; i < MAX_INV; i++) {
                int8_t item = s->inventory[i];
                if (item != OBJ_EMPTY)
                    room_obj_add(s, ROOM_GAMMA, item);
                s->inventory[i] = OBJ_EMPTY;
            }
            if (key_held) {
                inv_add(s, OBJ_KEY);
                room_obj_remove(s, ROOM_GAMMA, OBJ_KEY);
            }
        }
        s->current_room = ROOM_COMPUTER;
        s->ethernet     = FALSE;
        dun_println("Connecti\r\031closed.");
        dun_unix_interface(s);
        return;
    }
    if (objnum < 0) {
        dun_println("\r\006r axe shatters\r\r\r\ta milli\r\031pieces.");
        inv_remove(s, OBJ_AXE);
        return;
    }
    dun_println("\r\006r axe breaks it\r\r\r\ta milli\r\031pieces.");
    room_obj_remove(s, room, objnum);
}

/* ------------------------------------------------------------------ */
/* Sauna heat effects (called by verb_turn after level change)         */
/* ------------------------------------------------------------------ */

static void sauna_heat(struct game_state *s, int level)
{
    int room = (int)(uint8_t)s->current_room;
    static const char *msgs[] = {
        "The temperature has returned to normal room temperature.",
        "It is now luke warm in here.  You are perspiring.",
        "It is pretty hot in here.  It is still very comfortable.",
        "It is now very hot.  There is something very refreshing about this.",
        NULL
    };
    if (level >= 0 && level <= 3 && msgs[level])
        dun_println(msgs[level]);

    if (level == 3) {
        if (obj_in_inv(s, OBJ_RMS) || obj_in_room(s, room, OBJ_RMS)) {
            dun_println(
"\r\034notice\r1wax \r\031\r\030r statuette beginn\r\027\r melt, until it completely\nmelts\r\016f\r\017\rqleft with\r\005beautiful diamond!");
            if (obj_in_inv(s, OBJ_RMS)) {
                inv_remove(s, OBJ_RMS);
                inv_add(s, OBJ_DIAMOND);
            } else {
                room_obj_remove(s, room, OBJ_RMS);
                room_obj_add(s, room, OBJ_DIAMOND);
            }
        }
        if (obj_in_inv(s, OBJ_FLOPPY) || obj_in_room(s, room, OBJ_FLOPPY)) {
            dun_println(
"\r\034notice\r\\floppy disk beginn\r\027\r melt\r\017As\r<grab for it,\r\032\ndisk bursts\r\r\r\tflames\rVdisintegrates.");
            inv_remove(s, OBJ_FLOPPY);
            room_obj_remove(s, room, OBJ_FLOPPY);
            s->floppy_in_pc = FALSE;
        }
    } else if (level == 4) {
        dun_println("As\r1dial clicks\r\r\r\tplace,\r<immediately burst\r\r\r\tflames.");
        dun_die(s, "burning");
    }
}

/* ------------------------------------------------------------------ */
/* verb_turn                                                            */
/* ------------------------------------------------------------------ */

void verb_turn(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int8_t objnum;
    const char *direction;

    if (!std_obj(obj, toks, &objnum)) return;

    if (!obj_in_room(s, room, objnum) &&
        !(objnum < 0 && pobj_in_silent(room, objnum))) {
        dun_println("I\rlsee\rQ\r@");
        return;
    }
    if (objnum != (int8_t)POBJ_DIAL) {
        dun_println("\rp't turn\r>.");
        return;
    }

    direction = toks[2];
    if (!direction ||
        (dun_stricmp(direction, "clockwise") != 0 &&
         dun_stricmp(direction, "counterclockwise") != 0)) {
        dun_println("\r\034must\r\rdicate clockwise or counterclockwise.");
        return;
    }

    if (dun_stricmp(direction, "clockwise") == 0) {
        s->sauna_level++;
    } else {
        if (s->sauna_level == 0) {
            dun_println("\r\023 dial will\r/ turn fur\r\002r\r#\rAdirection.");
            return;
        }
        s->sauna_level--;
    }
    sauna_heat(s, (int)s->sauna_level);
}

/* ------------------------------------------------------------------ */
/* verb_press                                                           */
/* ------------------------------------------------------------------ */

void verb_press(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int8_t objnum;

    if (!std_obj(obj, toks, &objnum)) return;

    if (!obj_in_room(s, room, objnum) &&
        !(objnum < 0 && pobj_in_silent(room, objnum))) {
        dun_println("I\rlsee\rQ\r@");
        return;
    }
    if (objnum != (int8_t)POBJ_BUTTON && objnum != (int8_t)POBJ_SWITCH) {
        dun_print("\rp't ");
        dun_print(toks[0]);
        dun_println("\r>.");
        return;
    }
    if (objnum == (int8_t)POBJ_BUTTON) {
        dun_println(
"As\r<press\r1button,\r<notice\r\005\rkway open up, but\nas\r<release it,\r1\rkway closes.");
    } else {
        if (s->black) {
            dun_println("\r\023 butt\r\031\r\nnow\rwoff position.");
            s->black = FALSE;
        } else {
            dun_println("\r\023 butt\r\031\r\nnow\rw\r\031position.");
            s->black = TRUE;
        }
    }
}

/* ------------------------------------------------------------------ */
/* verb_type                                                            */
/* ------------------------------------------------------------------ */

void verb_type(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    if ((int)(uint8_t)s->current_room != ROOM_COMPUTER) {
        dun_println("\r}noth\r\027\r6 \r\031which\r<could type.");
        return;
    }
    if (!s->cpu_in_computer) {
        dun_println("\r\034type\rzkeyboard, but\r\\characters do\r/ even echo.");
        return;
    }
    /* Unix interface */
    dun_unix_interface(s);
}

/* ------------------------------------------------------------------ */
/* verb_drive                                                           */
/* ------------------------------------------------------------------ */

void verb_drive(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    if (!s->inbus) {
        dun_println("\rpnot drive when\r<\r\014n't\rWvehicle.");
        return;
    }
    dun_println("To drive while\r<\r!\rebus, just give\r\005direction.");
}

/* ------------------------------------------------------------------ */
/* verb_swim                                                            */
/* ------------------------------------------------------------------ */

void verb_swim(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    (void)obj;
    (void)toks;

    if (room != ROOM_LAKEFRONT_N && room != ROOM_LAKEFRONT_S) {
        dun_println("I see\r\025 water!");
        return;
    }
    if (!obj_in_inv(s, OBJ_LIFE)) {
        dun_println(
"\r\034dive\rwwater\rV\r\020first\r/ice i\rDquite cold\r\017\r\034\r\002n\nstart\r get used\r it as\r<realize\rQ\r\030 never really learned how\n\r\tswim.");
        dun_die(s, "drowning");
        return;
    }
    if (room == ROOM_LAKEFRONT_N)
        s->current_room = ROOM_LAKEFRONT_S;
    else
        s->current_room = ROOM_LAKEFRONT_N;
}

/* ------------------------------------------------------------------ */
/* verb_piss                                                            */
/* ------------------------------------------------------------------ */

void verb_piss(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    if ((int)(uint8_t)s->current_room != ROOM_BATHROOM) {
        dun_println("\rp't do\rQ\r\035,\rleven bo\r\002r try\r\027.");
        return;
    }
    if (!s->gottago) {
        dun_println("I'm afraid\r<don't\r^\r\tgo\r\025w.");
        return;
    }
    dun_println("Th\r\020was refresh\r\027.");
    s->gottago = FALSE;
    room_obj_add(s, ROOM_URINAL, (int8_t)POBJ_URINE);
}

/* ------------------------------------------------------------------ */
/* verb_flush                                                           */
/* ------------------------------------------------------------------ */

void verb_flush(struct game_state *s, int8_t obj, char **toks)
{
    int i;
    int oscore;
    (void)obj;
    (void)toks;
    if ((int)(uint8_t)s->current_room != ROOM_BATHROOM) {
        dun_println("I see\r/h\r\027\r flush.");
        return;
    }
    oscore = dun_reg_score(s);
    dun_println("Whoooosh!!");
    /* Move everything in the urinal to the treasure room */
    for (i = 0; i < MAX_OBJS_PER_ROOM; i++) {
        int8_t o = s->room_obj[ROOM_URINAL][i];
        if (o == OBJ_EMPTY) break;
        room_obj_add(s, ROOM_TREASURE, o);
        s->room_obj[ROOM_URINAL][i] = OBJ_EMPTY;
    }
    if (dun_reg_score(s) != oscore) {
        dun_print_score_total(dun_reg_score(s), FALSE);
    }
}

/* ------------------------------------------------------------------ */
/* verb_sleep                                                           */
/* ------------------------------------------------------------------ */

void verb_sleep(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    if ((int)(uint8_t)s->current_room != ROOM_BEDROOM) {
        dun_println(
"\r\034try\r go\r sleep while st\r\026\r\027 up\r6, but can't seem\r do it.");
        return;
    }
    s->gottago = TRUE;
    dun_println(
"As so\r\031as\r<start\r doze\r\016f\r<beg\r\021dream\r\027\r\017\r\034see images\r\016\nworkers digg\r\027 caves, slav\r\027\rwhumid heat\rPn\r<see\r$rself\nas one\rjse workers\r\017While\r\025 on\r5look\r\027,\r<leave\r1group\n\r%walk\r\r\r\ta\rC\rP\rC\r\036b\r!except for\r\005horseshoe\nshaped piece\r\"stone\rwcenter\r\017\r\034see\r$rself digg\r\027\r\005hole\r\r\n\r\033ground,\r\032n putt\r\027 some kind\r\"treasure\r#it\rVfill\r\027\r1hole\nwith dirt again\r\017After\r\001is,\r<immediately wake up.");
}

/* ------------------------------------------------------------------ */
/* verb_power                                                           */
/* ------------------------------------------------------------------ */

void verb_power(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    if ((int)(uint8_t)s->current_room != ROOM_PC_AREA) {
        dun_println("Th\r\020operati\r\031\r\nnot applicable\rO");
        return;
    }
    if (!s->floppy_in_pc) {
        dun_dos_no_disk();
        return;
    }
    dun_dos_interface(s);
}

/* ------------------------------------------------------------------ */
/* verb_answer                                                          */
/* ------------------------------------------------------------------ */

void verb_answer(struct game_state *s, int8_t obj, char **toks)
{
    const char *ans;
    int i;
    (void)obj;

    if (!s->correct_answer) {
        dun_println("I\rlbelieve\r\024yone asked\r<anyth\r\027.");
        return;
    }
    if (!toks[1]) {
        dun_println("\r\034must give\r1answer\rzsame line.");
        return;
    }
    ans = toks[1];

    /* "foo" answers the no-more-questions sentinel */
    if (s->eg_question_idx == NUM_EG_QUESTIONS) {
        if (dun_stricmp(ans, "foo") == 0) {
            dun_println("Correct.");
            s->correct_answer = FALSE;
            if (s->lastdir == DIR_NORTH)
                s->current_room = (int8_t)(s->current_room + 1);
            else
                s->current_room = (int8_t)(s->current_room - 1);
        } else {
            dun_println("Th\r\020answer\r\036incorrect.");
        }
        return;
    }

    /* The anonymous FTP question is dynamic in the original game. */
    if (s->eg_question_idx == 1) {
        if (s->anon_ftp_pw[0] != '\0' && dun_stricmp(ans, s->anon_ftp_pw) == 0) {
            dun_println("Correct.");
            s->correct_answer = FALSE;
            if (s->lastdir == DIR_NORTH)
                s->current_room = (int8_t)(s->current_room + 1);
            else
                s->current_room = (int8_t)(s->current_room - 1);
            return;
        }
        dun_println("Th\r\020answer\r\036incorrect.");
        return;
    }

    /* Check against accepted answers */
    for (i = 0; i < 3; i++) {
        const char *a = endgame_questions[s->eg_question_idx].answers[i];
        if (!a) break;
        if (dun_stricmp(ans, a) == 0) {
            dun_println("Correct.");
            s->correct_answer = FALSE;
            if (s->lastdir == DIR_NORTH)
                s->current_room = (int8_t)(s->current_room + 1);
            else
                s->current_room = (int8_t)(s->current_room - 1);
            return;
        }
    }
    dun_println("Th\r\020answer\r\036incorrect.");
}

/* ------------------------------------------------------------------ */
/* verb_die                                                             */
/* ------------------------------------------------------------------ */

void verb_die(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    dun_die(s, NULL);
}
