/*
 * dun_data.c - All static (ROM-able) game data for dunnet
 * Ported from GNU Emacs dunnet.el by Ron Schnell
 */

#include <ctype.h>
#include <stddef.h>
#include "dun_data.h"

/* Shorthands used in rooms[] initializer */
#define N  ROOM_NONE
#define S  ROOM_SPECIAL
#define E  OBJ_EMPTY
#define SP (int8_t)OBJ_SPECIAL

/*
 * rooms[] - one entry per room.
 *
 * Field order: name, full_desc,
 *   exits[12] (N S E W NE SE NW SW UP DN IN OT),
 *   silent[4] (OBJ_EMPTY-terminated),
 *   init_objs[8] (OBJ_EMPTY-terminated),
 *   diggable, always_lit
 */
const struct room_def rooms[NUM_ROOMS] = {

/* 0: Treasure room */
{
	"Treasure room",
	"\r\247treasure\rC\r\017A door\rnout\r\237.",
	{ 96, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 1: Dead end */
{
	"Dead end",
	"\r\210a dead\r\207dirt road\rP road goes\r\227.\nI\rJdistance\r<can see\rQit will eventually fork\r\016f\rP\ntrees\r6\r2very tall royal palms\rV\r\002y\r2spaced equidistant\nfrom each o\r\002r.",
	{ N, N, 2, N, N, N, N, N, N, N, N, N },
	{ POBJ_TREE, POBJ_COCONUT, E, E },
	{ OBJ_SHOVEL, E, E, E, E, E, E, E },
	E,
	1
},

/* 2: E/W Dirt road */
{
	"E/W Dirt road",
	"\rq\ricontinuati\r\031\r\022a dirt road\r\177\r!more trees on\nboth sides\r\"\r\030\rP road continues\r\227\r9west.",
	{ N, N, 3, 1, N, N, N, N, N, N, N, N },
	{ POBJ_TREE, POBJ_COCONUT, E, E },
	{ POBJ_BOULDER, E, E, E, E, E, E, E },
	E,
	1
},

/* 3: Fork */
{
	"Fork",
	"\r\210a fork\r\"two\r{s, one\r\237east\rVone\ra\n\r?east\rP ground\r6 seems very soft. \rp also go back west.",
	{ N, N, N, 2, 4, 6, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	OBJ_CPU,
	1
},

/* 4: NE/SW road */
{
	"NE/SW road",
	"\rq\r\031a\rNeast/\r?west road.",
	{ N, N, N, N, 5, N, N, 3, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 5: Building front */
{
	"Building front",
	"\r\245end\r|road\r\243build\r\027\r#front\r\"\r\030\n\r\224east\rV\r\033road\rnback\r\234west.",
	{ N, N, N, N, S, N, N, 4, N, N, S, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 6: SE/NW road */
{
	"SE/NW road",
	"\rq\r\031a\rTeast/\r=west road.",
	{ N, N, N, N, N, 7, 3, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_FOOD, E, E, E, E, E, E, E },
	E,
	1
},

/* 7: Bear hangout */
{
	"Bear hangout",
	"\rqst\r\026\r\027\rtend\r]road\r\017A\r{\rnback\ra\n\r=west.",
	{ N, N, N, N, N, S, 6, 27, N, N, N, N },
	{ E, E, E, E },
	{ POBJ_BEAR, E, E, E, E, E, E, E },
	E,
	1
},

/* 8: Old Building hallway */
{
	"Old Building hallway",
	"\r\247hallway\r\"an old build\r\027\r\177\r!\r.s\r\227\n\r%west\rVdoors\rB\r\027\r\230\r=\r9\r?.",
	{ S, 5, 9, 10, N, N, N, 5, N, N, N, 5 },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 9: Mailroom */
{
	"Mailroom",
	"\r\232mail\r.\r\177\r!many bins w\r3\r\033mail\r\036usually\nkept\rP exi\rD\r`west.",
	{ N, N, N, 8, N, N, N, N, N, N, N, N },
	{ POBJ_BIN, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 10: Computer room */
{
	"Computer room",
	"\r\232computer\rC\r\017It seems like most\r|equipment has\nbeen removed\r\243VAX 11/780\r#front\r\"\r\030, however, with\none\r|cabinets wide open\r\017A sign\rzfront\r|machine\nsays: Th\r\nVAX\r\036named 'pokey'\r,o type\rzconsole, use\r\032\n'type' comm\r\026\rP exi\rD\r`east.",
	{ N, N, 8, N, N, N, N, N, N, N, N, N },
	{ POBJ_COMPUTER, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	1
},

/* 11: Meadow */
{
	"Meadow",
	"\r\232meadow\rwback\r\"an old build\r\027\r\017A small path\rZ\n\r`west\rVa door\rn\r\223.",
	{ N, 8, N, 58, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_LAMP, OBJ_LICENSE, OBJ_SILVER, E, E, E, E, E },
	E,
	1
},

/* 12: Receiving room */
{
	"Receiving room",
	"\r\232round, stone\rC with\r\005door\r\227\rv\n\r:sign\rzwall\rQreads: 'receiv\r\027\rC'.",
	{ N, N, 13, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 13: Northbound Hallway */
{
	"Northbound Hallway",
	"\r\264a hallway\rQ\r0s\r\237\rv\n\r!\r.s\r\227\r9west.",
	{ 15, N, 14, 12, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 14: Sauna */
{
	"Sauna",
	"\r\232sauna\r\221noth\r\027\rw\r. except for\r\005dial\n\riwall\r\017A door\rnout\r west.",
	{ N, N, N, 13, N, N, N, N, N, N, N, N },
	{ POBJ_DIAL, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 15: End of N/S Hallway */
{
	"End of N/S Hallway",
	"\r\245end\r]\r=/\rXhallway\r\017\rp go back\r\234,\nor\r\016f\r a\rC\r\227.",
	{ N, 13, 16, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 16: Weight room */
{
	"Weight room",
	"\r\220n old weight\rC\r\017All\r|equipmen\rDei\r\002r destroyed\nor completely broken\r\243door\r\230west\rV\r\002r\rdladder\n\r0\r\027 down\r\005hole\rwfloor.",
	{ N, N, N, 15, N, N, N, N, N, 17, 16, N },
	{ POBJ_LADDER, E, E, E },
	{ OBJ_WEIGHT, OBJ_LIFE, E, E, E, E, E, E },
	E,
	0
},

/* 17: Maze button room */
{
	"Maze button room",
	"\r\232maze\r\"twisty little\r{s, all alike.\n\r\211butt\r\031\riground\rO",
	{ N, N, 17, 17, 17, 17, S, 17, S, 17, N, N },
	{ POBJ_BUTTON, POBJ_LADDER, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 18: Maze */
{
	"Maze",
	"\r\232maze\r\"little twisty\r{s, all alike.",
	{ 18, 18, 18, 18, 18, N, 18, 18, 19, 18, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 19: Maze (thirsty) */
{
	"Maze",
	"\r\232maze\r\"thirsty little\r{s, all alike.",
	{ N, 18, 18, 19, 19, 20, 19, 19, N, 18, N, N },
	{ E, E, E, E },
	{ OBJ_RMS, OBJ_FLOPPY, E, E, E, E, E, E },
	E,
	0
},

/* 20: Maze (twenty) */
{
	"Maze",
	"\r\232maze\r\"twenty little\r{s, all alike.",
	{ N, N, N, 18, N, N, N, N, N, 21, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 21: Maze (daze) */
{
	"Maze",
	"\r\232daze\r\"twisty little\r{s, all alike.",
	{ N, N, N, N, N, 20, 22, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 22: Maze (cabbages) */
{
	"Maze",
	"\r\232maze\r\"twisty little cabbages, all alike.",
	{ 18, 18, 18, 18, 16, 18, 23, 18, 18, 18, 18, 18 },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 23: Reception area */
{
	"Reception area",
	"\r\232recepti\r\031\r\014a for\r\005health\r9fitness center\rP place\nappears\r have been recently ransacked\rVnoth\r\027\r\036left\r\213\na door\r\230\r?\rVa crawlspace\r\234east.",
	{ N, S, N, N, N, 19, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 24: Health Club front */
{
	"Health Club front",
	"\rqoutside\r\005large build\r\027\r\237 which used\r be\r\005health\n\r%fitness center\r\017A road\rn\r\223.",
	{ 23, 25, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 25: Lakefront North */
{
	"Lakefront North",
	"\r\245\r= side\r]lake\r\017O\rJo\r\002r side\r<can see\na road which\rn\r\ta cave\rP water appears very deep.",
	{ 24, S, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_LAKE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 26: Lakefront South */
{
	"Lakefront South",
	"\r\254side\r]lake\r\017A road goes\r\234.",
	{ S, 28, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_LAKE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 27: Hidden area */
{
	"Hidden area",
	"\r\232well-hidden\r\037a\r\016f\rsside\r]road\r\017Back\ra\n\r=east\r\001rough\r1brush\r<can see\r1bear hangout.",
	{ N, N, N, N, 7, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_EMERALD, E, E, E, E, E, E, E },
	E,
	1
},

/* 28: Cave Entrance */
{
	"Cave Entrance",
	"\r\023 entrance\r a cav\r5\r\223\r,o\r\205,\r\005road\rZ\ntowards\r\005deep lake\r\017O\rJground nearby\r\032r\rdchute, with\r\005sign\n\rAsays 'put treasures\r6 for points'.",
	{ 26, S, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_CHUTE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 29: Misty Room */
{
	"Misty Room",
	"\r\232misty, humid\rC carved\r\r\r\ta mountain.\nTo\r\215\r\n\r\033remains\r]rockslide\r,o\r\200,\r\005small\n\rk\rnaway\r\r\r`darkness.",
	{ N, N, 30, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_GOLD, E, E, E, E, E, E, E },
	E,
	0
},

/* 30: Cave E/W passage */
{
	"Cave E/W passage",
	"\r\220n east/west\r{way\rP walls\r6\r2made\r\016\nmulticolored rock\r9\r!quite beautiful.",
	{ N, N, 31, 29, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 31: N/S/W Junction */
{
	"N/S/W Junction",
	"\r\245juncti\r\031\r\022two\r{s. One goes\r\225\rF\n\r\033o\r\002r goes west.",
	{ 32, 33, N, 30, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 32: North end of cave passage */
{
	"North end of cave passage",
	"\r\245\r=\r\207\r=/\rX\rkway\r\177\r!stairs\n\r0\r\027 down from\rO \rg\r(lso\r\005door\rB\r\027 west.",
	{ N, 31, N, S, N, N, N, N, N, 34, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 33: South end of cave passage */
{
	"South end of cave passage",
	"\r\264a\r\236\rkway\r\243hole\n\refloor\r6,\r\r\r\twhich\r<could probably fit.",
	{ 31, N, N, N, N, N, N, N, N, 35, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 34: Bedroom */
{
	"Bedroom",
	"\r\212wh\r\020appears\r be\r\005worker's bed\r.\r\243queen-\nsized bed\rwmiddle\r|\r.\rVa paint\r\027 hang\r\027\rh\nwall\r\017A door\rn\r\tano\r\002r\rC\r\234\rVstairways\n\r0 up\r9down.",
	{ N, 35, N, N, N, N, N, N, 32, 37, N, N },
	{ POBJ_PAINTING, POBJ_BED, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 35: Bathroom */
{
	"Bathroom",
	"\r\232bath\r. built for workers\rwcave\r\233\nurinal hang\r\027\rzwall\rVsome exposed pipes\rzopposite\nwall w\r3a sink used\r be\r,o\r\215\r:bed\r..",
	{ 34, N, N, N, N, N, N, N, N, N, N, N },
	{ POBJ_URINAL, POBJ_PIPES, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 36: Urinal (internal marker room, player never sees this) */
{
	"Urinal",
	"Th\r\n\r:marker for\r1urinal\r\017User will\r/ see\r\001is, but it\n\r:\r.\rQcan conta\r\021objects.\r:\r.\rQcan conta\r\021objects.",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 37: NE end of NE/SW cave passage */
{
	"NE end of NE/SW cave passage",
	"\r\245\r=east\r\207\r=east/\r?west\r{way.\nStairs\rB up out\r\"sight.",
	{ N, N, N, N, N, N, N, 38, 34, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 38: NE/SW-E/W junction */
{
	"NE/SW-E/W junction",
	"\r\245juncti\r\031\r\022\r=east/\r?west\r9east/west\r{s.",
	{ N, N, 40, 41, 37, N, N, 39, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 39: SW end of NE/SW cave passage */
{
	"SW end of NE/SW cave passage",
	"\r\253west\r\207\r=east/\r?west\r{way.",
	{ N, N, N, N, 38, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 40: East end of E/W cave passage */
{
	"East end of E/W cave passage",
	"\r\245east\r\202n E/W\r{\r\177\r!stairs\rB\r\027 up\n\r\ta\rC above.",
	{ N, N, N, 38, N, N, N, N, 42, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 41: West end of E/W cave passage */
{
	"West end of E/W cave passage",
	"\r\245west\r\202n E/W\r{\r\243hole\rzground\nwhich\rndown out\r\"sight.",
	{ N, N, 38, N, N, N, N, N, N, 43, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 42: Horseshoe boulder room */
{
	"Horseshoe boulder room",
	"\r\232\r. which\r\036b\r\014, except for\r\005horseshoe shaped boulder\n\recenter\r\017Stairs\rB down from\rO",
	{ N, N, N, N, N, N, N, N, N, 40, N, N },
	{ POBJ_BOULDER, E, E, E },
	{ E, E, E, E, E, E, E, E },
	OBJ_PLATINUM,
	0
},

/* 43: Empty room */
{
	"Empty room",
	"\r\232\r. which\r\036completely empty\r\262\r=\n\r%east.",
	{ 44, N, 46, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 44: Blue room */
{
	"Blue room",
	"\r\220n empty\rC\r\017Interest\r\027ly enough,\r1stones\r#this\n\r.\r2painted blue\r\262east\r9\r?.",
	{ N, 43, 45, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 45: Yellow room */
{
	"Yellow room",
	"\r\220n empty\rC\r\017Interest\r\027ly enough,\r1stones\r#this\n\r.\r2painted yellow\r\262\rX\r%west.",
	{ N, 46, N, 44, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 46: Red room */
{
	"Red room",
	"\r\220n empty\rC\r\017Interest\r\027ly enough,\r1stones\r#th\r\n\r.\n\r!painted red\r\262west\r9\r=.",
	{ 45, N, N, 43, N, N, N, N, N, S, N, N },
	{ E, E, E, E },
	{ OBJ_TOWEL, SP, E, E, E, E, E, E },
	E,
	0
},

/* 47: Long n/s hallway */
{
	"Long n/s hallway",
	"\r\247middle\r\266",
	{ 48, 50, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 48: 3/4 north */
{
	"3/4 north",
	"\rq3/4\r|way\r\010wards\r\251a long\r\255",
	{ 49, 47, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 49: North end of long hallway */
{
	"North end of long hallway",
	"\r\245\r=\r\270 \rg\r!stairs\n\r0\r\027 upwards.",
	{ N, 48, N, N, N, N, N, N, 52, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 50: 3/4 south */
{
	"3/4 south",
	"\rq3/4\r|way\r\010wards\r\252a long\r\255",
	{ 47, 51, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 51: South end of long hallway */
{
	"South end of long hallway",
	"\r\264a long\r\255 \rg\r:hole\n\r\223.",
	{ 50, 104, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 52: Stair landing */
{
	"Stair landing",
	"\r\210a l\r\026\r\027\rWstairwell which continues up\r9down.",
	{ N, N, N, N, N, N, N, N, 53, 49, N, N },
	{ E, E, E, E },
	{ POBJ_BOX, E, E, E, E, E, E, E },
	E,
	0
},

/* 53: Up/down staircase */
{
	"Up/down staircase",
	"\r\245continuati\r\031\r\022an up/down staircase.",
	{ N, N, N, N, N, N, N, N, 54, 52, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 54: Top of staircase. */
{
	"Top of staircase.",
	"\r\245top\r]staircase\rB\r\027 down\r\017A crawlway\rnoff\n\r\224east.",
	{ N, N, N, N, 55, N, N, N, N, 53, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 55: NE crawlway */
{
	"NE crawlway",
	"\r\232crawlway\rQ\r0s\rNeast or\rTwest.",
	{ N, N, N, N, 56, N, N, 54, N, N, N, 54 },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 56: Small crawlspace */
{
	"Small crawlspace",
	"\r\232small crawlspace\r\243hole\rwground\r6\rF\na small\r{ back\r\234west.",
	{ N, N, N, N, N, N, N, 55, N, 31, N, N },
	{ E, E, E, E },
	{ OBJ_AXE, E, E, E, E, E, E, E },
	E,
	0
},

/* 57: Gamma computing center */
{
	"Gamma computing center",
	"\r\247Gamma Comput\r\027 Center\r\017An IBM 3090/600s\r\036whirr\r\027\naway\r#\r@ \rg\r(n e\r\002rnet cable com\r\027 out\r\"one\r|units,\n\r%go\r\027\r\001rough\r1ceil\r\027\r\221no console\r6 \r\031which\r$\ncould type.",
	{ N, N, 32, N, N, N, N, N, N, N, N, N },
	{ POBJ_COMPUTER, POBJ_CABLE, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 58: Post office */
{
	"Post office",
	"\rqnear\r1remains\r]post\r\016fice\r\243mail drop\rh\nface\r|build\r\027, but\r<cannot see w\r3it\rZ\r\017A path\rZ\nback\r\227\rVa road\rn\r\224.",
	{ 59, N, 11, N, N, N, N, N, N, N, S, S },
	{ POBJ_MAIL, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 59: Main-Maple intersection */
{
	"Main-Maple intersection",
	"\r\265Ma\r\021Street\r9Maple Ave\r\017Ma\r\021street\nruns\rN\r9\r?\rVMaple Ave runs east\r\016f\r\r\r`distance.\nIf\r<look\rN\r9east\r<can see many\r\235s, but all\r\016\n\r\033build\r\027s\rQused\r st\r%\r\203gone\r\017Noth\r\027 remains except\nstreet signs.\n\r\211road\r\237west\rB\r\027\r a gate\rQguards\r\005build\r\027.",
	{ 60, 58, 63, N, N, N, S, N, N, N, S, S },
	{ POBJ_GATE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 60: Main-Oaktree intersection */
{
	"Main-Oaktree intersection",
	"\r\265Ma\r\021Street\r9\r\033west\rxOaktree Ave.",
	{ 61, 59, 64, N, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 61: Main-Vermont intersection */
{
	"Main-Vermont intersection",
	"\r\265Ma\r\021Street\r9\r\033west\rxVermont Ave.",
	{ 62, 60, 65, N, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 62: Main-Sycamore intersection */
{
	"Main-Sycamore intersection",
	"\r\245\r=\rxMa\r\021Street\rtwest\rxSycamore Ave.",
	{ N, 61, 66, N, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 63: First-Maple intersection */
{
	"First-Maple intersection",
	"\r\264First\ry\r\020Maple Ave.",
	{ 64, N, 67, 59, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 64: First-Oaktree intersection */
{
	"First-Oaktree intersection",
	"\r\265First\r\226Oaktree Ave.",
	{ 65, 63, 68, 60, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 65: First-Vermont intersection */
{
	"First-Vermont intersection",
	"\r\265First\r\226Vermont Ave.",
	{ 66, 64, 69, 61, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 66: First-Sycamore intersection */
{
	"First-Sycamore intersection",
	"\r\245\r=\rxFirst\ry\r\020Sycamore Ave.",
	{ N, 65, 70, 62, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 67: Second-Maple intersection */
{
	"Second-Maple intersection",
	"\r\264Second\ry\r\020Maple Ave.",
	{ 68, N, 71, 63, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 68: Second-Oaktree intersection */
{
	"Second-Oaktree intersection",
	"\r\265Second\r\226Oaktree Ave.",
	{ 69, 67, 72, 64, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 69: Second-Vermont intersection */
{
	"Second-Vermont intersection",
	"\r\265Second\r\226Vermont Ave.",
	{ 70, 68, 73, 65, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 70: Second-Sycamore intersection */
{
	"Second-Sycamore intersection",
	"\r\245\r=\rxSecond\ry\r\020Sycamore Ave.",
	{ N, 69, 74, 66, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 71: Third-Maple intersection */
{
	"Third-Maple intersection",
	"\r\264Third\ry\r\020Maple Ave.",
	{ 72, N, 75, 67, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 72: Third-Oaktree intersection */
{
	"Third-Oaktree intersection",
	"\r\265Third\r\226Oaktree Ave.",
	{ 73, 71, 76, 68, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 73: Third-Vermont intersection */
{
	"Third-Vermont intersection",
	"\r\265Third\r\226Vermont Ave.",
	{ 74, 72, 77, 69, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 74: Third-Sycamore intersection */
{
	"Third-Sycamore intersection",
	"\r\245\r=\rxThird\ry\r\020Sycamore Ave.",
	{ N, 73, 78, 70, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 75: Fourth-Maple intersection */
{
	"Fourth-Maple intersection",
	"\r\264Fourth\ry\r\020Maple Ave.",
	{ 76, N, 79, 71, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 76: Fourth-Oaktree intersection */
{
	"Fourth-Oaktree intersection",
	"\r\265Fourth\r\226Oaktree Ave.",
	{ 77, 75, 80, 72, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 77: Fourth-Vermont intersection */
{
	"Fourth-Vermont intersection",
	"\r\265Fourth\r\226Vermont Ave.",
	{ 78, 76, 81, 73, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	1
},

/* 78: Fourth-Sycamore intersection */
{
	"Fourth-Sycamore intersection",
	"\r\245\r=\rxFourth\ry\r\020Sycamore Ave.",
	{ N, 77, 82, 74, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 79: Fifth-Maple intersection */
{
	"Fifth-Maple intersection",
	"\r\264Fifth\ry\rbeast\rxMaple Ave.",
	{ 80, N, N, 75, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 80: Fifth-Oaktree intersection */
{
	"Fifth-Oaktree intersection",
	"\r\265Fifth\r\226\r\033east\rxOaktree Ave.\n\r\211cliff\r\016f\r\227.",
	{ 81, 79, S, 76, N, N, N, N, N, N, S, S },
	{ POBJ_CLIFF, E, E, E },
	{ OBJ_COINS, E, E, E, E, E, E, E },
	E,
	1
},

/* 81: Fifth-Vermont intersection */
{
	"Fifth-Vermont intersection",
	"\r\265Fifth\r\226\r\033east\rxVermont Ave.",
	{ 82, 80, N, 77, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 82: Fifth-Sycamore intersection */
{
	"Fifth-Sycamore intersection",
	"\r\245\r=\rxFifth\r\226\r\033east\rxSycamore Ave.",
	{ N, 81, N, 78, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ POBJ_BUS, E, E, E, E, E, E, E },
	E,
	1
},

/* 83: Museum entrance */
{
	"Museum entrance",
	"\r\212front\r|Museum\r\"Natural History\r\017A door\rninto\n\r\033build\r\027\r\237\rVa road\rn\r\223east.",
	{ 84, N, N, N, N, 59, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 84: Museum lobby */
{
	"Museum lobby",
	"\r\247ma\r\021lobby for\r1Museum\r\"Natural History\r\017I\rJcenter\n\rm\r.\r\036\r\033huge skelet\r\031\r\022a dinosaur\r\260\n\rX\r%east.",
	{ N, 83, 85, N, N, N, N, N, N, N, N, N },
	{ POBJ_DINOSAUR, E, E, E },
	{ OBJ_BONE, E, E, E, E, E, E, E },
	E,
	0
},

/* 85: Geological display */
{
	"Geological display",
	"\r\247geological display\r\017All\r|objects\rQused\r\010\nbe \r\031display\r2miss\r\027\r\177\r!\r.s\r\227, west\rF\n\r=.",
	{ 86, N, 87, 84, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 86: Marine life area */
{
	"Marine life area",
	"\r\247marine life\r\037a\rP\rC\r\036filled with fish tanks,\nwhich\r2filled with dead fish\rQhave app\r\014ntly died due\r\010\nstarvation\r\262\rX\r%east.",
	{ N, 85, 88, N, N, N, N, N, N, N, N, N },
	{ POBJ_FISH, POBJ_TANKS, E, E },
	{ OBJ_JAR, SP, OBJ_RUBY, E, E, E, E, E },
	E,
	0
},

/* 87: Maintenance room */
{
	"Maintenance room",
	"\r\212some sort\r\"maintenance\rC for\r1museum\r\233\nswitch\rzwall labeled 'BL'\r\177\r!doors\rswest\r9\r=.",
	{ 88, N, N, 85, N, N, N, N, N, N, N, N },
	{ POBJ_SWITCH, E, E, E },
	{ OBJ_NITRIC, E, E, E, E, E, E, E },
	E,
	0
},

/* 88: Classroom */
{
	"Classroom",
	"\r\232class\r. w\r3school children were taught about natural\nhistory\r\017O\rJblackboard\r\036written, 'No children allowed downstairs.'\n\r\211door\r\227 with\r\024 'exit' sign \r\031it\r\233no\r\002r\ndoor\rswest.",
	{ N, 87, S, 86, N, N, N, N, N, N, N, N },
	{ POBJ_BLACKBOARD, E, E, E },
	{ OBJ_GLYCERINE, E, E, E, E, E, E, E },
	E,
	0
},

/* 89: Vermont station */
{
	"Vermont station",
	"\r\245Vermont St. subway station\r\017A tra\r\021\r\nsitt\r\027\r6 wait\r\027.",
	{ N, N, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_TRAIN, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 90: Museum station */
{
	"Museum station",
	"\r\245Museum subway stop\r\017A\r{\rnoff\r\237.",
	{ 91, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 91: N/S tunnel */
{
	"N/S tunnel",
	"\r\232\r=/\rXtunnel.",
	{ 92, 90, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 92: North end of N/S tunnel */
{
	"North end of N/S tunnel",
	"\r\245\r=\r\207\r=/\rXtunnel\r\017Stairs\rB up\r'\ndown from\rO \rg\r:garbage disposal\rO",
	{ N, 91, N, N, N, N, N, N, 93, 94, N, N },
	{ POBJ_DISPOSAL, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 93: Top of subway stairs */
{
	"Top of subway stairs",
	"\r\245top\r\"some stairs near\r1subway station\r\213\na door\rswest.",
	{ N, N, N, 88, N, N, N, N, N, 92, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 94: Bottom of subway stairs */
{
	"Bottom of subway stairs",
	"\r\245bottom\r\"some stairs near\r1subway station\r\213\na\rC\r\237east.",
	{ N, N, N, N, 95, N, N, N, 92, N, N, N },
	{ E, E, E, E },
	{ OBJ_AMETHYST, E, E, E, E, E, E, E },
	E,
	0
},

/* 95: Endgame computer room */
{
	"Endgame computer room",
	"\r\220no\r\002r computer\rC\r\243computer\r#\r3larger\nthan\r<have ever seen\r\017It has\r\025 manufacturers name \r\031it, but it\ndoes\r^a sign\rQsays: Th\r\nmachine's nam\r5'endgame'\rP\nexi\rD\r\223west\r\221no console\r6 \r\031which\r<could\ntype.",
	{ N, N, N, N, N, N, N, 94, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 96: Endgame N/S hallway */
{
	"Endgame N/S hallway",
	"\r\232\r=/\rXhallway.",
	{ 97, 0, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 97: Question room 1 */
{
	"Question room 1",
	"\r\034have reached\r\005questi\r\031\r.\r\017\r\034must\r\024swer\r\005questi\r\031correctly\r\r\norder\r get by\r\017Use\r1'answer' comm\r%\r\tanswer\r1question.order\r get by\r\017Use\r1'answer' comm\r%\r\tanswer\r1question.",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 98: Endgame N/S hallway */
{
	"Endgame N/S hallway",
	"\r\232\r=/\rXhallway.",
	{ 99, 97, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 99: Question room 2 */
{
	"Question room 2",
	"\r\232second questi\r\031\r..",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 100: Endgame N/S hallway */
{
	"Endgame N/S hallway",
	"\r\232\r=/\rXhallway.",
	{ 101, 99, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 101: Question room 3 */
{
	"Question room 3",
	"\r\232third questi\r\031\r..",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 102: Endgame treasure room */
{
	"Endgame treasure room",
	"\r\247endgame treasure\rC\r\017A door\rnout\r\237\rF\na hallway\rn\r\223.",
	{ 103, 101, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 103: Winner's room */
{
	"Winner's room",
	"\r\247winner's\rC\r\017A door\rnback\r\234.",
	{ N, 102, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_MONA, E, E, E, E, E, E, E },
	E,
	0
},

/* 104: PC area */
{
	"PC area",
	"\r\034have reached\r\005dead end\r\243PC\rzfloor\rO  Above\ni\rDa sign\rQreads:\n\a7Type\r1'reset' comm\r%\r)ype\rzPC.\nA hole\rn\r=.",
	{ 51, N, N, N, N, N, N, N, N, N, N, N },
	{ POBJ_PC, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
}

};

#undef N
#undef S
#undef E
#undef SP

/*
 * room_short_name - derive unix short name from rooms[room].name.
 *
 * Rule: lowercase all chars; ' ' and '/' become '-'.
 */
void room_short_name(int room, char *buf, int buflen)
{
	const char *src = rooms[room].name;
	int i = 0;

	while (*src && i < buflen - 1) {
		char c = *src++;

		if (c == ' ' || c == '/')
			buf[i++] = '-';
		else
			buf[i++] = (char)tolower((unsigned char)c);
	}
	buf[i] = '\0';
}

/*
 * objs[] - one entry per regular (takeable) object, index 0..NUM_OBJS-1.
 *
 * Field order: stem, inv_msg, room_msg, phys_desc, weight, pts
 *
 * room_msg = NULL means derive at runtime:
 *   "There is " + tolower(inv_msg[0]) + inv_msg[1:] + " here."
 * This applies to the 10 objects where inv_msg lowercased yields the
 * correct room description.  The remaining 18 differ (e.g. the room
 * description adds adjectives like "shimmering" or "jewel-encrusted"
 * that are absent from the short inventory name) and need explicit text.
 */
const struct obj_def objs[NUM_OBJS] = {

/* OBJ_SHOVEL */
{
	"shovel",
	"A shovel",
	"\r\211shovel\rO",
	"I\rDa\r\025rmal shovel with\r\005price tag attached\rQsays $19.99.",
	2,
	0
},

/* OBJ_LAMP */
{
	"lamp",
	"A lamp",
	"\r\211lamp nearby.",
	"\r\023 lamp\r\036h\r\026-crafted by Geppetto.",
	1,
	0
},

/* OBJ_CPU */
{
	"cpu",
	"A computer board",
	"\r\211CPU card\rO",
	"\r\023 CPU board has\r\005VAX chip \r\031it\r\017It seems\r have\n2 Megabytes\r\"RAM onboard.",
	1,
	0
},

/* OBJ_FOOD */
{
	"food",
	"Some food",
	"\r}some food\rO",
	"It looks like some kind\r\"meat\r\017Smells pretty bad.",
	1,
	0
},

/* OBJ_KEY */
{
	"key",
	"A brass key",
	"\r\211shiny brass key\rO",
	NULL,
	1,
	0
},

/* OBJ_PAPER */
{
	"paper",
	"A slip of paper",
	"\r\211slip\r\"paper\rO",
	"\r\023 paper says: Don't forget\r;ype 'help' for help\r\017Also, remember\nth\r\nword: 'worms'",
	0,
	0
},

/* OBJ_RMS */
{
	"rms",
	"An RMS statuette",
	"\r\211wax statuette\r\"Richard Stallman\rO",
	"\r\023 statuett\r5\rmlikeness\r\"Richard Stallman,\r1author\rj\nfamous EMACS editor\r\017\r\034notice\rQ\r\003\r\nnot wear\r\027\r\024y shoes.",
	2,
	0
},

/* OBJ_DIAMOND */
{
	"diamond",
	"A diamond",
	"\r\211shimmer\r\027 diamond\rO",
	NULL,
	2,
	10
},

/* OBJ_WEIGHT */
{
	"weight",
	"A weight",
	"\r\21110 pound weight\rO",
	"\r\034observe\rQ\r\033weigh\rDheavy.",
	10,
	0
},

/* OBJ_LIFE */
{
	"preserver",
	"A life preserver",
	"\r\211life preserver\rO",
	"It says S. S. Minnow.",
	3,
	0
},

/* OBJ_EMERALD */
{
	"bracelet",
	"A bracelet",
	"\r\204n emerald bracelet\rO",
	NULL,
	1,
	10
},

/* OBJ_GOLD */
{
	"gold",
	"A gold bar",
	"\r\211gold bar\rO",
	NULL,
	1,
	10
},

/* OBJ_PLATINUM */
{
	"platinum",
	"A platinum bar",
	"\r\211platinum bar\rO",
	NULL,
	1,
	10
},

/* OBJ_TOWEL */
{
	"towel",
	"A beach towel",
	"\r\211beach\r\010wel\rzground\rO",
	"It has\r\005picture\r\"snoopy \r\031it.",
	0,
	0
},

/* OBJ_AXE */
{
	"axe",
	"An axe",
	"\r\204n axe\rO",
	NULL,
	1,
	0
},

/* OBJ_SILVER */
{
	"silver",
	"A silver bar",
	"\r\211silver bar\rO",
	NULL,
	1,
	10
},

/* OBJ_LICENSE */
{
	"license",
	"A license",
	"\r\211bus driver's license\rO",
	"It has\r\\picture \r\031it!",
	0,
	0
},

/* OBJ_COINS */
{
	"coins",
	"Some valuable coins",
	"\rH\r!some valuable coins\rO",
	"\r\023y\r2old coins from\r119th century.",
	1,
	10
},

/* OBJ_EGG */
{
	"egg",
	"A valuable egg",
	"\r\211jewel-encrusted egg\rO",
	"I\rDa valuable Fabrege egg.",
	1,
	10
},

/* OBJ_JAR */
{
	"jar",
	"A glass jar",
	"\r\211glass jar\rO",
	"I\rDa pla\r\021glass jar.",
	1,
	0
},

/* OBJ_BONE */
{
	"bone",
	"A bone",
	"\r\211dinosaur bone\rO",
	NULL,
	1,
	0
},

/* OBJ_NITRIC */
{
	"nitric",
	"Some nitric acid",
	"\r\211packet\r\"nitric acid\rO",
	NULL,
	0,
	0
},

/* OBJ_GLYCERINE */
{
	"glycerine",
	"Some glycerine",
	"\r\211packet\r\"glycerine\rO",
	NULL,
	0,
	0
},

/* OBJ_RUBY */
{
	"ruby",
	"A ruby",
	"\r\211valuable ruby\rO",
	NULL,
	2,
	10
},

/* OBJ_AMETHYST */
{
	"amethyst",
	"An amethyst",
	"\r\211valuable amethyst\rO",
	NULL,
	2,
	10
},

/* OBJ_MONA */
{
	"mona",
	"The Mona Lisa",
	"\r\023 Mona Lisa\r\036\r@",
	NULL,
	1,
	10
},

/* OBJ_BILL */
{
	"bill",
	"A $100 bill",
	"\r\211100 dollar bill\rO",
	NULL,
	0,
	10
},

/* OBJ_FLOPPY */
{
	"floppy",
	"A floppy disk",
	"\r\211floppy disk\rO",
	NULL,
	0,
	0
}

};

/*
 * obj_file_name - write "{stem}.o" for object obj into buf.
 */
void obj_file_name(int obj, char *buf, int buflen)
{
	const char *stem = objs[obj].stem;
	int i = 0;

	if (buflen < 3) {
		if (buflen > 0)
			buf[0] = '\0';
		return;
	}
	while (*stem && i < buflen - 3)
		buf[i++] = *stem++;
	buf[i++] = '.';
	buf[i++] = 'o';
	buf[i]   = '\0';
}

/*
 * pobjs[] - one entry per permanent object, index by abs(pobj_id).
 * Index 0 is unused; index 1 = POBJ_BOULDER, etc.
 *
 * Field order: room_msg, exam_desc
 * NULL room_msg means no room message (silent).
 * NULL exam_desc means "I see nothing special about that."
 */
const struct pobj_def pobjs[NUM_POBJS] = {

/* 0: unused */
{
	NULL,
	NULL
},

/* 1: POBJ_BOULDER */
{
	"\r\211large boulder\rO",
	"I\rDjust\r\005boulder\r\017It cannot be moved."},

/* 2: POBJ_TREE */
{
	NULL,
	"\r\023y\r2palm trees with\r\005bountiful supply\r\"coconuts\rfm."},

/* 3: POBJ_BEAR */
{
	"\r\211ferocious bear\r6!",
	"It looks like\r\005grizzly\r me."},

/* 4: POBJ_BIN */
{
	NULL,
	"All\r|bins\r2empty\r\017Look\r\027 closely\r<can see\rQ\r\002re\n\r!names written\rtbottom\r\"each bin, but most\rjm\r\037\nfaded away so\rQ\r\030 cannot read\r\032m\r\017\rp only make out\r\001ree\nnames:\n\a9\a4Jeffrey Collier\n\a9\a4Robert Toukmond\n\a9\a4Thomas Stock\n"},

/* 5: POBJ_COMPUTER */
{
	NULL,
	NULL
},

/* 6: POBJ_PROTOPLASM */
{
	"\r\211worthless pile\r\"protoplasm\rO",
	"I\rDjust\r\005garbled mess."},

/* 7: POBJ_DIAL */
{
	NULL,
	"\r\023 dial points\r a temperature scale which has long since faded away."},

/* 8: POBJ_BUTTON */
{
	NULL,
	NULL
},

/* 9: POBJ_CHUTE */
{
	NULL,
	NULL
},

/* 10: POBJ_PAINTING */
{
	NULL,
	"I\rDa velvet paint\r\027\r\"Elv\r\nPresley\r\017It seems\r be nailed\ra\nwall\rV\r\030 cannot move it."},

/* 11: POBJ_BED */
{
	NULL,
	"I\rDa queen sized bed, with\r\005very firm mattress."},

/* 12: POBJ_URINAL */
{
	NULL,
	"\r\023 urinal\r\036very clean comp\r\014d with everyth\r\027 else\rwcave\rv\nisn't even\r\024y rust\r\017Up\r\031close examinati\r\031\r\030 realize\rQ\r\033dra\r\021\rL\nbottom\r\036miss\r\027\rV\r\002r\r5just\r\005large hole\rB\r\027 dow\r7\npipes\r\r\r\tnow\r@ \r- hol\r5too small for\r\005pers\r\031\r\tfit\r\r\rP\nflush h\r\026l\r5so clean\rQ\r\030 can see\r\\reflecti\r\031\r\021it."},

/* 13: POBJ_URINE */
{
	NULL,
	NULL
},

/* 14: POBJ_PIPES */
{
	NULL,
	NULL
},

/* 15: POBJ_BOX */
{
	"\r\211box with\r\005slit\r#it, bolted\rswall\rO",
	"\r\023 box has\r\005slit\rwtop\r\"it\rV\r\031it,\r#sloppy h\r\026writ\r\027,\r\013\nwritten: 'For key upgrade, put key\r#\r@'"},

/* 16: POBJ_CABLE */
{
	NULL,
	NULL
},

/* 17: POBJ_MAIL */
{
	NULL,
	"It says 'express mail' \r\031it."},

/* 18: POBJ_BUS */
{
	"\r\211bus\rO",
	"I\rDa 35 passenger bus with\r1company name 'mobytours' \r\031it."},

/* 19: POBJ_GATE */
{
	NULL,
	"I\rDa large metal gate\rQ\r\ntoo big\r climb over."},

/* 20: POBJ_CLIFF */
{
	NULL,
	"I\rDa HIGH cliff."},

/* 21: POBJ_DINOSAUR */
{
	NULL,
	"Unfortunately\r<do\r/ know enough about dinosaurs\r;ell very much about\nit\r\017I\rDvery big,\r\001ough."},

/* 22: POBJ_FISH */
{
	NULL,
	"\r\023 fish look like\r\032y were once quite beautiful."},

/* 23: POBJ_TANKS */
{
	NULL,
	NULL
},

/* 24: POBJ_SWITCH */
{
	NULL,
	NULL
},

/* 25: POBJ_BLACKBOARD */
{
	NULL,
	NULL
},

/* 26: POBJ_DISPOSAL */
{
	NULL,
	NULL
},

/* 27: POBJ_LADDER */
{
	NULL,
	"I\rDa\r\025rmal ladder\rQ\r\npermanently attached\rshole."},

/* 28: POBJ_TRAIN */
{
	NULL,
	"I\rDa passenger tra\r\021\rA\r\nready\r go."},

/* 29: POBJ_PC */
{
	NULL,
	"I\rDa personal computer\rQhas only one floppy disk drive."},

/* 30: POBJ_COCONUT */
{
	NULL,
	NULL
},

/* 31: unused */
{
	NULL,
	NULL
},

/* 32: POBJ_LAKE */
{
	NULL,
	NULL
}

};

/*
 * obj_name_table - word -> object id lookup.
 * Terminated by a NULL word entry.
 */
const struct obj_name_entry obj_name_table[] = {
	{ "shovel",     OBJ_SHOVEL     },
	{ "lamp",       OBJ_LAMP       },
	{ "cpu",        OBJ_CPU        },
	{ "board",      OBJ_CPU        },
	{ "card",       OBJ_CPU        },
	{ "chip",       OBJ_CPU        },
	{ "food",       OBJ_FOOD       },
	{ "key",        OBJ_KEY        },
	{ "paper",      OBJ_PAPER      },
	{ "slip",       OBJ_PAPER      },
	{ "rms",        OBJ_RMS        },
	{ "statue",     OBJ_RMS        },
	{ "statuette",  OBJ_RMS        },
	{ "stallman",   OBJ_RMS        },
	{ "diamond",    OBJ_DIAMOND    },
	{ "weight",     OBJ_WEIGHT     },
	{ "life",       OBJ_LIFE       },
	{ "preserver",  OBJ_LIFE       },
	{ "bracelet",   OBJ_EMERALD    },
	{ "emerald",    OBJ_EMERALD    },
	{ "gold",       OBJ_GOLD       },
	{ "platinum",   OBJ_PLATINUM   },
	{ "towel",      OBJ_TOWEL      },
	{ "beach",      OBJ_TOWEL      },
	{ "axe",        OBJ_AXE        },
	{ "silver",     OBJ_SILVER     },
	{ "license",    OBJ_LICENSE    },
	{ "coins",      OBJ_COINS      },
	{ "egg",        OBJ_EGG        },
	{ "jar",        OBJ_JAR        },
	{ "bone",       OBJ_BONE       },
	{ "acid",       OBJ_NITRIC     },
	{ "nitric",     OBJ_NITRIC     },
	{ "glycerine",  OBJ_GLYCERINE  },
	{ "ruby",       OBJ_RUBY       },
	{ "amethyst",   OBJ_AMETHYST   },
	{ "mona",       OBJ_MONA       },
	{ "bill",       OBJ_BILL       },
	{ "floppy",     OBJ_FLOPPY     },
	{ "disk",       OBJ_FLOPPY     },
	{ "boulder",    POBJ_BOULDER   },
	{ "tree",       POBJ_TREE      },
	{ "trees",      POBJ_TREE      },
	{ "palm",       POBJ_TREE      },
	{ "bear",       POBJ_BEAR      },
	{ "bin",        POBJ_BIN       },
	{ "bins",       POBJ_BIN       },
	{ "cabinet",    POBJ_COMPUTER  },
	{ "computer",   POBJ_COMPUTER  },
	{ "vax",        POBJ_COMPUTER  },
	{ "ibm",        POBJ_COMPUTER  },
	{ "protoplasm", POBJ_PROTOPLASM },
	{ "dial",       POBJ_DIAL      },
	{ "button",     POBJ_BUTTON    },
	{ "chute",      POBJ_CHUTE     },
	{ "painting",   POBJ_PAINTING  },
	{ "bed",        POBJ_BED       },
	{ "urinal",     POBJ_URINAL    },
	{ "urine",      POBJ_URINE     },
	{ "pipes",      POBJ_PIPES     },
	{ "pipe",       POBJ_PIPES     },
	{ "box",        POBJ_BOX       },
	{ "slit",       POBJ_BOX       },
	{ "cable",      POBJ_CABLE     },
	{ "ethernet",   POBJ_CABLE     },
	{ "mail",       POBJ_MAIL      },
	{ "drop",       POBJ_MAIL      },
	{ "bus",        POBJ_BUS       },
	{ "gate",       POBJ_GATE      },
	{ "cliff",      POBJ_CLIFF     },
	{ "skeleton",   POBJ_DINOSAUR  },
	{ "dinosaur",   POBJ_DINOSAUR  },
	{ "fish",       POBJ_FISH      },
	{ "tanks",      POBJ_TANKS     },
	{ "tank",       POBJ_TANKS     },
	{ "switch",     POBJ_SWITCH    },
	{ "blackboard", POBJ_BLACKBOARD },
	{ "disposal",   POBJ_DISPOSAL  },
	{ "garbage",    POBJ_DISPOSAL  },
	{ "ladder",     POBJ_LADDER    },
	{ "subway",     POBJ_TRAIN     },
	{ "train",      POBJ_TRAIN     },
	{ "pc",         POBJ_PC        },
	{ "drive",      POBJ_PC        },
	{ "coconut",    POBJ_COCONUT   },
	{ "coconuts",   POBJ_COCONUT   },
	{ "lake",       POBJ_LAKE      },
	{ "water",      POBJ_LAKE      },
	{ NULL,         0              }
};

const int obj_name_table_size = 84;

const char *ignore_words[] = { "the", "to", "at", NULL };
const int ignore_words_size = 3;

const struct eg_question endgame_questions[NUM_EG_QUESTIONS] = {
	{
	"Wh\r\020\r\n\r\030r password\rzmachine called 'pokey'?",
		{ "robert", NULL, NULL }
	},
	/*
	 * answer[0] is replaced at runtime with the ftp anonymous password
	 * the player typed.
	 */
	{
	"Wh\r\020password did\r<use dur\r\027\r\024onymous ftp\r gamma?",
		{ NULL, NULL, NULL }
	},
	{
	"Exclud\r\027\r1endgame, how many places\r2\r\002re w\r3\r\030 can put\ntreasures for points?",
		{ "4", "four", NULL }
	},
	{
	"Wh\r\020\r\n\r\030r log\r\021name\rz'endgame' machine?",
		{ "toukmond", NULL, NULL }
	},
	{
	"Wh\r\020\r\n\r\033ne\r\014st whole dollar\rsprice\r|shovel?",
		{ "20", "twenty", NULL }
	},
	{
	"Wh\r\020\r\n\r\033name\r|bus company serv\r\027\r1town?",
		{ "mobytours", NULL, NULL }
	},
	{
	"Give ei\r\002r\r|two last names\rwmail\r., o\r\002r\r\001an\r\\own.",
		{ "collier", "stock", NULL }
	},
	{
	"Wh\r\020carto\r\031character\r\036\ritowel?",
		{ "snoopy", NULL, NULL }
	},
	{
	"Wh\r\020\r\n\r\033last name\r|author\r\"EMACS?",
		{ "stallman", NULL, NULL }
	},
	{
	"How many megabytes\r\"memory\r\036\riCPU board for\r1Vax?",
		{ "2", NULL, NULL }
	},
	{
	"Which street\r#town\r\036named after\r\005U.S. state?",
		{ "vermont", NULL, NULL }
	},
	{
	"How many pounds did\r1weight weigh?",
		{ "ten", "10", NULL }
	},
	{
	"Name\r1STREET which runs right over\r1subway stop.",
		{ "fourth", "4", "4th" }
	},
	{
	"How many corners\r2\r\002re\r#town (exclud\r\027\r1one with\r1Post Office)?",
		{ "24", "twentyfour", "twenty-four" }
	},
	{
	"Wh\r\020type\r\"bear was hid\r\027\r\\key?",
		{ "grizzly", NULL, NULL }
	},
	{
	"Name ei\r\002r\r|two\ros\r<found by digg\r\027.",
		{ "cpu", "card", "vax" }
	},
	{
	"Wh\r\020network protocol\r\036used between pokey\r9gamma?",
		{ "tcp/ip", "ip", "tcp" }
	}
};

const char *sauna_desc[5] = {
	"I\rDnormal\rC temperature\r#\r@",
	"I\rDluke warm\r#\r@",
	"I\rDcomfortably hot\r#\r@",
	"I\rDrefresh\r\027ly hot\r#\r@",
	"\rqdead\r\025w."
};
