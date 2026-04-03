/*
 * dun_verbs.c - Verb handler implementations
 */

#include <ctype.h>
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
    dun_print("\r\030have scored ");
    dun_print_int(total);
    if (!endgame_active) {
        dun_println(" out\r\036a possible 90 points.");
    } else {
        dun_println(" endgame points out\r\036a possible 110.");
        if (total == 110) {
#ifdef DUN_NO_WIZARD
            dun_println("\nCongratulations\r\r\r\030have won.");
#else
            dun_println("\nCongratulations\r\r\r\030have won\rB wizard password\r\032'moby'");
#endif
        }
    }
}

/* ------------------------------------------------------------------ */
/* Death handler                                                        */
/* ------------------------------------------------------------------ */

void dun_die(struct game_state *s, int murdered)
{
    dun_println("");
    if (murdered)
        dun_println("\r`dead.");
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

    dun_println("\r\004r questi\r\025is:");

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
            dun_println("\r\021 panel lights\r,flashing\rIseemingly organized pattern.");
        else
            dun_println("\r\021 panel lights\r,steady\r.motionless.");

    } else if (room == ROOM_RED) {
        if (!obj_in_room(s, ROOM_RED, OBJ_TOWEL))
            dun_println("\rxhole\refloor\rD");

    } else if (room == ROOM_MARINE) {
        if (s->black)
            dun_println(
"\r\021\r;\r\032lit by\r\003black light, causing\r+fish\rFsome\r\n\n\r\024r\r_s,\r\033give\r\nf\r\017 eerie glow.");

    } else if (room == ROOM_FOURTH_VERMONT) {
        if (s->hole) {
            if (!s->inbus) {
                dun_println("\r\030fall\r\013\r\006a hole\reground.");
                s->current_room = ROOM_VERMONT_STATION;
            } else {
                dun_println("\r\021 bus falls down\r\003hole\reground\r.explodes.");
                dun_die(s, 1);
            }
        }

    } else if (room > ROOM_ENDGAME_COMPUTER) {
        if (!s->correct_answer)
            endgame_ask_question(s);
        else {
            dun_println("\r\004r questi\r\025is:");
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
"\r\030notice\r+wax \r\025\r\024r statuette beginning\r\033melt, until it completely\nmelts\r\nf\r\r\r`left with\r\003beautiful diamond!");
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
"\r\030notice\rJfloppy disk beginning\r\033melt\r\rAs\r1grab for it,\r\026\ndisk bursts\r\013\r\006flames\rFdisintegrates.");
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
        dun_println("\r\030must supply\r\017\r_.");
        return FALSE;
    }
    if (obj == OBJ_EMPTY) {
        dun_println("I\r[know wh\r\014\r6is.");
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
            dun_println("I\r[know wh\r\014\r6is.");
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
            dun_println("I\r[see\rA\r8");
            return;
        }
    }

    /* Regular object */
    if (obj >= 0 && obj < NUM_OBJS) {
        /* Special: bone in marine area with light on */
        if (obj == OBJ_BONE && room == ROOM_MARINE && s->black) {
            dun_println(
"In th\r\alight\r1can see some writing\ribone\r\rIt says:\nFor\r\017 explosive time, go\r\033Fourth St.\r.Vermont.");
            return;
        }
        if (objs[(int)obj].phys_desc)
            dun_println(objs[(int)obj].phys_desc);
        else
            dun_println("I see\r(hing special about\r3.");
        return;
    }

    /* Permanent object */
    {
        int idx = -(int)obj;
        if (idx > 0 && idx < NUM_POBJS && pobjs[idx].exam_desc)
            dun_println(pobjs[idx].exam_desc);
        else
            dun_println("I see\r(hing special about\r3.");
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
        dun_println("\r\030remove it from\r+jar.");
        jar_remove(s, objnum);
        inv_add(s, objnum);
        return;
    }

    /* Not in room */
    if (!obj_in_room(s, room, objnum)) {
        if (objnum < 0 || !pobj_in_silent(room, objnum))
            dun_print("I do\r( see\rA\r8");
        else
            dun_print("\rWnot take\r3.");
        dun_println("");
        return;
    }

    /* Regular object */
    if (objnum >= 0) {
        if (inv_count(s) > 0 &&
            total_weight(s) + (int)objs[(int)objnum].weight > 11) {
            dun_print("\r\004r load would be\r\005o heavy.");
        } else {
            inv_add(s, objnum);
            room_obj_remove(s, room, objnum);
            dun_print("Taken\r\r");
            if (objnum == OBJ_TOWEL && room == ROOM_RED)
                dun_print("Taking\r+towel reveals\r\003hole\refloor.");
        }
    } else {
        dun_print("\rWnot take\r3.");
    }
    dun_println("");
}

