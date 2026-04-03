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
    dun_print("You have scored ");
    dun_print_int(total);
    if (!endgame_active) {
        dun_println(" out of a possible 90 points.");
    } else {
        dun_println(" endgame points out of a possible 110.");
        if (total == 110)
            dun_println("\nCongratulations.  You have won.  The wizard password is 'moby'");
    }
}

/* ------------------------------------------------------------------ */
/* Death handler                                                        */
/* ------------------------------------------------------------------ */

void dun_die(struct game_state *s, const char *murderer)
{
    dun_print("\n");
    if (murderer)
        dun_println("\r00dead.");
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

    dun_println("Your question is:");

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
            dun_println("The panel lights are flashing in a seemingly organized pattern.");
        else
            dun_println("The panel lights are steady and motionless.");

    } else if (room == ROOM_RED) {
        if (!obj_in_room(s, ROOM_RED, OBJ_TOWEL))
            dun_println("\r19hole \r03floor here.");

    } else if (room == ROOM_MARINE) {
        if (s->black)
            dun_println(
"The room is lit by a black light, causing the fish, and some of\n"
"your objects, to give off an eerie glow.");

    } else if (room == ROOM_FOURTH_VERMONT) {
        if (s->hole) {
            if (!s->inbus) {
                dun_println("You fall into a hole \r03ground.");
                s->current_room = ROOM_VERMONT_STATION;
            } else {
                dun_println("The bus falls down a hole \r03ground and explodes.");
                dun_die(s, "a bus accident");
            }
        }

    } else if (room > ROOM_ENDGAME_COMPUTER) {
        if (!s->correct_answer)
            endgame_ask_question(s);
        else {
            dun_println("Your question is:");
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
"You notice the wax on your statuette beginning to melt, until it completely\nmelts off.  You are left with a beautiful diamond!");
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
"You notice your floppy disk beginning to melt.  As you grab for it, the\n"
"disk bursts into flames, and disintegrates.");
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
        dun_println("You must supply an object.");
        return FALSE;
    }
    if (obj == OBJ_EMPTY) {
        dun_println("I don't know what that is.");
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
            dun_println("I don't know what that is.");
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
            dun_println("\r28");
            return;
        }
    }

    /* Regular object */
    if (obj >= 0 && obj < NUM_OBJS) {
        /* Special: bone in marine area with light on */
        if (obj == OBJ_BONE && room == ROOM_MARINE && s->black) {
            dun_println(
"In this light you can see some writing on the bone.  It says:\n"
"For an explosive time, go to Fourth St. and Vermont.");
            return;
        }
        if (objs[(int)obj].phys_desc)
            dun_println(objs[(int)obj].phys_desc);
        else
            dun_println("I see nothing special about that.");
        return;
    }

    /* Permanent object */
    {
        int idx = -(int)obj;
        if (idx > 0 && idx < NUM_POBJS && pobjs[idx].exam_desc)
            dun_println(pobjs[idx].exam_desc);
        else
            dun_println("I see nothing special about that.");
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
        dun_println("You remove it from the jar.");
        jar_remove(s, objnum);
        inv_add(s, objnum);
        return;
    }

    /* Not in room */
    if (!obj_in_room(s, room, objnum)) {
        if (objnum < 0 || !pobj_in_silent(room, objnum))
            dun_print("I do not see that here.");
        else
            dun_print("You cannot take that.");
        dun_print("\n");
        return;
    }

    /* Regular object */
    if (objnum >= 0) {
        if (inv_count(s) > 0 &&
            total_weight(s) + (int)objs[(int)objnum].weight > 11) {
            dun_print("Your load would be too heavy.");
        } else {
            inv_add(s, objnum);
            room_obj_remove(s, room, objnum);
            dun_print("Taken.  ");
            if (objnum == OBJ_TOWEL && room == ROOM_RED)
                dun_print("Taking the towel reveals a hole \r03floor.");
        }
    } else {
        dun_print("You cannot take that.");
    }
    dun_print("\n");
}

