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
	"\r\221treasure\r;\r\rA door\r^out\r\213.",
	{ 96, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 1: Dead end */
{
	"Dead end",
	"\rwa dead\rvdirt road\rB road goes\r\205.\nIn\r+distance\r1can see\rAit will eventually fork\r\nf\rB\ntrees\r0\r,very tall royal palms\rF\r\001y\r,spaced equidistant\nfrom each o\r\001r.",
	{ N, N, 2, N, N, N, N, N, N, N, N, N },
	{ POBJ_TREE, POBJ_COCONUT, E, E },
	{ OBJ_SHOVEL, E, E, E, E, E, E, E },
	E,
	1
},

/* 2: E/W Dirt road */
{
	"E/W Dirt road",
	"\r`\rZcontinuati\r\025\r\020a dirt road\rn\r\035more trees on\nboth sides\r\036\r\024\rB road continues\r\205\r.west.",
	{ N, N, 3, 1, N, N, N, N, N, N, N, N },
	{ POBJ_TREE, POBJ_COCONUT, E, E },
	{ POBJ_BOULDER, E, E, E, E, E, E, E },
	E,
	1
},

/* 3: Fork */
{
	"Fork",
	"\rwa fork\r\036two\rjs, one\r\213east\rFone\rQ\n\r7east\rB ground\r0 seems very soft. \rW also go back west.",
	{ N, N, N, 2, 4, 6, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	OBJ_CPU,
	1
},

/* 4: NE/SW road */
{
	"NE/SW road",
	"\r`\r\025a\rCeast/\r7west road.",
	{ N, N, N, N, 5, N, N, 3, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 5: Building front */
{
	"Building front",
	"\r\217end\rkroad\r\216building\r front\r\036\r\024\n\r\202east\rF\r\027road\r^back\r\210west.",
	{ N, N, N, N, S, N, N, 4, N, N, S, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 6: SE/NW road */
{
	"SE/NW road",
	"\r`\r\025a\rHeast/\r5west road.",
	{ N, N, N, N, N, 7, 3, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_FOOD, E, E, E, E, E, E, E },
	E,
	1
},

/* 7: Bear hangout */
{
	"Bear hangout",
	"\r`st\r\022ing\rcend\r\036a road\r\rA\rj\r^back\rQ\n\r5west.",
	{ N, N, N, N, N, S, 6, 27, N, N, N, N },
	{ E, E, E, E },
	{ POBJ_BEAR, E, E, E, E, E, E, E },
	E,
	1
},

/* 8: Old Building hallway */
{
	"Old Building hallway",
	"\r\221hallway\r\036an old building\rn\r\035\r)s\r\205\n\r!west\rFdoors\r9ing out\r\213\r.\r7.",
	{ S, 5, 9, 10, N, N, N, 5, N, N, N, 5 },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 9: Mailroom */
{
	"Mailroom",
	"\r\206mail\r)\rn\r\035many bins w\r-\r\027mail\r\032usually\nkept\rB exit\r\032\rPwest.",
	{ N, N, N, 8, N, N, N, N, N, N, N, N },
	{ POBJ_BIN, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 10: Computer room */
{
	"Computer room",
	"\r\206computer\r;\r\rIt seems like most\rkequipment has\nbeen removed\r\216VAX 11/780\r front\r\036\r\024, however, with\none\rkcabinets wide open\r\rA sign\rifront\rkmachine\nsays: Th\r\aVAX\r\032named 'pokey'\r\rTo type\riconsole, use\r\026\n'type' comm\r\022\rB exit\r\032\rPeast.",
	{ N, N, 8, N, N, N, N, N, N, N, N, N },
	{ POBJ_COMPUTER, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	1
},

/* 11: Meadow */
{
	"Meadow",
	"\r\206meadow\reback\r\036an old building\r\rA small path\rO\n\rPwest\rFa door\r^\r\201.",
	{ N, 8, N, 58, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_LAMP, OBJ_LICENSE, OBJ_SILVER, E, E, E, E, E },
	E,
	1
},

/* 12: Receiving room */
{
	"Receiving room",
	"\r\206round, stone\r; with\r\003door\r\205\rf\n\r4sign\riwall\rAreads: 'receiving\r;'.",
	{ N, N, 13, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 13: Northbound Hallway */
{
	"Northbound Hallway",
	"\r\237a hallway\rAleads\r\213\rf\n\r\035\r)s\r\205\r.west.",
	{ 15, N, 14, 12, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 14: Sauna */
{
	"Sauna",
	"\r\206sauna\r\177nothing\re\r) except for\r\003dial\n\rZwall\r\rA door\r^out\r\033west.",
	{ N, N, N, 13, N, N, N, N, N, N, N, N },
	{ POBJ_DIAL, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 15: End of N/S Hallway */
{
	"End of N/S Hallway",
	"\r\217end\r\036a\r\230  \rW go back\r\210,\nor\r\nf\r\033a\r;\r\205.",
	{ N, 13, 16, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 16: Weight room */
{
	"Weight room",
	"\r~n old weight\r;\r\rAll\rkequipment\r\032ei\r\001r destroyed\nor completely broken\r\216door out\rbwest\rF\r\001re\r?ladder\nleading down\r\003hole\refloor.",
	{ N, N, N, 15, N, N, N, N, N, 17, 16, N },
	{ POBJ_LADDER, E, E, E },
	{ OBJ_WEIGHT, OBJ_LIFE, E, E, E, E, E, E },
	E,
	0
},

/* 17: Maze button room */
{
	"Maze button room",
	"\r\206maze\r\036twisty little\rjs, all alike.\n\rxbutt\r\025\rZground\rD",
	{ N, N, 17, 17, 17, 17, S, 17, S, 17, N, N },
	{ POBJ_BUTTON, POBJ_LADDER, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 18: Maze */
{
	"Maze",
	"\r\206maze\r\036little twisty\rjs, all alike.",
	{ 18, 18, 18, 18, 18, N, 18, 18, 19, 18, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 19: Maze (thirsty) */
{
	"Maze",
	"\r\206maze\r\036thirsty little\rjs, all alike.",
	{ N, 18, 18, 19, 19, 20, 19, 19, N, 18, N, N },
	{ E, E, E, E },
	{ OBJ_RMS, OBJ_FLOPPY, E, E, E, E, E, E },
	E,
	0
},

/* 20: Maze (twenty) */
{
	"Maze",
	"\r\206maze\r\036twenty little\rjs, all alike.",
	{ N, N, N, 18, N, N, N, N, N, 21, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 21: Maze (daze) */
{
	"Maze",
	"\r\206daze\r\036twisty little\rjs, all alike.",
	{ N, N, N, N, N, 20, 22, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 22: Maze (cabbages) */
{
	"Maze",
	"\r\206maze\r\036twisty little cabbages, all alike.",
	{ 18, 18, 18, 18, 16, 18, 23, 18, 18, 18, 18, 18 },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 23: Reception area */
{
	"Reception area",
	"\r\206recepti\r\025\r\ta for\r\003health\r.fitness center\rB place\nappears\r\033have been recently ransacked\rFnothing\r\032left\rz\na door out\r\210\rFa crawlspace\r\210east.",
	{ N, S, N, N, N, 19, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 24: Health Club front */
{
	"Health Club front",
	"\r`outside\r\003large building\r\213 which used\r\033be\r\003health\n\r!fitness center\r\rA road\r^\r\201.",
	{ 23, 25, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 25: Lakefront North */
{
	"Lakefront North",
	"\r\226side\r\036a lake\r\rOn\r+o\r\001r side\r1can see\na road which\r^\r\006a cave\rB water appears very deep.",
	{ 24, S, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_LAKE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 26: Lakefront South */
{
	"Lakefront South",
	"\r\227side\r\036a lake\r\rA road goes\r\210.",
	{ S, 28, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_LAKE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 27: Hidden area */
{
	"Hidden area",
	"\r\206well-hidden\r\034a\r\nf\rbside\r\036a road\r\rBack\rQ\n\r5east through\r+brush\r1can see\r+bear hangout.",
	{ N, N, N, N, 7, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_EMERALD, E, E, E, E, E, E, E },
	E,
	1
},

/* 28: Cave Entrance */
{
	"Cave Entrance",
	"\r\021 entrance\r\033a cave\r\032\r\201\r\rTo\rs,\r\003road\rO\ntowards\r\003deep lake\r\rOn\r+ground nearby\r\026re\r?chute, with\r\003sign\n\r6says 'put treasures\r0 for points'.",
	{ 26, S, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_CHUTE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 29: Misty Room */
{
	"Misty Room",
	"\r\206misty, humid\r; carved\r\013\r\006a mountain.\nTo\r|\r\a\r\027remains\r\036a rockslide\r\rTo\ro,\r\003small\n\r\\\r^away\r\013\rPdarkness.",
	{ N, N, 30, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_GOLD, E, E, E, E, E, E, E },
	E,
	0
},

/* 30: Cave E/W passage */
{
	"Cave E/W passage",
	"\r~n east/west\rjway\rB walls\r0\r,made\r\n\nmulticolored rock\r.\r\035quite beautiful.",
	{ N, N, 31, 29, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 31: N/S/W Junction */
{
	"N/S/W Junction",
	"\r\217juncti\r\025\r\020two\rjs. One goes\r\203\r:\n\r\027o\r\001r goes west.",
	{ 32, 33, N, 30, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 32: North end of cave passage */
{
	"North end of cave passage",
	"\r\236a\r\212\r\\way\rn\r\035stairs\nleading down from\rD \rV\r#lso\r\003door\r9ing west.",
	{ N, 31, N, S, N, N, N, N, N, 34, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 33: South end of cave passage */
{
	"South end of cave passage",
	"\r\237a\r\212\r\\way\r\216hole\n\rTfloor\r0,\r\013\r\006which\r1could probably fit.",
	{ 31, N, N, N, N, N, N, N, N, 35, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 34: Bedroom */
{
	"Bedroom",
	"\rywh\r\014appears\r\033be\r\003worker's bed\r)\r\216queen-\nsized bed\remiddle\rk\r)\rFa painting hanging\rX\nwall\r\rA door\r^\r\006ano\r\001r\r;\r\210\rFstairways\nlead up\r.down.",
	{ N, 35, N, N, N, N, N, N, 32, 37, N, N },
	{ POBJ_PAINTING, POBJ_BED, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 35: Bathroom */
{
	"Bathroom",
	"\r\206bath\r) built for workers\recave\r\207\nurinal hanging\riwall\rFsome exposed pipes\riopposite\nwall w\r-a sink used\r\033be\r\rTo\r|\r4bed\r).",
	{ 34, N, N, N, N, N, N, N, N, N, N, N },
	{ POBJ_URINAL, POBJ_PIPES, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 36: Urinal (internal marker room, player never sees this) */
{
	"Urinal",
	"Th\r\a\r4marker for\r+urinal\r\rUser will\r( see this, but it\n\r4\r)\rAcan conta\r\016objects.\r4\r)\rAcan conta\r\016objects.",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 37: NE end of NE/SW cave passage */
{
	"NE end of NE/SW cave passage",
	"\r\224east\rv\r5east/\r7west\rjway.\nStairs\r9 up out\r\036sight.",
	{ N, N, N, N, N, N, N, 38, 34, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 38: NE/SW-E/W junction */
{
	"NE/SW-E/W junction",
	"\r\217juncti\r\025\r\020\r5east/\r7west\r.east/west\rjs.",
	{ N, N, 40, 41, 37, N, N, 39, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 39: SW end of NE/SW cave passage */
{
	"SW end of NE/SW cave passage",
	"\r\225west\rv\r5east/\r7west\rjway.",
	{ N, N, N, N, 38, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 40: East end of E/W cave passage */
{
	"East end of E/W cave passage",
	"\r\217east\rqn E/W\rj\rn\r\035stairs\r9ing up\n\r\006a\r; above.",
	{ N, N, N, 38, N, N, N, N, 42, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 41: West end of E/W cave passage */
{
	"West end of E/W cave passage",
	"\r\217west\rqn E/W\rj\r\216hole\riground\nwhich\r^down out\r\036sight.",
	{ N, N, 38, N, N, N, N, N, N, 43, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 42: Horseshoe boulder room */
{
	"Horseshoe boulder room",
	"\r\206\r) which\r\032b\r\t, except for\r\003horseshoe shaped boulder\n\rTcenter\r\rStairs\r9 down from\rD",
	{ N, N, N, N, N, N, N, N, N, 40, N, N },
	{ POBJ_BOULDER, E, E, E },
	{ E, E, E, E, E, E, E, E },
	OBJ_PLATINUM,
	0
},

/* 43: Empty room */
{
	"Empty room",
	"\r\206\r) which\r\032completely empty\r\233\rC\n\r!east.",
	{ 44, N, 46, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 44: Blue room */
{
	"Blue room",
	"\r~n empty\r;\r\rInterestingly enough,\r+stones\r this\n\r)\r,painted blue\r\233 east\r.\r7.",
	{ N, 43, 45, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 45: Yellow room */
{
	"Yellow room",
	"\r~n empty\r;\r\rInterestingly enough,\r+stones\r this\n\r)\r,painted yellow\r\233\rH\r.west.",
	{ N, 46, N, 44, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 46: Red room */
{
	"Red room",
	"\r~n empty\r;\r\rInterestingly enough,\r+stones\r th\r\a\r)\n\r\035painted red\r\233 west\r.\r5.",
	{ 45, N, N, 43, N, N, N, N, N, S, N, N },
	{ E, E, E, E },
	{ OBJ_TOWEL, SP, E, E, E, E, E, E },
	E,
	0
},

/* 47: Long n/s hallway */
{
	"Long n/s hallway",
	"\r\221middle\r\241",
	{ 48, 50, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 48: 3/4 north */
{
	"3/4 north",
	"\r`3/4\rkway\r\005wards\r\222a long\r\230",
	{ 49, 47, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 49: North end of long hallway */
{
	"North end of long hallway",
	"\r\236a long\r\230 \rV\r\035stairs\nleading upwards.",
	{ N, 48, N, N, N, N, N, N, 52, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 50: 3/4 south */
{
	"3/4 south",
	"\r`3/4\rkway\r\005wards\r\223a long\r\230",
	{ 47, 51, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 51: South end of long hallway */
{
	"South end of long hallway",
	"\r\237a long\r\230 \rV\r4hole\n\r\201.",
	{ 50, 104, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 52: Stair landing */
{
	"Stair landing",
	"\rwa l\r\022ing\rIstairwell which continues up\r.down.",
	{ N, N, N, N, N, N, N, N, 53, 49, N, N },
	{ E, E, E, E },
	{ POBJ_BOX, E, E, E, E, E, E, E },
	E,
	0
},

/* 53: Up/down staircase */
{
	"Up/down staircase",
	"\r\217continuati\r\025\r\020an up/down staircase.",
	{ N, N, N, N, N, N, N, N, 54, 52, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 54: Top of staircase. */
{
	"Top of staircase.",
	"\r\217top\r\036a staircase\r9ing down\r\rA crawlway\r^off\n\r\202east.",
	{ N, N, N, N, 55, N, N, N, N, 53, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 55: NE crawlway */
{
	"NE crawlway",
	"\r\206crawlway\rAleads\rCeast or\rHwest.",
	{ N, N, N, N, 56, N, N, 54, N, N, N, 54 },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 56: Small crawlspace */
{
	"Small crawlspace",
	"\r\206small crawlspace\r\216hole\reground\r0\r:\na small\rj back\r\210west.",
	{ N, N, N, N, N, N, N, 55, N, 31, N, N },
	{ E, E, E, E },
	{ OBJ_AXE, E, E, E, E, E, E, E },
	E,
	0
},

/* 57: Gamma computing center */
{
	"Gamma computing center",
	"\r\221Gamma Computing Center\r\rAn IBM 3090/600s\r\032whirring\naway\r \r8 \rV\r#n e\r\001rnet cable coming out\r\036one\rkunits,\n\r!going through\r+ceiling\r\177no console\r0 \r\025which\r\037\ncould type.",
	{ N, N, 32, N, N, N, N, N, N, N, N, N },
	{ POBJ_COMPUTER, POBJ_CABLE, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 58: Post office */
{
	"Post office",
	"\r`near\r+remains\r\036a post\r\nfice\r\216mail drop\rX\nface\rkbuilding, but\r1cannot see w\r-it\rO\r\rA path\rO\nback\r\205\rFa road\r^\r\202.",
	{ 59, N, 11, N, N, N, N, N, N, N, S, S },
	{ POBJ_MAIL, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 59: Main-Maple intersection */
{
	"Main-Maple intersection",
	"\r\240Ma\r\016Street\r.Maple Ave\r\rMa\r\016street\nruns\rC\r.\r7\rFMaple Ave runs east\r\nf\r\013\rPdistance.\nIf\r1look\rC\r.east\r1can see many\r\211s, but all\r\n\n\r\027buildings\rAused\r\033st\r!\r-\r\035gone\r\rNothing remains except\nstreet signs.\n\rxroad\r\213west\r9ing\r\033a gate\rAguards\r\003building.",
	{ 60, 58, 63, N, N, N, S, N, N, N, S, S },
	{ POBJ_GATE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 60: Main-Oaktree intersection */
{
	"Main-Oaktree intersection",
	"\r\240Ma\r\016Street\r.\r\027west\rgOaktree Ave.",
	{ 61, 59, 64, N, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 61: Main-Vermont intersection */
{
	"Main-Vermont intersection",
	"\r\240Ma\r\016Street\r.\r\027west\rgVermont Ave.",
	{ 62, 60, 65, N, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 62: Main-Sycamore intersection */
{
	"Main-Sycamore intersection",
	"\r\236Ma\r\016Street\rcwest\rgSycamore Ave.",
	{ N, 61, 66, N, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 63: First-Maple intersection */
{
	"First-Maple intersection",
	"\r\237First\rh\r\014Maple Ave.",
	{ 64, N, 67, 59, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 64: First-Oaktree intersection */
{
	"First-Oaktree intersection",
	"\r\240First\r\204Oaktree Ave.",
	{ 65, 63, 68, 60, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 65: First-Vermont intersection */
{
	"First-Vermont intersection",
	"\r\240First\r\204Vermont Ave.",
	{ 66, 64, 69, 61, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 66: First-Sycamore intersection */
{
	"First-Sycamore intersection",
	"\r\236First\rh\r\014Sycamore Ave.",
	{ N, 65, 70, 62, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 67: Second-Maple intersection */
{
	"Second-Maple intersection",
	"\r\237Second\rh\r\014Maple Ave.",
	{ 68, N, 71, 63, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 68: Second-Oaktree intersection */
{
	"Second-Oaktree intersection",
	"\r\240Second\r\204Oaktree Ave.",
	{ 69, 67, 72, 64, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 69: Second-Vermont intersection */
{
	"Second-Vermont intersection",
	"\r\240Second\r\204Vermont Ave.",
	{ 70, 68, 73, 65, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 70: Second-Sycamore intersection */
{
	"Second-Sycamore intersection",
	"\r\236Second\rh\r\014Sycamore Ave.",
	{ N, 69, 74, 66, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 71: Third-Maple intersection */
{
	"Third-Maple intersection",
	"\r\237Third\rh\r\014Maple Ave.",
	{ 72, N, 75, 67, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 72: Third-Oaktree intersection */
{
	"Third-Oaktree intersection",
	"\r\240Third\r\204Oaktree Ave.",
	{ 73, 71, 76, 68, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 73: Third-Vermont intersection */
{
	"Third-Vermont intersection",
	"\r\240Third\r\204Vermont Ave.",
	{ 74, 72, 77, 69, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 74: Third-Sycamore intersection */
{
	"Third-Sycamore intersection",
	"\r\236Third\rh\r\014Sycamore Ave.",
	{ N, 73, 78, 70, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 75: Fourth-Maple intersection */
{
	"Fourth-Maple intersection",
	"\r\237Fourth\rh\r\014Maple Ave.",
	{ 76, N, 79, 71, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 76: Fourth-Oaktree intersection */
{
	"Fourth-Oaktree intersection",
	"\r\240Fourth\r\204Oaktree Ave.",
	{ 77, 75, 80, 72, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 77: Fourth-Vermont intersection */
{
	"Fourth-Vermont intersection",
	"\r\240Fourth\r\204Vermont Ave.",
	{ 78, 76, 81, 73, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	1
},

/* 78: Fourth-Sycamore intersection */
{
	"Fourth-Sycamore intersection",
	"\r\236Fourth\rh\r\014Sycamore Ave.",
	{ N, 77, 82, 74, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 79: Fifth-Maple intersection */
{
	"Fifth-Maple intersection",
	"\r\237Fifth\rh\rReast\rgMaple Ave.",
	{ 80, N, N, 75, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 80: Fifth-Oaktree intersection */
{
	"Fifth-Oaktree intersection",
	"\r\240Fifth\r\204\r\027east\rgOaktree Ave.\n\rxcliff\r\nf\r\205.",
	{ 81, 79, S, 76, N, N, N, N, N, N, S, S },
	{ POBJ_CLIFF, E, E, E },
	{ OBJ_COINS, E, E, E, E, E, E, E },
	E,
	1
},

/* 81: Fifth-Vermont intersection */
{
	"Fifth-Vermont intersection",
	"\r\240Fifth\r\204\r\027east\rgVermont Ave.",
	{ 82, 80, N, 77, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 82: Fifth-Sycamore intersection */
{
	"Fifth-Sycamore intersection",
	"\r\236Fifth\r\204\r\027east\rgSycamore Ave.",
	{ N, 81, N, 78, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ POBJ_BUS, E, E, E, E, E, E, E },
	E,
	1
},

/* 83: Museum entrance */
{
	"Museum entrance",
	"\ryfront\rkMuseum\r\036Natural History\r\rA door\r^into\n\r\027building\r\213\rFa road\r^\r\201east.",
	{ 84, N, N, N, N, 59, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 84: Museum lobby */
{
	"Museum lobby",
	"\r\221ma\r\016lobby for\r+Museum\r\036Natural History\r\rIn\r+center\n\r]\r)\r\032\r\027huge skelet\r\025\r\020a dinosaur\r\233\n\rK\r!east.",
	{ N, 83, 85, N, N, N, N, N, N, N, N, N },
	{ POBJ_DINOSAUR, E, E, E },
	{ OBJ_BONE, E, E, E, E, E, E, E },
	E,
	0
},

/* 85: Geological display */
{
	"Geological display",
	"\r\221geological display\r\rAll\rkobjects\rAused\r\005\nbe \r\025display\r,missing\rn\r\035\r)s\r\205, west\r:\n\r5.",
	{ 86, N, 87, 84, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 86: Marine life area */
{
	"Marine life area",
	"\r\221marine life\r\034a\rB\r;\r\032filled with fish tanks,\nwhich\r,filled with dead fish\rAhave app\r\tntly died due\r\005\nstarvation\r\233\rH\r.east.",
	{ N, 85, 88, N, N, N, N, N, N, N, N, N },
	{ POBJ_FISH, POBJ_TANKS, E, E },
	{ OBJ_JAR, SP, OBJ_RUBY, E, E, E, E, E },
	E,
	0
},

/* 87: Maintenance room */
{
	"Maintenance room",
	"\rysome sort\r\036maintenance\r; for\r+museum\r\207\nswitch\riwall labeled 'BL'\rn\r\035doors\rbwest\r.\r5.",
	{ 88, N, N, 85, N, N, N, N, N, N, N, N },
	{ POBJ_SWITCH, E, E, E },
	{ OBJ_NITRIC, E, E, E, E, E, E, E },
	E,
	0
},

/* 88: Classroom */
{
	"Classroom",
	"\r\206class\r) w\r-school children were taught about natural\nhistory\r\rOn\r+blackboard\r\032written, 'No children allowed downstairs.'\n\rxdoor\r\205 with\r\017 'exit' sign \r\025it\r\207no\r\001r\ndoor\rbwest.",
	{ N, 87, S, 86, N, N, N, N, N, N, N, N },
	{ POBJ_BLACKBOARD, E, E, E },
	{ OBJ_GLYCERINE, E, E, E, E, E, E, E },
	E,
	0
},

/* 89: Vermont station */
{
	"Vermont station",
	"\r\217Vermont St. subway station\r\rA tra\r\016\r\asitting\r0 waiting.",
	{ N, N, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_TRAIN, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 90: Museum station */
{
	"Museum station",
	"\r\217Museum subway stop\r\rA\rj\r^off\r\213.",
	{ 91, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 91: N/S tunnel */
{
	"N/S tunnel",
	"\r\206\r5/\rKtunnel.",
	{ 92, 90, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 92: North end of N/S tunnel */
{
	"North end of N/S tunnel",
	"\r\236a\r\212tunnel\r\rStairs\r9 up\r\"\ndown from\rD \rV\r4garbage disposal\rD",
	{ N, 91, N, N, N, N, N, N, 93, 94, N, N },
	{ POBJ_DISPOSAL, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 93: Top of subway stairs */
{
	"Top of subway stairs",
	"\r\217top\r\036some stairs near\r+subway station\rz\na door\rbwest.",
	{ N, N, N, 88, N, N, N, N, N, 92, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 94: Bottom of subway stairs */
{
	"Bottom of subway stairs",
	"\r\217bottom\r\036some stairs near\r+subway station\rz\na\r;\r\213east.",
	{ N, N, N, N, 95, N, N, N, 92, N, N, N },
	{ E, E, E, E },
	{ OBJ_AMETHYST, E, E, E, E, E, E, E },
	E,
	0
},

/* 95: Endgame computer room */
{
	"Endgame computer room",
	"\r~no\r\001r computer\r;\r\216computer\r \r-larger\nthan\r1have ever seen\r\rIt has\r\023 manufacturers name \r\025it, but it\ndoes\rNa sign\rAsays: Th\r\amachine's name\r\032'endgame'\rB\nexit\r\032\r\201west\r\177no console\r0 \r\025which\r1could\ntype.",
	{ N, N, N, N, N, N, N, 94, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 96: Endgame N/S hallway */
{
	"Endgame N/S hallway",
	"\r\206\r5/\rKhallway.",
	{ 97, 0, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 97: Question room 1 */
{
	"Question room 1",
	"\r\030have reached\r\003questi\r\025\r)\r\r\r\030must\r\017swer\r\003questi\r\025correctly\r\013\norder\r\033get by\r\rUse\r+'answer' comm\r!\r\006answer\r+question.order\r\033get by\r\rUse\r+'answer' comm\r!\r\006answer\r+question.",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 98: Endgame N/S hallway */
{
	"Endgame N/S hallway",
	"\r\206\r5/\rKhallway.",
	{ 99, 97, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 99: Question room 2 */
{
	"Question room 2",
	"\r\206second questi\r\025\r).",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 100: Endgame N/S hallway */
{
	"Endgame N/S hallway",
	"\r\206\r5/\rKhallway.",
	{ 101, 99, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 101: Question room 3 */
{
	"Question room 3",
	"\r\206third questi\r\025\r).",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 102: Endgame treasure room */
{
	"Endgame treasure room",
	"\r\221endgame treasure\r;\r\rA door\r^out\r\213\r:\na hallway\r^\r\201.",
	{ 103, 101, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 103: Winner's room */
{
	"Winner's room",
	"\r\221winner's\r;\r\rA door\r^back\r\210.",
	{ N, 102, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_MONA, E, E, E, E, E, E, E },
	E,
	0
},

/* 104: PC area */
{
	"PC area",
	"\r\030have reached\r\003dead end\r\216PC\rifloor\rD  Above\nit\r?sign\rAreads:\n\a7Type\r+'reset' comm\r!\r\006type\riPC.\nA hole\r^\r5.",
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
	"\rxshovel\rD",
	"It\r?normal shovel with\r\003price tag attached\rAsays $19.99.",
	2,
	0
},

/* OBJ_LAMP */
{
	"lamp",
	"A lamp",
	"\rxlamp nearby.",
	"\r\021 lamp\r\032h\r\022-crafted by Geppetto.",
	1,
	0
},

/* OBJ_CPU */
{
	"cpu",
	"A computer board",
	"\rxCPU card\rD",
	"\r\021 CPU board has\r\003VAX chip \r\025it\r\rIt seems\r\033have\n2 Megabytes\r\036RAM onboard.",
	1,
	0
},

/* OBJ_FOOD */
{
	"food",
	"Some food",
	"\rlsome food\rD",
	"It looks like some kind\r\036meat\r\rSmells pretty bad.",
	1,
	0
},

/* OBJ_KEY */
{
	"key",
	"A brass key",
	"\rxshiny brass key\rD",
	NULL,
	1,
	0
},

/* OBJ_PAPER */
{
	"paper",
	"A slip of paper",
	"\rxslip\r\036paper\rD",
	"\r\021 paper says: Do\r*forget\r\033type 'help' for help\r\rAlso, remember\nth\r\aword: 'worms'",
	0,
	0
},

/* OBJ_RMS */
{
	"rms",
	"An RMS statuette",
	"\rxwax statuette\r\036Richard Stallman\rD",
	"\r\021 statuette\r\032\r]likeness\r\036Richard Stallman,\r+author\rY\nfamous EMACS editor\r\r\r\030notice\rA\r\002\r\anot wearing\r\017y shoes.",
	2,
	0
},

/* OBJ_DIAMOND */
{
	"diamond",
	"A diamond",
	"\rxshimmering diamond\rD",
	NULL,
	2,
	10
},

/* OBJ_WEIGHT */
{
	"weight",
	"A weight",
	"\rx10 pound weight\rD",
	"\r\030observe\rA\r\027weight\r\032heavy.",
	10,
	0
},

/* OBJ_LIFE */
{
	"preserver",
	"A life preserver",
	"\rxlife preserver\rD",
	"It says S. S. Minnow.",
	3,
	0
},

/* OBJ_EMERALD */
{
	"bracelet",
	"A bracelet",
	"\rrn emerald bracelet\rD",
	NULL,
	1,
	10
},

/* OBJ_GOLD */
{
	"gold",
	"A gold bar",
	"\rxgold bar\rD",
	NULL,
	1,
	10
},

/* OBJ_PLATINUM */
{
	"platinum",
	"A platinum bar",
	"\rxplatinum bar\rD",
	NULL,
	1,
	10
},

/* OBJ_TOWEL */
{
	"towel",
	"A beach towel",
	"\rxbeach\r\005wel\riground\rD",
	"It has\r\003picture\r\036snoopy \r\025it.",
	0,
	0
},

/* OBJ_AXE */
{
	"axe",
	"An axe",
	"\rrn axe\rD",
	NULL,
	1,
	0
},

/* OBJ_SILVER */
{
	"silver",
	"A silver bar",
	"\rxsilver bar\rD",
	NULL,
	1,
	10
},

/* OBJ_LICENSE */
{
	"license",
	"A license",
	"\rxbus driver's license\rD",
	"It has\rJpicture \r\025it!",
	0,
	0
},

/* OBJ_COINS */
{
	"coins",
	"Some valuable coins",
	"\r=\r\035some valuable coins\rD",
	"\r\021y\r,old coins from\r+19th century.",
	1,
	10
},

/* OBJ_EGG */
{
	"egg",
	"A valuable egg",
	"\rxjewel-encrusted egg\rD",
	"It\r?valuable Fabrege egg.",
	1,
	10
},

/* OBJ_JAR */
{
	"jar",
	"A glass jar",
	"\rxglass jar\rD",
	"It\r?pla\r\016glass jar.",
	1,
	0
},

/* OBJ_BONE */
{
	"bone",
	"A bone",
	"\rxdinosaur bone\rD",
	NULL,
	1,
	0
},

/* OBJ_NITRIC */
{
	"nitric",
	"Some nitric acid",
	"\rxpacket\r\036nitric acid\rD",
	NULL,
	0,
	0
},

/* OBJ_GLYCERINE */
{
	"glycerine",
	"Some glycerine",
	"\rxpacket\r\036glycerine\rD",
	NULL,
	0,
	0
},

/* OBJ_RUBY */
{
	"ruby",
	"A ruby",
	"\rxvaluable ruby\rD",
	NULL,
	2,
	10
},

/* OBJ_AMETHYST */
{
	"amethyst",
	"An amethyst",
	"\rxvaluable amethyst\rD",
	NULL,
	2,
	10
},

/* OBJ_MONA */
{
	"mona",
	"The Mona Lisa",
	"\r\021 Mona Lisa\r\032\r8",
	NULL,
	1,
	10
},

/* OBJ_BILL */
{
	"bill",
	"A $100 bill",
	"\rx100 dollar bill\rD",
	NULL,
	0,
	10
},

/* OBJ_FLOPPY */
{
	"floppy",
	"A floppy disk",
	"\rxfloppy disk\rD",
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
	"\rxlarge boulder\rD",
	"It\r\032just\r\003boulder\r\rIt\r'not be moved."},

/* 2: POBJ_TREE */
{
	NULL,
	"\r\021y\r,palm trees with\r\003bountiful supply\r\036coconuts\rUm."},

/* 3: POBJ_BEAR */
{
	"\rxferocious bear\r0!",
	"It looks like\r\003grizzly\r\033me."},

/* 4: POBJ_BIN */
{
	NULL,
	"All\rkbins\r,empty\r\rLooking closely\r1can see\rA\r\001re\n\r\035names written\rcbottom\r\036each bin, but most\rYm\r\034\nfaded away so\rA\r\024\r'not read\r\026m\r\r\rW only make out three\nnames:\n\a9\a4Jeffrey Collier\n\a9\a4Robert Toukmond\n\a9\a4Thomas Stock\n"},

/* 5: POBJ_COMPUTER */
{
	NULL,
	NULL
},

/* 6: POBJ_PROTOPLASM */
{
	"\rxworthless pile\r\036protoplasm\rD",
	"It\r\032just\r\003garbled mess."},

/* 7: POBJ_DIAL */
{
	NULL,
	"\r\021 dial points\r\033a temperature scale which has long since faded away."},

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
	"It\r?velvet painting\r\036Elv\r\aPresley\r\rIt seems\r\033be nailed\rQ\nwall\rF\r\024\r'not move it."},

/* 11: POBJ_BED */
{
	NULL,
	"It\r?queen sized bed, with\r\003very firm mattress."},

/* 12: POBJ_URINAL */
{
	NULL,
	"\r\021 urinal\r\032very clean comp\r\td with everything else\recave\rf\nis\r*even\r\017y rust\r\rUp\r\025close examinati\r\025\r\024 realize\rA\r\027dra\r\016\r@\nbottom\r\032missing\rF\r\001re\r\032just\r\003large hole\r9ing down\r\026\npipes\r\013\r\006now\r8 \r& hole\r\032too small for\r\003pers\r\025\r\006fit\r\013\rB\nflush h\r\022le\r\032so clean\rA\r\024\r' see\rJreflecti\r\025\r\016it."},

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
	"\rxbox with\r\003slit\r it, bolted\rbwall\rD",
	"\r\021 box has\r\003slit\retop\r\036it\rF\r\025it,\r sloppy h\r\022writing,\r\010\nwritten: 'For key upgrade, put key\r \r8'"},

/* 16: POBJ_CABLE */
{
	NULL,
	NULL
},

/* 17: POBJ_MAIL */
{
	NULL,
	"It says 'express mail' \r\025it."},

/* 18: POBJ_BUS */
{
	"\rxbus\rD",
	"It\r?35 passenger bus with\r+company name 'mobytours' \r\025it."},

/* 19: POBJ_GATE */
{
	NULL,
	"It\r?large metal gate\rA\r\atoo big\r\033climb over."},

/* 20: POBJ_CLIFF */
{
	NULL,
	"It\r?HIGH cliff."},

/* 21: POBJ_DINOSAUR */
{
	NULL,
	"Unfortunately\r1do\r( know enough about dinosaurs\r\033tell very much about\nit\r\rIt\r\032very big, though."},

/* 22: POBJ_FISH */
{
	NULL,
	"\r\021 fish look like\r\026y were once quite beautiful."},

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
	"It\r?normal ladder\rA\r\apermanently attached\rbhole."},

/* 28: POBJ_TRAIN */
{
	NULL,
	"It\r?passenger tra\r\016\r6\r\aready\r\033go."},

/* 29: POBJ_PC */
{
	NULL,
	"It\r?personal computer\rAhas only one floppy disk drive."},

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
	"Wh\r\014\r\a\r\024r password\rimachine called 'pokey'?",
		{ "robert", NULL, NULL }
	},
	/*
	 * answer[0] is replaced at runtime with the ftp anonymous password
	 * the player typed.
	 */
	{
	"Wh\r\014password did\r1use during\r\017onymous ftp\r\033gamma?",
		{ NULL, NULL, NULL }
	},
	{
	"Excluding\r+endgame, how many places\r,\r\001re w\r-\r\024\r' put\ntreasures for points?",
		{ "4", "four", NULL }
	},
	{
	"Wh\r\014\r\a\r\024r log\r\016name\ri'endgame' machine?",
		{ "toukmond", NULL, NULL }
	},
	{
	"Wh\r\014\r\a\r\027ne\r\tst whole dollar\rbprice\rkshovel?",
		{ "20", "twenty", NULL }
	},
	{
	"Wh\r\014\r\a\r\027name\rkbus company serving\r+town?",
		{ "mobytours", NULL, NULL }
	},
	{
	"Give ei\r\001r\rktwo last names\remail\r), o\r\001r than\rJown.",
		{ "collier", "stock", NULL }
	},
	{
	"Wh\r\014carto\r\025character\r\032\rZtowel?",
		{ "snoopy", NULL, NULL }
	},
	{
	"Wh\r\014\r\a\r\027last name\rkauthor\r\036EMACS?",
		{ "stallman", NULL, NULL }
	},
	{
	"How many megabytes\r\036memory\r\032\rZCPU board for\r+Vax?",
		{ "2", NULL, NULL }
	},
	{
	"Which street\r town\r\032named after\r\003U.S. state?",
		{ "vermont", NULL, NULL }
	},
	{
	"How many pounds did\r+weight weigh?",
		{ "ten", "10", NULL }
	},
	{
	"Name\r+STREET which runs right over\r+subway stop.",
		{ "fourth", "4", "4th" }
	},
	{
	"How many corners\r,\r\001re\r town (excluding\r+one with\r+Post Office)?",
		{ "24", "twentyfour", "twenty-four" }
	},
	{
	"Wh\r\014type\r\036bear was hiding\rJkey?",
		{ "grizzly", NULL, NULL }
	},
	{
	"Name ei\r\001r\rktwo\r_s\r1found by digging.",
		{ "cpu", "card", "vax" }
	},
	{
	"Wh\r\014network protocol\r\032used between pokey\r.gamma?",
		{ "tcp/ip", "ip", "tcp" }
	}
};

const char *sauna_desc[5] = {
	"It\r\032normal\r; temperature\r \r8",
	"It\r\032luke warm\r \r8",
	"It\r\032comfortably hot\r \r8",
	"It\r\032refreshingly hot\r \r8",
	"\r`dead\r\023w."
};