void verb_take(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int i;

    if (!toks[1]) {
        dun_println("\r\030must supply\r\017\r_.");
        return;
    }

    if (s->inbus && !(obj_in_jar(s, obj) && obj_in_inv(s, OBJ_JAR))) {
        dun_println("\rutake\r\017ything while\ribus.");
        return;
    }

    /* "take all" */
    if (dun_stricmp(toks[1], "all") == 0) {
        int gotsome = FALSE;
        if (s->inbus) {
            dun_println("\rutake\r\017ything while\ribus.");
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
            dun_println("Nothing\r\033take.");
        return;
    }

    if (obj == OBJ_EMPTY) {
        dun_println("I\r[know wh\r\014\r6is.");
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
"\r\021 bear takes\r+food\r.runs away with it. He left something behind.");
        room_obj_remove(s, room, (int8_t)POBJ_BEAR);
        room_obj_remove(s, room, OBJ_FOOD);
        room_obj_add(s, room, OBJ_KEY);
        s->bear_fed      = TRUE;
        s->bear_following = FALSE;

    } else if (objnum == OBJ_JAR &&
               obj_in_jar(s, OBJ_NITRIC) && obj_in_jar(s, OBJ_GLYCERINE)) {
        dun_println("As\r+jar impacts\r+ground it explodes\r\013\r\006many pieces.");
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
"\r\021 explosi\r\025causes\r\003hole\r\033open up\reground, which\r1fall\nthrough.");
        }

    } else if (objnum == OBJ_WEIGHT && room == ROOM_MAZE_BUTTON) {
        dun_println("A\rjway opens.");
    }
}

void verb_drop(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int8_t objnum;

    if (!std_obj(obj, toks, &objnum)) return;

    if (s->inbus) {
        dun_println("\rudrop\r\017ything while\ribus.");
        return;
    }

    if (!obj_in_inv(s, objnum)) {
        dun_println("\r\030do\r*have\r3.");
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
"As\r1put\r+CPU board\recomputer, it immediately springs\r\033life.\n\r\021 lights start flashing\rF\r\027fans seem\r\033startup.");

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
            dun_println("Th\r\014will\r( fit\rejar.");
        } else {
            inv_remove(s, obj1);
            jar_add(s, obj1);
            dun_println("Done.");
        }

    } else if (obj2 == (int8_t)POBJ_CHUTE) {
        int oscore = dun_reg_score(s);
        inv_remove(s, obj1);
        dun_println("\r\030hear it slide down\r+chute\r.off\r\013\rPdistance.");
        room_obj_add(s, ROOM_TREASURE, obj1);
        if (dun_reg_score(s) != oscore) {
            dun_print_score_total(dun_reg_score(s), FALSE);
        }

    } else if (obj2 == (int8_t)POBJ_BOX) {
        if (obj1 != OBJ_KEY) {
            dun_println("\ruput\rA\rTkey box!");
        } else {
            dun_println(
"As\r1drop\r+key,\r+box begins\r\033shake\r\rFinally it explodes\nwith\r\003bang\rB key seems\r\033have vanished!");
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
        dun_println("\r\030hear it plop down\r some water below.");

    } else if (obj2 == (int8_t)POBJ_MAIL) {
        dun_println("\r\021 mail chute\r\032locked.");

    } else if (obj_in_inv(s, obj1)) {
        dun_println(
"I\r[know how\r\033combine those\r_s\r\rPerhaps\r1should\njust try dropping it.");

    } else {
        dun_println("\ruput\rA\r\001re.");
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
        dun_println("\r\030must supply\r\017\r_");
        return;
    }
    if (obj == OBJ_EMPTY) {
        dun_println("I\r[know wh\r\014\r6object\r\010.");
        return;
    }
    obj1 = obj;
    if (!obj_in_inv(s, obj1)) {
        dun_println("\r\030do\r*have\r3.");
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
            dun_println("\r\030must supply\r\017\r\013direct\r_.");
        } else {
            dun_println("I\r[know wh\r\014\r6indirect\r_\r\010.");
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
            dun_println("Th\r\014indirect\r_\r\032not\rD");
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
        dun_println("\r\030do\r*have\r3.");
        return;
    }
    if (objnum != OBJ_FOOD) {
        dun_print("\r\030forcefully shove ");
        dun_print_char((char)tolower((unsigned char)objs[(int)objnum].inv_msg[0]));
        dun_print(objs[(int)objnum].inv_msg + 1);
        dun_println(" down\rJthroat\rFstart choking.");
        dun_die(s, 1);
        return;
    }
    dun_println("Th\r\014tasted horrible.");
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
        dun_println("\r\030must supply\r\017\r_.");
        return;
    }
    if (!std_obj(obj, toks, &objnum)) return;

    if (objnum == (int8_t)POBJ_BEAR &&
        obj_in_room(s, room, (int8_t)POBJ_BEAR)) {
        if (!obj_in_inv(s, OBJ_FOOD)) {
            dun_println("\r\030have\r(hing with which\r\033feed it.");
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
        dun_println("I\r[see\rA\r8");
        return;
    }
    dun_println("\rWnot feed\r3.");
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
        dun_println("Digging\r0 reveals\r(hing.");
        return;
    }
    if (!obj_in_inv(s, OBJ_SHOVEL)) {
        dun_println("\r\030have\r(hing with which\r\033dig.");
        return;
    }
    if (s->diggable[room] < 0) {
        dun_println("Digging\r0 reveals\r(hing.");
        return;
    }
    dun_println("I think\r1found something.");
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
        dun_println(" seems\r\033have\r\023 effect.");
        return;
    }
    if (!obj_in_room(s, room, objnum) &&
        !(objnum < 0 && pobj_in_silent(room, objnum))) {
        dun_println("I\r[see\rA\r8");
        return;
    }
    if (objnum == (int8_t)POBJ_TREE) {
        dun_print(
"\r\030beg\r\016\r\006shake\r\003tree\rFnotice\r\003coconut beg\r\016\r\006fall from\r+air.\nAs\r1try\r\033get\rJh\r!up\r\033block it,\r1feel\r+impact as it l\r\022s\n\r\025\r\024r head.");
        dun_die(s, 1);
        return;
    }
    if (objnum == (int8_t)POBJ_BEAR) {
        dun_print(
"As\r1go up\rbbear, it removes\rJhead\r.places it\riground.");
        dun_die(s, 1);
        return;
    }
    if (objnum < 0) {
        dun_println("\rWnot shake\r3.");
        return;
    }
    dun_println("\r\030do\r*have\r3.");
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
            dun_println("\rlnothing\r0\r\033climb.");
            return;
        }
        /* Fall through to tree climb */
    } else {
        int in_room   = obj_in_room(s, room, obj);
        int in_inv    = obj_in_inv(s, obj);
        int in_silent = (obj < 0) ? pobj_in_silent(room, obj) : FALSE;
        int in_jar    = obj_in_jar(s, obj) && obj_in_inv(s, OBJ_JAR);

        if (!in_room && !in_inv && !in_silent && !in_jar) {
            dun_println("I\r[see\rA\r8");
            return;
        }
        if (obj != (int8_t)POBJ_TREE) {
            dun_println("\ruclimb\r3.");
            return;
        }
    }

    dun_println(
"\r\030manage\r\033get about two feet up\r+tree\r.fall back down\r\r\r\004\nnotice\rA\r\027tree\r\032very unsteady.");
}