void verb_take(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int i;

    if (!toks[1]) {
        dun_println("You must supply an object.");
        return;
    }

    if (s->inbus && !(obj_in_jar(s, obj) && obj_in_inv(s, OBJ_JAR))) {
        dun_println("You can't take anything while on the bus.");
        return;
    }

    /* "take all" */
    if (dun_stricmp(toks[1], "all") == 0) {
        int gotsome = FALSE;
        if (s->inbus) {
            dun_println("You can't take anything while on the bus.");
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
            dun_println("Nothing to take.");
        return;
    }

    if (obj == OBJ_EMPTY) {
        dun_println("I don't know what that is.");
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
"The bear takes the food and runs away with it. He left something behind.");
        room_obj_remove(s, room, (int8_t)POBJ_BEAR);
        room_obj_remove(s, room, OBJ_FOOD);
        room_obj_add(s, room, OBJ_KEY);
        s->bear_fed      = TRUE;
        s->bear_following = FALSE;

    } else if (objnum == OBJ_JAR &&
               obj_in_jar(s, OBJ_NITRIC) && obj_in_jar(s, OBJ_GLYCERINE)) {
        dun_println("As the jar impacts the ground it explodes into many pieces.");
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
"The explosion causes a hole to open up \r03ground, which you fall\nthrough.");
        }

    } else if (objnum == OBJ_WEIGHT && room == ROOM_MAZE_BUTTON) {
        dun_println("A passageway opens.");
    }
}

