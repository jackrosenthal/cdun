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
	"\r18the treasure room.  A door leads out\r04north.",
	{ 96, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 1: Dead end */
{
	"Dead end",
	"\r00at a dead \r07a dirt road.  The road goes\r04east.\nIn the distance you can see that it will eventually fork off.  The\ntrees here are very tall royal palms, and they are spaced equidistant\nfrom each other.",
	{ N, N, 2, N, N, N, N, N, N, N, N, N },
	{ POBJ_TREE, POBJ_COCONUT, E, E },
	{ OBJ_SHOVEL, E, E, E, E, E, E, E },
	E,
	1
},

/* 2: E/W Dirt road */
{
	"E/W Dirt road",
	"\r00on the continuation of a dirt road.  \r06more trees on\nboth sides of you.  The road continues\r04east and west.",
	{ N, N, 3, 1, N, N, N, N, N, N, N, N },
	{ POBJ_TREE, POBJ_COCONUT, E, E },
	{ POBJ_BOULDER, E, E, E, E, E, E, E },
	E,
	1
},

/* 3: Fork */
{
	"Fork",
	"\r00at a fork of two passages, one\r04northeast, and one to the\nsoutheast.  The ground here seems very soft. You can also go back west.",
	{ N, N, N, 2, 4, 6, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	OBJ_CPU,
	1
},

/* 4: NE/SW road */
{
	"NE/SW road",
	"\r00on a northeast/southwest road.",
	{ N, N, N, N, 5, N, N, 3, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 5: Building front */
{
	"Building front",
	"\r17\r07the road\r05a building in front of you\nto the northeast, and the road leads back\r04southwest.",
	{ N, N, N, N, S, N, N, 4, N, N, S, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 6: SE/NW road */
{
	"SE/NW road",
	"\r00on a southeast/northwest road.",
	{ N, N, N, N, N, 7, 3, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_FOOD, E, E, E, E, E, E, E },
	E,
	1
},

/* 7: Bear hangout */
{
	"Bear hangout",
	"\r00standing \r02\r07a road.  A passage leads back to the\nnorthwest.",
	{ N, N, N, N, N, S, 6, 27, N, N, N, N },
	{ E, E, E, E },
	{ POBJ_BEAR, E, E, E, E, E, E, E },
	E,
	1
},

/* 8: Old Building hallway */
{
	"Old Building hallway",
	"\r18the hallway of an old building.  \r06rooms\r04east\nand west, and doors leading out\r04north and south.",
	{ S, 5, 9, 10, N, N, N, 5, N, N, N, 5 },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 9: Mailroom */
{
	"Mailroom",
	"\r18a mailroom.  \r06many bins where the mail is usually\nkept.  The exit is\r04west.",
	{ N, N, N, 8, N, N, N, N, N, N, N, N },
	{ POBJ_BIN, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 10: Computer room */
{
	"Computer room",
	"\r18a computer room.  It seems like most of the equipment has\nbeen removed\r05a VAX 11/780 in front of you, however, with\none of the cabinets wide open.  A sign on the front of the machine\nsays: This VAX is named 'pokey'.  To type on the console, use the\n'type' command.  The exit is\r04east.",
	{ N, N, 8, N, N, N, N, N, N, N, N, N },
	{ POBJ_COMPUTER, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	1
},

/* 11: Meadow */
{
	"Meadow",
	"\r18a meadow \r03back of an old building.  A small path leads\nto the west, and a door leads\r04south.",
	{ N, 8, N, 58, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_LAMP, OBJ_LICENSE, OBJ_SILVER, E, E, E, E, E },
	E,
	1
},

/* 12: Receiving room */
{
	"Receiving room",
	"\r18a round, stone room with a door\r04east.  There\nis a sign on the wall that reads: 'receiving room'.",
	{ N, N, 13, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 13: Northbound Hallway */
{
	"Northbound Hallway",
	"\r23a hallway that leads\r04north.  There\nare rooms\r04east and west.",
	{ 15, N, 14, 12, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 14: Sauna */
{
	"Sauna",
	"\r18a sauna\r05nothing \r03room except for a dial\non the wall.  A door leads out to west.",
	{ N, N, N, 13, N, N, N, N, N, N, N, N },
	{ POBJ_DIAL, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 15: End of N/S Hallway */
{
	"End of N/S Hallway",
	"\r17\r07a \r27  You can go back\r04south,\nor off to a room\r04east.",
	{ N, 13, 16, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 16: Weight room */
{
	"Weight room",
	"\r18an old weight room.  All of the equipment is either destroyed\nor completely broken\r05a door out\r04west, and there is a ladder\nleading down a hole \r03floor.",
	{ N, N, N, 15, N, N, N, N, N, 17, 16, N },
	{ POBJ_LADDER, E, E, E },
	{ OBJ_WEIGHT, OBJ_LIFE, E, E, E, E, E, E },
	E,
	0
},

/* 17: Maze button room */
{
	"Maze button room",
	"\r18a maze of twisty little passages, all alike.\n\r19button on the ground here.",
	{ N, N, 17, 17, 17, 17, S, 17, S, 17, N, N },
	{ POBJ_BUTTON, POBJ_LADDER, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 18: Maze */
{
	"Maze",
	"\r18a maze of little twisty passages, all alike.",
	{ 18, 18, 18, 18, 18, N, 18, 18, 19, 18, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 19: Maze (thirsty) */
{
	"Maze",
	"\r18a maze of thirsty little passages, all alike.",
	{ N, 18, 18, 19, 19, 20, 19, 19, N, 18, N, N },
	{ E, E, E, E },
	{ OBJ_RMS, OBJ_FLOPPY, E, E, E, E, E, E },
	E,
	0
},

/* 20: Maze (twenty) */
{
	"Maze",
	"\r18a maze of twenty little passages, all alike.",
	{ N, N, N, 18, N, N, N, N, N, 21, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 21: Maze (daze) */
{
	"Maze",
	"\r18a daze of twisty little passages, all alike.",
	{ N, N, N, N, N, 20, 22, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 22: Maze (cabbages) */
{
	"Maze",
	"\r18a maze of twisty little cabbages, all alike.",
	{ 18, 18, 18, 18, 16, 18, 23, 18, 18, 18, 18, 18 },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 23: Reception area */
{
	"Reception area",
	"\r18a reception area for a health and fitness center.  The place\nappears to have been recently ransacked, and nothing is left.  There is\na door out\r04south, and a crawlspace\r04southeast.",
	{ N, S, N, N, N, 19, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 24: Health Club front */
{
	"Health Club front",
	"\r00outside a large building\r04north which used to be a health\nand fitness center.  A road leads\r04south.",
	{ 23, 25, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 25: Lakefront North */
{
	"Lakefront North",
	"\r17north side of a lake.  On the other side you can see\na road which leads to a cave.  The water appears very deep.",
	{ 24, S, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_LAKE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 26: Lakefront South */
{
	"Lakefront South",
	"\r17south side of a lake.  A road goes\r04south.",
	{ S, 28, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_LAKE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 27: Hidden area */
{
	"Hidden area",
	"\r18a well-hidden area off\r04side of a road.  Back to the\nnortheast through the brush you can see the bear hangout.",
	{ N, N, N, N, 7, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_EMERALD, E, E, E, E, E, E, E },
	E,
	1
},

/* 28: Cave Entrance */
{
	"Cave Entrance",
	"The entrance to a cave is\r04south.  To the north, a road leads\ntowards a deep lake.  On the ground nearby there is a chute, with a sign\nthat says 'put treasures here for points'.",
	{ 26, S, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_CHUTE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 29: Misty Room */
{
	"Misty Room",
	"\r18a misty, humid room carved into a mountain.\nTo the north is the remains of a rockslide.  To the east, a small\npassage leads away into the darkness.",
	{ N, N, 30, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_GOLD, E, E, E, E, E, E, E },
	E,
	0
},

/* 30: Cave E/W passage */
{
	"Cave E/W passage",
	"\r18an east/west passageway.  The walls here are made of\nmulticolored rock and are quite beautiful.",
	{ N, N, 31, 29, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 31: N/S/W Junction */
{
	"N/S/W Junction",
	"\r17junction of two passages. One goes north/south, and\nthe other goes west.",
	{ 32, 33, N, 30, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 32: North end of cave passage */
{
	"North end of cave passage",
	"\r22a north/south passageway.  \r06stairs\nleading down from here\r05also a door leading west.",
	{ N, 31, N, S, N, N, N, N, N, 34, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 33: South end of cave passage */
{
	"South end of cave passage",
	"\r23a north/south passageway\r05a hole\n\r03floor here, into which you could probably fit.",
	{ 31, N, N, N, N, N, N, N, N, 35, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 34: Bedroom */
{
	"Bedroom",
	"\r18what appears to be a worker's bedroom\r05a queen-\nsized bed \r03middle of the room, and a painting hanging on the\nwall.  A door leads to another room\r04south, and stairways\nlead up and down.",
	{ N, 35, N, N, N, N, N, N, 32, 37, N, N },
	{ POBJ_PAINTING, POBJ_BED, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 35: Bathroom */
{
	"Bathroom",
	"\r18a bathroom built for workers \r03cave\r05a\nurinal hanging on the wall, and some exposed pipes on the opposite\nwall where a sink used to be.  To the north is a bedroom.",
	{ 34, N, N, N, N, N, N, N, N, N, N, N },
	{ POBJ_URINAL, POBJ_PIPES, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 36: Urinal (internal marker room, player never sees this) */
{
	"Urinal",
	"This is a marker for the urinal.  User will not see this, but it\nis a room that can contain objects."
	"is a room that can contain objects.",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 37: NE end of NE/SW cave passage */
{
	"NE end of NE/SW cave passage",
	"\r17northeast \r07a northeast/southwest passageway.\nStairs lead up out of sight.",
	{ N, N, N, N, N, N, N, 38, 34, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 38: NE/SW-E/W junction */
{
	"NE/SW-E/W junction",
	"\r17junction of northeast/southwest and east/west passages.",
	{ N, N, 40, 41, 37, N, N, 39, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 39: SW end of NE/SW cave passage */
{
	"SW end of NE/SW cave passage",
	"\r17southwest \r07a northeast/southwest passageway.",
	{ N, N, N, N, 38, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 40: East end of E/W cave passage */
{
	"East end of E/W cave passage",
	"\r17east \r07an E/W passage.  \r06stairs leading up\nto a room above.",
	{ N, N, N, 38, N, N, N, N, 42, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 41: West end of E/W cave passage */
{
	"West end of E/W cave passage",
	"\r17west \r07an E/W passage\r05a hole on the ground\nwhich leads down out of sight.",
	{ N, N, 38, N, N, N, N, N, N, 43, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 42: Horseshoe boulder room */
{
	"Horseshoe boulder room",
	"\r18a room which is bare, except for a horseshoe shaped boulder\n\r03center.  Stairs lead down from here.",
	{ N, N, N, N, N, N, N, N, N, 40, N, N },
	{ POBJ_BOULDER, E, E, E },
	{ E, E, E, E, E, E, E, E },
	OBJ_PLATINUM,
	0
},

/* 43: Empty room */
{
	"Empty room",
	"\r18a room which is completely empty.  \r20north\nand east.",
	{ 44, N, 46, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 44: Blue room */
{
	"Blue room",
	"\r18an empty room.  Interestingly enough, the stones in this\nroom are painted blue.  \r20east and south.",
	{ N, 43, 45, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 45: Yellow room */
{
	"Yellow room",
	"\r18an empty room.  Interestingly enough, the stones in this\nroom are painted yellow.  \r20south and west.",
	{ N, 46, N, 44, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 46: Red room */
{
	"Red room",
	"\r18an empty room.  Interestingly enough, the stones in this room\nare painted red.  \r20west and north.",
	{ 45, N, N, 43, N, N, N, N, N, S, N, N },
	{ E, E, E, E },
	{ OBJ_TOWEL, SP, E, E, E, E, E, E },
	E,
	0
},

/* 47: Long n/s hallway */
{
	"Long n/s hallway",
	"\r18the middle of a long \r27",
	{ 48, 50, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 48: 3/4 north */
{
	"3/4 north",
	"\r003/4 of the way towards the \r08a long \r27",
	{ 49, 47, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 49: North end of long hallway */
{
	"North end of long hallway",
	"\r22a long \r27  \r06stairs\nleading upwards.",
	{ N, 48, N, N, N, N, N, N, 52, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 50: 3/4 south */
{
	"3/4 south",
	"\r003/4 of the way towards the \r09a long \r27",
	{ 47, 51, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 51: South end of long hallway */
{
	"South end of long hallway",
	"\r23a long \r27  \r19hole\nto the south.",
	{ 50, 104, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 52: Stair landing */
{
	"Stair landing",
	"\r00at a landing in a stairwell which continues up and down.",
	{ N, N, N, N, N, N, N, N, 53, 49, N, N },
	{ E, E, E, E },
	{ POBJ_BOX, E, E, E, E, E, E, E },
	E,
	0
},

/* 53: Up/down staircase */
{
	"Up/down staircase",
	"\r17continuation of an up/down staircase.",
	{ N, N, N, N, N, N, N, N, 54, 52, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 54: Top of staircase. */
{
	"Top of staircase.",
	"\r17top of a staircase leading down.  A crawlway leads off\nto the northeast.",
	{ N, N, N, N, 55, N, N, N, N, 53, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 55: NE crawlway */
{
	"NE crawlway",
	"\r18a crawlway that leads northeast or southwest.",
	{ N, N, N, N, 56, N, N, 54, N, N, N, 54 },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 56: Small crawlspace */
{
	"Small crawlspace",
	"\r18a small crawlspace\r05a hole \r03ground here, and\na small passage back\r04southwest.",
	{ N, N, N, N, N, N, N, 55, N, 31, N, N },
	{ E, E, E, E },
	{ OBJ_AXE, E, E, E, E, E, E, E },
	E,
	0
},

/* 57: Gamma computing center */
{
	"Gamma computing center",
	"\r18the Gamma Computing Center.  An IBM 3090/600s is whirring\naway in here\r05an ethernet cable coming out of one of the units,\nand going through the ceiling\r05no console here on which you\ncould type.",
	{ N, N, 32, N, N, N, N, N, N, N, N, N },
	{ POBJ_COMPUTER, POBJ_CABLE, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 58: Post office */
{
	"Post office",
	"\r00near the remains of a post office\r05a mail drop on the\nface of the building, but you cannot see where it leads.  A path leads\nback\r04east, and a road leads\r04north.",
	{ 59, N, 11, N, N, N, N, N, N, N, S, S },
	{ POBJ_MAIL, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 59: Main-Maple intersection */
{
	"Main-Maple intersection",
	"\r21Main Street and Maple Ave.  Main street\nruns north and south, and Maple Ave runs east off into the distance.\nIf you look north and east you can see many intersections, but all of\nthe buildings that used to stand here are gone.  Nothing remains except\nstreet signs.\n\r19road\r04northwest leading to a gate that guards a building.",
	{ 60, 58, 63, N, N, N, S, N, N, N, S, S },
	{ POBJ_GATE, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 60: Main-Oaktree intersection */
{
	"Main-Oaktree intersection",
	"\r21Main Street and the west \r07Oaktree Ave.",
	{ 61, 59, 64, N, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 61: Main-Vermont intersection */
{
	"Main-Vermont intersection",
	"\r21Main Street and the west \r07Vermont Ave.",
	{ 62, 60, 65, N, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 62: Main-Sycamore intersection */
{
	"Main-Sycamore intersection",
	"\r22Main Street \r02west \r07Sycamore Ave.",
	{ N, 61, 66, N, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 63: First-Maple intersection */
{
	"First-Maple intersection",
	"\r23First Street at Maple Ave.",
	{ 64, N, 67, 59, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 64: First-Oaktree intersection */
{
	"First-Oaktree intersection",
	"\r21First Street and Oaktree Ave.",
	{ 65, 63, 68, 60, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 65: First-Vermont intersection */
{
	"First-Vermont intersection",
	"\r21First Street and Vermont Ave.",
	{ 66, 64, 69, 61, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 66: First-Sycamore intersection */
{
	"First-Sycamore intersection",
	"\r22First Street at Sycamore Ave.",
	{ N, 65, 70, 62, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 67: Second-Maple intersection */
{
	"Second-Maple intersection",
	"\r23Second Street at Maple Ave.",
	{ 68, N, 71, 63, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 68: Second-Oaktree intersection */
{
	"Second-Oaktree intersection",
	"\r21Second Street and Oaktree Ave.",
	{ 69, 67, 72, 64, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 69: Second-Vermont intersection */
{
	"Second-Vermont intersection",
	"\r21Second Street and Vermont Ave.",
	{ 70, 68, 73, 65, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 70: Second-Sycamore intersection */
{
	"Second-Sycamore intersection",
	"\r22Second Street at Sycamore Ave.",
	{ N, 69, 74, 66, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 71: Third-Maple intersection */
{
	"Third-Maple intersection",
	"\r23Third Street at Maple Ave.",
	{ 72, N, 75, 67, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 72: Third-Oaktree intersection */
{
	"Third-Oaktree intersection",
	"\r21Third Street and Oaktree Ave.",
	{ 73, 71, 76, 68, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 73: Third-Vermont intersection */
{
	"Third-Vermont intersection",
	"\r21Third Street and Vermont Ave.",
	{ 74, 72, 77, 69, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 74: Third-Sycamore intersection */
{
	"Third-Sycamore intersection",
	"\r22Third Street at Sycamore Ave.",
	{ N, 73, 78, 70, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 75: Fourth-Maple intersection */
{
	"Fourth-Maple intersection",
	"\r23Fourth Street at Maple Ave.",
	{ 76, N, 79, 71, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 76: Fourth-Oaktree intersection */
{
	"Fourth-Oaktree intersection",
	"\r21Fourth Street and Oaktree Ave.",
	{ 77, 75, 80, 72, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 77: Fourth-Vermont intersection */
{
	"Fourth-Vermont intersection",
	"\r21Fourth Street and Vermont Ave.",
	{ 78, 76, 81, 73, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	1
},

/* 78: Fourth-Sycamore intersection */
{
	"Fourth-Sycamore intersection",
	"\r22Fourth Street at Sycamore Ave.",
	{ N, 77, 82, 74, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 79: Fifth-Maple intersection */
{
	"Fifth-Maple intersection",
	"\r23Fifth Street \r02east \r07Maple Ave.",
	{ 80, N, N, 75, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 80: Fifth-Oaktree intersection */
{
	"Fifth-Oaktree intersection",
	"\r21Fifth Street and the east \r07Oaktree Ave.\n\r19cliff off\r04east.",
	{ 81, 79, S, 76, N, N, N, N, N, N, S, S },
	{ POBJ_CLIFF, E, E, E },
	{ OBJ_COINS, E, E, E, E, E, E, E },
	E,
	1
},

/* 81: Fifth-Vermont intersection */
{
	"Fifth-Vermont intersection",
	"\r21Fifth Street and the east \r07Vermont Ave.",
	{ 82, 80, N, 77, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 82: Fifth-Sycamore intersection */
{
	"Fifth-Sycamore intersection",
	"\r22Fifth Street and the east \r07Sycamore Ave.",
	{ N, 81, N, 78, N, N, N, N, N, N, S, S },
	{ E, E, E, E },
	{ POBJ_BUS, E, E, E, E, E, E, E },
	E,
	1
},

/* 83: Museum entrance */
{
	"Museum entrance",
	"\r18front of the Museum of Natural History.  A door leads into\nthe building\r04north, and a road leads\r04southeast.",
	{ 84, N, N, N, N, 59, N, N, N, N, S, S },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	1
},

/* 84: Museum lobby */
{
	"Museum lobby",
	"\r18the main lobby for the Museum of Natural History.  In the center\nof the room is the huge skeleton of a dinosaur.  Doors lead out to the\nsouth and east.",
	{ N, 83, 85, N, N, N, N, N, N, N, N, N },
	{ POBJ_DINOSAUR, E, E, E },
	{ OBJ_BONE, E, E, E, E, E, E, E },
	E,
	0
},

/* 85: Geological display */
{
	"Geological display",
	"\r18the geological display.  All of the objects that used to\nbe on display are missing.  \r06rooms\r04east, west, and\nnorth.",
	{ 86, N, 87, 84, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 86: Marine life area */
{
	"Marine life area",
	"\r18the marine life area.  The room is filled with fish tanks,\nwhich are filled with dead fish that have apparently died due to\nstarvation.  \r20south and east.",
	{ N, 85, 88, N, N, N, N, N, N, N, N, N },
	{ POBJ_FISH, POBJ_TANKS, E, E },
	{ OBJ_JAR, SP, OBJ_RUBY, E, E, E, E, E },
	E,
	0
},

/* 87: Maintenance room */
{
	"Maintenance room",
	"\r18some sort of maintenance room for the museum\r05a\nswitch on the wall labeled 'BL'.  \r06doors\r04west and north.",
	{ 88, N, N, 85, N, N, N, N, N, N, N, N },
	{ POBJ_SWITCH, E, E, E },
	{ OBJ_NITRIC, E, E, E, E, E, E, E },
	E,
	0
},

/* 88: Classroom */
{
	"Classroom",
	"\r18a classroom where school children were taught about natural\nhistory.  On the blackboard is written, 'No children allowed downstairs.'\n\r19door\r04east with an 'exit' sign on it\r05another\ndoor\r04west.",
	{ N, 87, S, 86, N, N, N, N, N, N, N, N },
	{ POBJ_BLACKBOARD, E, E, E },
	{ OBJ_GLYCERINE, E, E, E, E, E, E, E },
	E,
	0
},

/* 89: Vermont station */
{
	"Vermont station",
	"\r17Vermont St. subway station.  A train is sitting here waiting.",
	{ N, N, N, N, N, N, N, N, N, N, S, N },
	{ POBJ_TRAIN, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 90: Museum station */
{
	"Museum station",
	"\r17Museum subway stop.  A passage leads off\r04north.",
	{ 91, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 91: N/S tunnel */
{
	"N/S tunnel",
	"\r18a north/south tunnel.",
	{ 92, 90, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 92: North end of N/S tunnel */
{
	"North end of N/S tunnel",
	"\r22a north/south tunnel.  Stairs lead up and\ndown from here\r05a garbage disposal here.",
	{ N, 91, N, N, N, N, N, N, 93, 94, N, N },
	{ POBJ_DISPOSAL, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 93: Top of subway stairs */
{
	"Top of subway stairs",
	"\r17top of some stairs near the subway station.  There is\na door\r04west.",
	{ N, N, N, 88, N, N, N, N, N, 92, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 94: Bottom of subway stairs */
{
	"Bottom of subway stairs",
	"\r17bottom of some stairs near the subway station.  There is\na room\r04northeast.",
	{ N, N, N, N, 95, N, N, N, 92, N, N, N },
	{ E, E, E, E },
	{ OBJ_AMETHYST, E, E, E, E, E, E, E },
	E,
	0
},

/* 95: Endgame computer room */
{
	"Endgame computer room",
	"\r18another computer room\r05a computer in here larger\nthan you have ever seen.  It has no manufacturers name on it, but it\ndoes have a sign that says: This machine's name is 'endgame'.  The\nexit is\r04southwest\r05no console here on which you could\ntype.",
	{ N, N, N, N, N, N, N, 94, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 96: Endgame N/S hallway */
{
	"Endgame N/S hallway",
	"\r18a \r27",
	{ 97, 0, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 97: Question room 1 */
{
	"Question room 1",
	"You have reached a question room.  You must answer a question correctly in\norder to get by.  Use the 'answer' command to answer the question."
	"order to get by.  Use the 'answer' command to answer the question.",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 98: Endgame N/S hallway */
{
	"Endgame N/S hallway",
	"\r18a \r27",
	{ 99, 97, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 99: Question room 2 */
{
	"Question room 2",
	"\r18a second question room.",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 100: Endgame N/S hallway */
{
	"Endgame N/S hallway",
	"\r18a \r27",
	{ 101, 99, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 101: Question room 3 */
{
	"Question room 3",
	"\r18a third question room.",
	{ N, N, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ SP, E, E, E, E, E, E, E },
	E,
	0
},

/* 102: Endgame treasure room */
{
	"Endgame treasure room",
	"\r18the endgame treasure room.  A door leads out\r04north, and\na hallway leads\r04south.",
	{ 103, 101, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ E, E, E, E, E, E, E, E },
	E,
	0
},

/* 103: Winner's room */
{
	"Winner's room",
	"\r18the winner's room.  A door leads back\r04south.",
	{ N, 102, N, N, N, N, N, N, N, N, N, N },
	{ E, E, E, E },
	{ OBJ_MONA, E, E, E, E, E, E, E },
	E,
	0
},

/* 104: PC area */
{
	"PC area",
	"You have reached a dead end\r05a PC on the floor here.  Above\nit is a sign that reads:\n\a7Type the 'reset' command to type on the PC.\nA hole leads north.",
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
	"\r19shovel here.",
	"It is a normal shovel with a price tag attached that says $19.99.",
	2,
	0
},

/* OBJ_LAMP */
{
	"lamp",
	"A lamp",
	"\r19lamp nearby.",
	"The lamp is hand-crafted by Geppetto.",
	1,
	0
},

/* OBJ_CPU */
{
	"cpu",
	"A computer board",
	"\r19CPU card here.",
	"The CPU board has a VAX chip on it.  It seems to have\n2 Megabytes of RAM onboard.",
	1,
	0
},

/* OBJ_FOOD */
{
	"food",
	"Some food",
	"\r01some food here.",
	"It looks like some kind of meat.  Smells pretty bad.",
	1,
	0
},

/* OBJ_KEY */
{
	"key",
	"A brass key",
	"\r19shiny brass key here.",
	NULL,
	1,
	0
},

/* OBJ_PAPER */
{
	"paper",
	"A slip of paper",
	"\r19slip of paper here.",
	"The paper says: Don't forget to type 'help' for help.  Also, remember\nthis word: 'worms'",
	0,
	0
},

/* OBJ_RMS */
{
	"rms",
	"An RMS statuette",
	"\r19wax statuette of Richard Stallman here.",
	"The statuette is of the likeness of Richard Stallman, the author of the\nfamous EMACS editor.  You notice that he is not wearing any shoes.",
	2,
	0
},

/* OBJ_DIAMOND */
{
	"diamond",
	"A diamond",
	"\r19shimmering diamond here.",
	NULL,
	2,
	10
},

/* OBJ_WEIGHT */
{
	"weight",
	"A weight",
	"\r1910 pound weight here.",
	"You observe th\r02weight is heavy.",
	10,
	0
},

/* OBJ_LIFE */
{
	"preserver",
	"A life preserver",
	"\r19life preserver here.",
	"It says S. S. Minnow.",
	3,
	0
},

/* OBJ_EMERALD */
{
	"bracelet",
	"A bracelet",
	"\r01an emerald bracelet here.",
	NULL,
	1,
	10
},

/* OBJ_GOLD */
{
	"gold",
	"A gold bar",
	"\r19gold bar here.",
	NULL,
	1,
	10
},

/* OBJ_PLATINUM */
{
	"platinum",
	"A platinum bar",
	"\r19platinum bar here.",
	NULL,
	1,
	10
},

/* OBJ_TOWEL */
{
	"towel",
	"A beach towel",
	"\r19beach towel on the ground here.",
	"It has a picture of snoopy on it.",
	0,
	0
},

/* OBJ_AXE */
{
	"axe",
	"An axe",
	"\r01an axe here.",
	NULL,
	1,
	0
},

/* OBJ_SILVER */
{
	"silver",
	"A silver bar",
	"\r19silver bar here.",
	NULL,
	1,
	10
},

/* OBJ_LICENSE */
{
	"license",
	"A license",
	"\r19bus driver's license here.",
	"It has your picture on it!",
	0,
	0
},

/* OBJ_COINS */
{
	"coins",
	"Some valuable coins",
	"\r06some valuable coins here.",
	"They are old coins from the 19th century.",
	1,
	10
},

/* OBJ_EGG */
{
	"egg",
	"A valuable egg",
	"\r19jewel-encrusted egg here.",
	"It is a valuable Fabrege egg.",
	1,
	10
},

/* OBJ_JAR */
{
	"jar",
	"A glass jar",
	"\r19glass jar here.",
	"It is a plain glass jar.",
	1,
	0
},

/* OBJ_BONE */
{
	"bone",
	"A bone",
	"\r19dinosaur bone here.",
	NULL,
	1,
	0
},

/* OBJ_NITRIC */
{
	"nitric",
	"Some nitric acid",
	"\r19packet of nitric acid here.",
	NULL,
	0,
	0
},

/* OBJ_GLYCERINE */
{
	"glycerine",
	"Some glycerine",
	"\r19packet of glycerine here.",
	NULL,
	0,
	0
},

/* OBJ_RUBY */
{
	"ruby",
	"A ruby",
	"\r19valuable ruby here.",
	NULL,
	2,
	10
},

/* OBJ_AMETHYST */
{
	"amethyst",
	"An amethyst",
	"\r19valuable amethyst here.",
	NULL,
	2,
	10
},

/* OBJ_MONA */
{
	"mona",
	"The Mona Lisa",
	"The Mona Lisa is here.",
	NULL,
	1,
	10
},

/* OBJ_BILL */
{
	"bill",
	"A $100 bill",
	"\r19100 dollar bill here.",
	NULL,
	0,
	10
},

/* OBJ_FLOPPY */
{
	"floppy",
	"A floppy disk",
	"\r19floppy disk here.",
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
	"\r19large boulder here.",
	"It is just a boulder.  It cannot be moved."
},

/* 2: POBJ_TREE */
{
	NULL,
	"They are palm trees with a bountiful supply of coconuts in them."
},

/* 3: POBJ_BEAR */
{
	"\r19ferocious bear here!",
	"It looks like a grizzly to me."
},

/* 4: POBJ_BIN */
{
	NULL,
	"All of the bins are empty.  Looking closely you can see that there\nare names written \r02bottom of each bin, but most of them are\nfaded away so that you cannot read them.  You can only make out three\nnames:\n\a9\a4Jeffrey Collier\n\a9\a4Robert Toukmond\n\a9\a4Thomas Stock\n"},

/* 5: POBJ_COMPUTER */
{
	NULL,
	NULL
},

/* 6: POBJ_PROTOPLASM */
{
	"\r19worthless pile of protoplasm here.",
	"It is just a garbled mess."
},

/* 7: POBJ_DIAL */
{
	NULL,
	"The dial points to a temperature scale which has long since faded away."
},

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
	"It is a velvet painting of Elvis Presley.  It seems to be nailed to the\n"
	"wall, and you cannot move it."
},

/* 11: POBJ_BED */
{
	NULL,
	"It is a queen sized bed, with a very firm mattress."
},

/* 12: POBJ_URINAL */
{
	NULL,
	"The urinal is very clean compared with everything else \r03cave.  There\nisn't even any rust.  Upon close examination you realize th\r02drain at the\nbottom is missing, and there is just a large hole leading down the\npipes into nowhere.  The hole is too small for a person to fit in.  The\nflush handle is so clean that you can see your reflection in it."},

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
	"\r19box with a slit in it, bolted\r04wall here.",
	"The box has a slit \r03top of it, and on it, in sloppy handwriting, is\nwritten: 'For key upgrade, put key in here.'"},

/* 16: POBJ_CABLE */
{
	NULL,
	NULL
},

/* 17: POBJ_MAIL */
{
	NULL,
	"It says 'express mail' on it."
},

/* 18: POBJ_BUS */
{
	"\r19bus here.",
	"It is a 35 passenger bus with the company name 'mobytours' on it."
},

/* 19: POBJ_GATE */
{
	NULL,
	"It is a large metal gate that is too big to climb over."
},

/* 20: POBJ_CLIFF */
{
	NULL,
	"It is a HIGH cliff."
},

/* 21: POBJ_DINOSAUR */
{
	NULL,
	"Unfortunately you do not know enough about dinosaurs to tell very much about\n"
	"it.  It is very big, though."
},

/* 22: POBJ_FISH */
{
	NULL,
	"The fish look like they were once quite beautiful."
},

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
	"It is a normal ladder that is permanently attached\r04hole."},

/* 28: POBJ_TRAIN */
{
	NULL,
	"It is a passenger train that is ready to go."
},

/* 29: POBJ_PC */
{
	NULL,
	"It is a personal computer that has only one floppy disk drive."
},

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
	"What is your password on the machine called 'pokey'?",
		{ "robert", NULL, NULL }
	},
	/*
	 * answer[0] is replaced at runtime with the ftp anonymous password
	 * the player typed.
	 */
	{
	"What password did you use during anonymous ftp to gamma?",
		{ NULL, NULL, NULL }
	},
	{
	"Excluding the endgame, how many places are there where you can put\ntreasures for points?",
		{ "4", "four", NULL }
	},
	{
	"What is your login name on the 'endgame' machine?",
		{ "toukmond", NULL, NULL }
	},
	{
	"What is the nearest whole dollar\r04price of the shovel?",
		{ "20", "twenty", NULL }
	},
	{
	"What is the name of the bus company serving the town?",
		{ "mobytours", NULL, NULL }
	},
	{
	"Give either of the two last names \r03mailroom, other than your own.",
		{ "collier", "stock", NULL }
	},
	{
	"What cartoon character is on the towel?",
		{ "snoopy", NULL, NULL }
	},
	{
	"What is the last name of the author of EMACS?",
		{ "stallman", NULL, NULL }
	},
	{
	"How many megabytes of memory is on the CPU board for the Vax?",
		{ "2", NULL, NULL }
	},
	{
	"Which street in town is named after a U.S. state?",
		{ "vermont", NULL, NULL }
	},
	{
	"How many pounds did the weight weigh?",
		{ "ten", "10", NULL }
	},
	{
	"Name the STREET which runs right over the subway stop.",
		{ "fourth", "4", "4th" }
	},
	{
	"How many corners are there in town (excluding the one with the Post Office)?",
		{ "24", "twentyfour", "twenty-four" }
	},
	{
	"What type of bear was hiding your key?",
		{ "grizzly", NULL, NULL }
	},
	{
	"Name either of the two objects you found by digging.",
		{ "cpu", "card", "vax" }
	},
	{
	"What network protocol is used between pokey and gamma?",
		{ "tcp/ip", "ip", "tcp" }
	}
};

const char *sauna_desc[5] = {
	"It is normal room temperature in here.",
	"It is luke warm in here.",
	"It is comfortably hot in here.",
	"It is refreshingly hot in here.",
	"\r00dead now."
};