/* ------------------------------------------------------------------ */
/* verb_break                                                           */
/* ------------------------------------------------------------------ */

void verb_break(struct game_state *s, int8_t obj, char **toks)
{
    int room = (int)(uint8_t)s->current_room;
    int8_t objnum;

    if (!obj_in_inv(s, OBJ_AXE)) {
        dun_println("\r\030have\r(hing\r1can use\r\033break things.");
        return;
    }
    if (!std_obj(obj, toks, &objnum)) return;

    if (obj_in_inv(s, objnum)) {
        dun_println(
"\r\030take\r+object\r \r\024r h\r\022s\r.swing\r+axe\r\rUnfortunately,\r1miss\n\r\027object\r.slice\r\nf\rJh\r\022\r\r\r\030bleed\r\033death.");
        dun_die(s, 1);
        return;
    }
    if (!obj_in_room(s, room, objnum) &&
        !(objnum < 0 && pobj_in_silent(room, objnum))) {
        dun_println("I\r[see\rA\r8");
        return;
    }
    if (objnum == (int8_t)POBJ_CABLE) {
        dun_println(
"As\r1break\r+e\r\001rnet cable, everything starts\r\033blur\r\r\r\030collapse\nfor\r\003moment,\r\026n straighten\r\037rself up.\n");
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
        dun_println("Connecti\r\025closed.");
        dun_unix_interface(s);
        return;
    }
    if (objnum < 0) {
        dun_println("\r\004r axe shatters\r\013\r\006a milli\r\025pieces.");
        inv_remove(s, OBJ_AXE);
        return;
    }
    dun_println("\r\004r axe breaks it\r\013\r\006a milli\r\025pieces.");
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
"\r\030notice\r+wax \r\025\r\024r statuette beginning\r\033melt, until it completely\nmelts\r\nf\r\r\r`left with\r\003beautiful diamond!");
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
"\r\030notice\rJfloppy disk beginning\r\033melt\r\rAs\r1grab for it,\r\026\ndisk bursts\r\013\r\006flames\rFdisintegrates.");
            inv_remove(s, OBJ_FLOPPY);
            room_obj_remove(s, room, OBJ_FLOPPY);
            s->floppy_in_pc = FALSE;
        }
    } else if (level == 4) {
        dun_println("As\r+dial clicks\r\013\r\006place,\r1immediately burst\r\013\r\006flames.");
        dun_die(s, 1);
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
        dun_println("I\r[see\rA\r8");
        return;
    }
    if (objnum != (int8_t)POBJ_DIAL) {
        dun_println("\ruturn\r3.");
        return;
    }

    direction = toks[2];
    if (!direction ||
        (dun_stricmp(direction, "clockwise") != 0 &&
         dun_stricmp(direction, "counterclockwise") != 0)) {
        dun_println("\r\030must\r\013dicate clockwise or counterclockwise.");
        return;
    }

    if (dun_stricmp(direction, "clockwise") == 0) {
        s->sauna_level++;
    } else {
        if (s->sauna_level == 0) {
            dun_println("\r\021 dial will\r( turn fur\r\001r\r \r6direction.");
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
        dun_println("I\r[see\rA\r8");
        return;
    }
    if (objnum != (int8_t)POBJ_BUTTON && objnum != (int8_t)POBJ_SWITCH) {
        dun_print("\ru");
        dun_print(toks[0]);
        dun_println("\r3.");
        return;
    }
    if (objnum == (int8_t)POBJ_BUTTON) {
        dun_println(
"As\r1press\r+button,\r1notice\r\003\r\\way open up, but\nas\r1release it,\r+\r\\way closes.");
    } else {
        if (s->black) {
            dun_println("\r\021 butt\r\025\r\anow\reoff position.");
            s->black = FALSE;
        } else {
            dun_println("\r\021 butt\r\025\r\anow\re\r\025position.");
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
        dun_println("\rlnothing\r0 \r\025which\r1could type.");
        return;
    }
    if (!s->cpu_in_computer) {
        dun_println("\r\030type\rikeyboard, but\rJcharacters do\r( even echo.");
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
        dun_println("\rWnot drive when\r1\r\t\r*\r\016a vehicle.");
        return;
    }
    dun_println("To drive while\r1\r\035\rTbus, just give\r\003direction.");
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
        dun_println("I see\r\023 water!");
        return;
    }
    if (!obj_in_inv(s, OBJ_LIFE)) {
        dun_println(
"\r\030dive\rewater\rF\r\014first\r(ice it\r\032quite cold\r\r\r\030\r\001n\nstart\r\033get used\r\033it as\r1realize\rA\r\024 never really learned how\n\r\006swim.");
        dun_die(s, 1);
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
        dun_println("\rudo\rA\r\031,\r[even bo\r\001r trying.");
        return;
    }
    if (!s->gottago) {
        dun_println("I'm afraid\r1do\r*have\r\033go\r\023w.");
        return;
    }
    dun_println("Th\r\014was refreshing.");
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
        dun_println("I see\r(hing\r\033flush.");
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
"\r\030try\r\033go\r\033sleep while st\r\022ing up\r0, but\r''t seem\r\033do it.");
        return;
    }
    s->gottago = TRUE;
    dun_println(
"As so\r\025as\r1start\r\033doze\r\nf\r1beg\r\016dreaming\r\r\r\030see images\r\n\nworkers digging caves, slaving\rehumid heat\rBn\r1see\r\037rself\nas one\rYse workers\r\rWhile\r\023 one\r\032looking,\r1leave\r+group\n\r!walk\r\013\r\006a\r;\rB\r;\r\032b\r\035except for\r\003horseshoe\nshaped piece\r\036stone\recenter\r\r\r\030see\r\037rself digging\r\003hole\r\013\n\r\027ground,\r\026n putting some kind\r\036treasure\r it\rFfilling\r+hole\nwith dirt again\r\rAfter this,\r1immediately wake up.");
}

/* ------------------------------------------------------------------ */
/* verb_power                                                           */
/* ------------------------------------------------------------------ */

void verb_power(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    if ((int)(uint8_t)s->current_room != ROOM_PC_AREA) {
        dun_println("Th\r\014operati\r\025\r\anot applicable\rD");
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
        dun_println("I\r[believe\r\017yone asked\r1anything.");
        return;
    }
    if (!toks[1]) {
        dun_println("\r\030must give\r+answer\risame line.");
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
            dun_println("Th\r\014answer\r\032incorrect.");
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
        dun_println("Th\r\014answer\r\032incorrect.");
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
    dun_println("Th\r\014answer\r\032incorrect.");
}

/* ------------------------------------------------------------------ */
/* verb_die                                                             */
/* ------------------------------------------------------------------ */

void verb_die(struct game_state *s, int8_t obj, char **toks)
{
    (void)obj;
    (void)toks;
    dun_die(s, 0);
}