void verb_drop(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int8_t objnum;

    if (!std_obj(obj, toks, &objnum)) return;

    if (s->inbus) {
        dun_println("You can't drop anything while on the bus.");
        return;
    }

    if (!obj_in_inv(s, objnum)) {
        dun_println("You don't have that.");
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
"As you put the CPU board \r03computer, it immediately springs to life.\nThe lights start flashing, and the fans seem to startup.");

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
            dun_println("That will not fit \r03jar.");
        } else {
            inv_remove(s, obj1);
            jar_add(s, obj1);
            dun_println("Done.");
        }

    } else if (obj2 == (int8_t)POBJ_CHUTE) {
        int oscore = dun_reg_score(s);
        inv_remove(s, obj1);
        dun_println("You hear it slide down the chute and off into the distance.");
        room_obj_add(s, ROOM_TREASURE, obj1);
        if (dun_reg_score(s) != oscore) {
            dun_print_score_total(dun_reg_score(s), FALSE);
        }

    } else if (obj2 == (int8_t)POBJ_BOX) {
        if (obj1 != OBJ_KEY) {
            dun_println("You can't put that \r03key box!");
        } else {
            dun_println(
"As you drop the key, the box begins to shake.  Finally it explodes\n"
"with a bang.  The key seems to have vanished!");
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
        dun_println("You hear it plop down in some water below.");

    } else if (obj2 == (int8_t)POBJ_MAIL) {
        dun_println("The mail chute is locked.");

    } else if (obj_in_inv(s, obj1)) {
        dun_println(
"I don't know how to combine those objects.  Perhaps you should\n"
"just try dropping it.");

    } else {
        dun_println("You can't put that there.");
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
        dun_println("You must supply an object");
        return;
    }
    if (obj == OBJ_EMPTY) {
        dun_println("I don't know what that object is.");
        return;
    }
    obj1 = obj;
    if (!obj_in_inv(s, obj1)) {
        dun_println("You don't have that.");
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
            dun_println("You must supply an indirect object.");
        } else {
            dun_println("I don't know what that indirect object is.");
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
            dun_println("That indirect object is not here.");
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
        dun_println("You don't have that.");
        return;
    }
    if (objnum != OBJ_FOOD) {
        dun_print("You forcefully shove ");
        dun_print(objs[(int)objnum].inv_msg);
        dun_println(" down your throat, and start choking.");
        dun_die(s, "choking");
        return;
    }
    dun_println("That tasted horrible.");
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
        dun_println("You must supply an object.");
        return;
    }
    if (!std_obj(obj, toks, &objnum)) return;

    if (objnum == (int8_t)POBJ_BEAR &&
        obj_in_room(s, room, (int8_t)POBJ_BEAR)) {
        if (!obj_in_inv(s, OBJ_FOOD)) {
            dun_println("You have nothing with which to feed it.");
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
        dun_println("\r28");
        return;
    }
    dun_println("You cannot feed that.");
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
        dun_println("Digging here reveals nothing.");
        return;
    }
    if (!obj_in_inv(s, OBJ_SHOVEL)) {
        dun_println("You have nothing with which to dig.");
        return;
    }
    if (s->diggable[room] < 0) {
        dun_println("Digging here reveals nothing.");
        return;
    }
    dun_println("I think you found something.");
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
        dun_print("Shaking ");
        dun_print(objs[(int)objnum].inv_msg);
        dun_println(" seems to have no effect.");
        return;
    }
    if (!obj_in_room(s, room, objnum) &&
        !(objnum < 0 && pobj_in_silent(room, objnum))) {
        dun_println("\r28");
        return;
    }
    if (objnum == (int8_t)POBJ_TREE) {
        dun_print(
"You begin to shake a tree, and notice a coconut begin to fall from the air.\n"
"As you try to get your hand up to block it, you feel the impact as it lands\n"
"on your head.");
        dun_die(s, "a coconut");
        return;
    }
    if (objnum == (int8_t)POBJ_BEAR) {
        dun_print(
"As you go up\r04bear, it removes your head and places it on the ground.");
        dun_die(s, "a bear");
        return;
    }
    if (objnum < 0) {
        dun_println("You cannot shake that.");
        return;
    }
    dun_println("You don't have that.");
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
            dun_println("\r01nothing here to climb.");
            return;
        }
        /* Fall through to tree climb */
    } else {
        int in_room   = obj_in_room(s, room, obj);
        int in_inv    = obj_in_inv(s, obj);
        int in_silent = (obj < 0) ? pobj_in_silent(room, obj) : FALSE;
        int in_jar    = obj_in_jar(s, obj) && obj_in_inv(s, OBJ_JAR);

        if (!in_room && !in_inv && !in_silent && !in_jar) {
            dun_println("\r28");
            return;
        }
        if (obj != (int8_t)POBJ_TREE) {
            dun_println("You can't climb that.");
            return;
        }
    }

    dun_println(
"You manage to get about two feet up the tree and fall back down.  You\nnotice th\r02tree is very unsteady.");
}

/* ------------------------------------------------------------------ */
/* verb_break                                                           */
/* ------------------------------------------------------------------ */

void verb_break(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int8_t objnum;

    if (!obj_in_inv(s, OBJ_AXE)) {
        dun_println("You have nothing you can use to break things.");
        return;
    }
    if (!std_obj(obj, toks, &objnum)) return;

    if (obj_in_inv(s, objnum)) {
        dun_println(
"You take the object in your hands and swing the axe.  Unfortunately, you miss\n"
"the object and slice off your hand.  You bleed to death.");
        dun_die(s, "an axe");
        return;
    }
    if (!obj_in_room(s, room, objnum) &&
        !(objnum < 0 && pobj_in_silent(room, objnum))) {
        dun_println("\r28");
        return;
    }
    if (objnum == (int8_t)POBJ_CABLE) {
        dun_println(
"As you break the ethernet cable, everything starts to blur.  You collapse\n"
"for a moment, then straighten yourself up.\n");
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
        dun_println("Connection closed.");
        dun_unix_interface(s);
        return;
    }
    if (objnum < 0) {
        dun_println("Your axe shatters into a million pieces.");
        inv_remove(s, OBJ_AXE);
        return;
    }
    dun_println("Your axe breaks it into a million pieces.");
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
"You notice the wax on your statuette beginning to melt, until it completely\nmelts off.  You are left with a beautiful diamond!");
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
"You notice your floppy disk beginning to melt.  As you grab for it, the\n"
"disk bursts into flames, and disintegrates.");
            inv_remove(s, OBJ_FLOPPY);
            room_obj_remove(s, room, OBJ_FLOPPY);
            s->floppy_in_pc = FALSE;
        }
    } else if (level == 4) {
        dun_println("As the dial clicks into place, you immediately burst into flames.");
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
        dun_println("\r28");
        return;
    }
    if (objnum != (int8_t)POBJ_DIAL) {
        dun_println("You can't turn that.");
        return;
    }

    direction = toks[2];
    if (!direction ||
        (dun_stricmp(direction, "clockwise") != 0 &&
         dun_stricmp(direction, "counterclockwise") != 0)) {
        dun_println("You must indicate clockwise or counterclockwise.");
        return;
    }

    if (dun_stricmp(direction, "clockwise") == 0) {
        s->sauna_level++;
    } else {
        if (s->sauna_level == 0) {
            dun_println("The dial will not turn further in that direction.");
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
        dun_println("\r28");
        return;
    }
    if (objnum != (int8_t)POBJ_BUTTON && objnum != (int8_t)POBJ_SWITCH) {
        dun_print("You can't ");
        dun_print(toks[0]);
        dun_println(" that.");
        return;
    }
    if (objnum == (int8_t)POBJ_BUTTON) {
        dun_println(
"As you press the button, you notice a passageway open up, but\n"
"as you release it, the passageway closes.");
    } else {
        if (s->black) {
            dun_println("The button is now \r03off position.");
            s->black = FALSE;
        } else {
            dun_println("The button is now \r03on position.");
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
        dun_println("\r01nothing here on which you could type.");
        return;
    }
    if (!s->cpu_in_computer) {
        dun_println("You type on the keyboard, but your characters do not even echo.");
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
        dun_println("You cannot drive when you aren't in a vehicle.");
        return;
    }
    dun_println("To drive while you are \r03bus, just give a direction.");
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
        dun_println("I see no water!");
        return;
    }
    if (!obj_in_inv(s, OBJ_LIFE)) {
        dun_println(
"You dive \r03water, and at first notice it is quite cold.  You then\nstart to get used to it as you realize that you never really learned how\nto swim.");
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
        dun_println("You can't do that here, don't even bother trying.");
        return;
    }
    if (!s->gottago) {
        dun_println("I'm afraid you don't have to go now.");
        return;
    }
    dun_println("That was refreshing.");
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
        dun_println("I see nothing to flush.");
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
"You try to go to sleep while standing up here, but can't seem to do it.");
        return;
    }
    s->gottago = TRUE;
    dun_println(
"As soon as you start to doze off you begin dreaming.  You see images of\nworkers digging caves, slaving \r03humid heat.  Then you see yourself\nas one of these workers.  While no one is looking, you leave the group\nand walk into a room.  The room is bare except for a horseshoe\nshaped piece of stone \r03center.  You see yourself digging a hole in\nthe ground, then putting some kind of treasure in it, and filling the hole\nwith dirt again.  After this, you immediately wake up.");
}

/* ------------------------------------------------------------------ */
/* verb_power                                                           */
/* ------------------------------------------------------------------ */

void verb_power(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    if ((int)(uint8_t)s->current_room != ROOM_PC_AREA) {
        dun_println("That operation is not applicable here.");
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
        dun_println("I don't believe anyone asked you anything.");
        return;
    }
    if (!toks[1]) {
        dun_println("You must give the answer on the same line.");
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
            dun_println("That answer is incorrect.");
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
        dun_println("That answer is incorrect.");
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
    dun_println("That answer is incorrect.");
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
