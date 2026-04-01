/*
 * dun_data.c - All static (ROM-able) game data for dunnet
 * Ported from GNU Emacs dunnet.el by Ron Schnell
 */

#include <stddef.h>
#include "dun_data.h"

/* ============================================================
 * ROOM DESCRIPTIONS (long form)
 * ============================================================ */

const char *room_full[NUM_ROOMS] = {
/* 0  Treasure room */
"You are in the treasure room.  A door leads out to the north.",
/* 1  Dead end */
"You are at a dead end of a dirt road.  The road goes to the east.\n"
"In the distance you can see that it will eventually fork off.  The\n"
"trees here are very tall royal palms, and they are spaced equidistant\n"
"from each other.",
/* 2  E/W Dirt road */
"You are on the continuation of a dirt road.  There are more trees on\n"
"both sides of you.  The road continues to the east and west.",
/* 3  Fork */
"You are at a fork of two passages, one to the northeast, and one to the\n"
"southeast.  The ground here seems very soft. You can also go back west.",
/* 4  NE/SW road */
"You are on a northeast/southwest road.",
/* 5  Building front */
"You are at the end of the road.  There is a building in front of you\n"
"to the northeast, and the road leads back to the southwest.",
/* 6  SE/NW road */
"You are on a southeast/northwest road.",
/* 7  Bear hangout */
"You are standing at the end of a road.  A passage leads back to the\n"
"northwest.",
/* 8  Old Building hallway */
"You are in the hallway of an old building.  There are rooms to the east\n"
"and west, and doors leading out to the north and south.",
/* 9  Mailroom */
"You are in a mailroom.  There are many bins where the mail is usually\n"
"kept.  The exit is to the west.",
/* 10  Computer room */
"You are in a computer room.  It seems like most of the equipment has\n"
"been removed.  There is a VAX 11/780 in front of you, however, with\n"
"one of the cabinets wide open.  A sign on the front of the machine\n"
"says: This VAX is named 'pokey'.  To type on the console, use the\n"
"'type' command.  The exit is to the east.",
/* 11  Meadow */
"You are in a meadow in the back of an old building.  A small path leads\n"
"to the west, and a door leads to the south.",
/* 12  Receiving room */
"You are in a round, stone room with a door to the east.  There\n"
"is a sign on the wall that reads: 'receiving room'.",
/* 13  Northbound Hallway */
"You are at the south end of a hallway that leads to the north.  There\n"
"are rooms to the east and west.",
/* 14  Sauna */
"You are in a sauna.  There is nothing in the room except for a dial\n"
"on the wall.  A door leads out to west.",
/* 15  End of N/S Hallway */
"You are at the end of a north/south hallway.  You can go back to the south,\n"
"or off to a room to the east.",
/* 16  Weight room */
"You are in an old weight room.  All of the equipment is either destroyed\n"
"or completely broken.  There is a door out to the west, and there is a ladder\n"
"leading down a hole in the floor.",
/* 17  Maze button room */
"You are in a maze of twisty little passages, all alike.\n"
"There is a button on the ground here.",
/* 18  Maze */
"You are in a maze of little twisty passages, all alike.",
/* 19  Maze (thirsty) */
"You are in a maze of thirsty little passages, all alike.",
/* 20  Maze (twenty) */
"You are in a maze of twenty little passages, all alike.",
/* 21  Maze (daze) */
"You are in a daze of twisty little passages, all alike.",
/* 22  Maze (cabbages) */
"You are in a maze of twisty little cabbages, all alike.",
/* 23  Reception area */
"You are in a reception area for a health and fitness center.  The place\n"
"appears to have been recently ransacked, and nothing is left.  There is\n"
"a door out to the south, and a crawlspace to the southeast.",
/* 24  Health Club front */
"You are outside a large building to the north which used to be a health\n"
"and fitness center.  A road leads to the south.",
/* 25  Lakefront North */
"You are at the north side of a lake.  On the other side you can see\n"
"a road which leads to a cave.  The water appears very deep.",
/* 26  Lakefront South */
"You are at the south side of a lake.  A road goes to the south.",
/* 27  Hidden area */
"You are in a well-hidden area off to the side of a road.  Back to the\n"
"northeast through the brush you can see the bear hangout.",
/* 28  Cave Entrance */
"The entrance to a cave is to the south.  To the north, a road leads\n"
"towards a deep lake.  On the ground nearby there is a chute, with a sign\n"
"that says 'put treasures here for points'.",
/* 29  Misty Room */
"You are in a misty, humid room carved into a mountain.\n"
"To the north is the remains of a rockslide.  To the east, a small\n"
"passage leads away into the darkness.",
/* 30  Cave E/W passage */
"You are in an east/west passageway.  The walls here are made of\n"
"multicolored rock and are quite beautiful.",
/* 31  N/S/W Junction */
"You are at the junction of two passages. One goes north/south, and\n"
"the other goes west.",
/* 32  North end of cave passage */
"You are at the north end of a north/south passageway.  There are stairs\n"
"leading down from here.  There is also a door leading west.",
/* 33  South end of cave passage */
"You are at the south end of a north/south passageway.  There is a hole\n"
"in the floor here, into which you could probably fit.",
/* 34  Bedroom */
"You are in what appears to be a worker's bedroom.  There is a queen-\n"
"sized bed in the middle of the room, and a painting hanging on the\n"
"wall.  A door leads to another room to the south, and stairways\n"
"lead up and down.",
/* 35  Bathroom */
"You are in a bathroom built for workers in the cave.  There is a\n"
"urinal hanging on the wall, and some exposed pipes on the opposite\n"
"wall where a sink used to be.  To the north is a bedroom.",
/* 36  Urinal (internal marker room) */
"This is a marker for the urinal.  User will not see this, but it\n"
"is a room that can contain objects.",
/* 37  NE end of NE/SW cave passage */
"You are at the northeast end of a northeast/southwest passageway.\n"
"Stairs lead up out of sight.",
/* 38  NE/SW-E/W junction */
"You are at the junction of northeast/southwest and east/west passages.",
/* 39  SW end of NE/SW cave passage */
"You are at the southwest end of a northeast/southwest passageway.",
/* 40  East end of E/W cave passage */
"You are at the east end of an E/W passage.  There are stairs leading up\n"
"to a room above.",
/* 41  West end of E/W cave passage */
"You are at the west end of an E/W passage.  There is a hole on the ground\n"
"which leads down out of sight.",
/* 42  Horseshoe boulder room */
"You are in a room which is bare, except for a horseshoe shaped boulder\n"
"in the center.  Stairs lead down from here.",
/* 43  Empty room */
"You are in a room which is completely empty.  Doors lead out to the north\n"
"and east.",
/* 44  Blue room */
"You are in an empty room.  Interestingly enough, the stones in this\n"
"room are painted blue.  Doors lead out to the east and south.",
/* 45  Yellow room */
"You are in an empty room.  Interestingly enough, the stones in this\n"
"room are painted yellow.  Doors lead out to the south and west.",
/* 46  Red room */
"You are in an empty room.  Interestingly enough, the stones in this room\n"
"are painted red.  Doors lead out to the west and north.",
/* 47  Long n/s hallway */
"You are in the middle of a long north/south hallway.",
/* 48  3/4 north */
"You are 3/4 of the way towards the north end of a long north/south hallway.",
/* 49  North end of long hallway */
"You are at the north end of a long north/south hallway.  There are stairs\n"
"leading upwards.",
/* 50  3/4 south */
"You are 3/4 of the way towards the south end of a long north/south hallway.",
/* 51  South end of long hallway */
"You are at the south end of a long north/south hallway.  There is a hole\n"
"to the south.",
/* 52  Stair landing */
"You are at a landing in a stairwell which continues up and down.",
/* 53  Up/down staircase */
"You are at the continuation of an up/down staircase.",
/* 54  Top of staircase */
"You are at the top of a staircase leading down.  A crawlway leads off\n"
"to the northeast.",
/* 55  NE crawlway */
"You are in a crawlway that leads northeast or southwest.",
/* 56  Small crawlspace */
"You are in a small crawlspace.  There is a hole in the ground here, and\n"
"a small passage back to the southwest.",
/* 57  Gamma computing center */
"You are in the Gamma Computing Center.  An IBM 3090/600s is whirring\n"
"away in here.  There is an ethernet cable coming out of one of the units,\n"
"and going through the ceiling.  There is no console here on which you\n"
"could type.",
/* 58  Post office */
"You are near the remains of a post office.  There is a mail drop on the\n"
"face of the building, but you cannot see where it leads.  A path leads\n"
"back to the east, and a road leads to the north.",
/* 59  Main-Maple intersection */
"You are at the intersection of Main Street and Maple Ave.  Main street\n"
"runs north and south, and Maple Ave runs east off into the distance.\n"
"If you look north and east you can see many intersections, but all of\n"
"the buildings that used to stand here are gone.  Nothing remains except\n"
"street signs.\n"
"There is a road to the northwest leading to a gate that guards a building.",
/* 60  Main-Oaktree intersection */
"You are at the intersection of Main Street and the west end of Oaktree Ave.",
/* 61  Main-Vermont intersection */
"You are at the intersection of Main Street and the west end of Vermont Ave.",
/* 62  Main-Sycamore intersection */
"You are at the north end of Main Street at the west end of Sycamore Ave.",
/* 63  First-Maple intersection */
"You are at the south end of First Street at Maple Ave.",
/* 64  First-Oaktree intersection */
"You are at the intersection of First Street and Oaktree Ave.",
/* 65  First-Vermont intersection */
"You are at the intersection of First Street and Vermont Ave.",
/* 66  First-Sycamore intersection */
"You are at the north end of First Street at Sycamore Ave.",
/* 67  Second-Maple intersection */
"You are at the south end of Second Street at Maple Ave.",
/* 68  Second-Oaktree intersection */
"You are at the intersection of Second Street and Oaktree Ave.",
/* 69  Second-Vermont intersection */
"You are at the intersection of Second Street and Vermont Ave.",
/* 70  Second-Sycamore intersection */
"You are at the north end of Second Street at Sycamore Ave.",
/* 71  Third-Maple intersection */
"You are at the south end of Third Street at Maple Ave.",
/* 72  Third-Oaktree intersection */
"You are at the intersection of Third Street and Oaktree Ave.",
/* 73  Third-Vermont intersection */
"You are at the intersection of Third Street and Vermont Ave.",
/* 74  Third-Sycamore intersection */
"You are at the north end of Third Street at Sycamore Ave.",
/* 75  Fourth-Maple intersection */
"You are at the south end of Fourth Street at Maple Ave.",
/* 76  Fourth-Oaktree intersection */
"You are at the intersection of Fourth Street and Oaktree Ave.",
/* 77  Fourth-Vermont intersection */
"You are at the intersection of Fourth Street and Vermont Ave.",
/* 78  Fourth-Sycamore intersection */
"You are at the north end of Fourth Street at Sycamore Ave.",
/* 79  Fifth-Maple intersection */
"You are at the south end of Fifth Street at the east end of Maple Ave.",
/* 80  Fifth-Oaktree intersection */
"You are at the intersection of Fifth Street and the east end of Oaktree Ave.\n"
"There is a cliff off to the east.",
/* 81  Fifth-Vermont intersection */
"You are at the intersection of Fifth Street and the east end of Vermont Ave.",
/* 82  Fifth-Sycamore intersection */
"You are at the north end of Fifth Street and the east end of Sycamore Ave.",
/* 83  Museum entrance */
"You are in front of the Museum of Natural History.  A door leads into\n"
"the building to the north, and a road leads to the southeast.",
/* 84  Museum lobby */
"You are in the main lobby for the Museum of Natural History.  In the center\n"
"of the room is the huge skeleton of a dinosaur.  Doors lead out to the\n"
"south and east.",
/* 85  Geological display */
"You are in the geological display.  All of the objects that used to\n"
"be on display are missing.  There are rooms to the east, west, and\n"
"north.",
/* 86  Marine life area */
"You are in the marine life area.  The room is filled with fish tanks,\n"
"which are filled with dead fish that have apparently died due to\n"
"starvation.  Doors lead out to the south and east.",
/* 87  Maintenance room */
"You are in some sort of maintenance room for the museum.  There is a\n"
"switch on the wall labeled 'BL'.  There are doors to the west and north.",
/* 88  Classroom */
"You are in a classroom where school children were taught about natural\n"
"history.  On the blackboard is written, 'No children allowed downstairs.'\n"
"There is a door to the east with an 'exit' sign on it.  There is another\n"
"door to the west.",
/* 89  Vermont station */
"You are at the Vermont St. subway station.  A train is sitting here waiting.",
/* 90  Museum station */
"You are at the Museum subway stop.  A passage leads off to the north.",
/* 91  N/S tunnel */
"You are in a north/south tunnel.",
/* 92  North end of N/S tunnel */
"You are at the north end of a north/south tunnel.  Stairs lead up and\n"
"down from here.  There is a garbage disposal here.",
/* 93  Top of subway stairs */
"You are at the top of some stairs near the subway station.  There is\n"
"a door to the west.",
/* 94  Bottom of subway stairs */
"You are at the bottom of some stairs near the subway station.  There is\n"
"a room to the northeast.",
/* 95  Endgame computer room */
"You are in another computer room.  There is a computer in here larger\n"
"than you have ever seen.  It has no manufacturers name on it, but it\n"
"does have a sign that says: This machine's name is 'endgame'.  The\n"
"exit is to the southwest.  There is no console here on which you could\n"
"type.",
/* 96  Endgame N/S hallway */
"You are in a north/south hallway.",
/* 97  Question room 1 */
"You have reached a question room.  You must answer a question correctly in\n"
"order to get by.  Use the 'answer' command to answer the question.",
/* 98  Endgame N/S hallway */
"You are in a north/south hallway.",
/* 99  Question room 2 */
"You are in a second question room.",
/* 100  Endgame N/S hallway */
"You are in a north/south hallway.",
/* 101  Question room 3 */
"You are in a third question room.",
/* 102  Endgame treasure room */
"You are in the endgame treasure room.  A door leads out to the north, and\n"
"a hallway leads to the south.",
/* 103  Winner's room */
"You are in the winner's room.  A door leads back to the south.",
/* 104  PC area */
"You have reached a dead end.  There is a PC on the floor here.  Above\n"
"it is a sign that reads:\n"
"          Type the 'reset' command to type on the PC.\n"
"A hole leads north."
};

/* ============================================================
 * ROOM SHORT NAMES
 * ============================================================ */

const char *room_name[NUM_ROOMS] = {
    "Treasure room",             /*  0 */
    "Dead end",                  /*  1 */
    "E/W Dirt road",             /*  2 */
    "Fork",                      /*  3 */
    "NE/SW road",                /*  4 */
    "Building front",            /*  5 */
    "SE/NW road",                /*  6 */
    "Bear hangout",              /*  7 */
    "Old Building hallway",      /*  8 */
    "Mailroom",                  /*  9 */
    "Computer room",             /* 10 */
    "Meadow",                    /* 11 */
    "Receiving room",            /* 12 */
    "Northbound Hallway",        /* 13 */
    "Sauna",                     /* 14 */
    "End of N/S Hallway",        /* 15 */
    "Weight room",               /* 16 */
    "Maze button room",          /* 17 */
    "Maze",                      /* 18 */
    "Maze",                      /* 19 */
    "Maze",                      /* 20 */
    "Maze",                      /* 21 */
    "Maze",                      /* 22 */
    "Reception area",            /* 23 */
    "Health Club front",         /* 24 */
    "Lakefront North",           /* 25 */
    "Lakefront South",           /* 26 */
    "Hidden area",               /* 27 */
    "Cave Entrance",             /* 28 */
    "Misty Room",                /* 29 */
    "Cave E/W passage",          /* 30 */
    "N/S/W Junction",            /* 31 */
    "North end of cave passage", /* 32 */
    "South end of cave passage", /* 33 */
    "Bedroom",                   /* 34 */
    "Bathroom",                  /* 35 */
    "Urinal",                    /* 36 */
    "NE end of NE/SW cave passage", /* 37 */
    "NE/SW-E/W junction",        /* 38 */
    "SW end of NE/SW cave passage", /* 39 */
    "East end of E/W cave passage", /* 40 */
    "West end of E/W cave passage", /* 41 */
    "Horseshoe boulder room",    /* 42 */
    "Empty room",                /* 43 */
    "Blue room",                 /* 44 */
    "Yellow room",               /* 45 */
    "Red room",                  /* 46 */
    "Long n/s hallway",          /* 47 */
    "3/4 north",                 /* 48 */
    "North end of long hallway", /* 49 */
    "3/4 south",                 /* 50 */
    "South end of long hallway", /* 51 */
    "Stair landing",             /* 52 */
    "Up/down staircase",         /* 53 */
    "Top of staircase.",         /* 54 */
    "NE crawlway",               /* 55 */
    "Small crawlspace",          /* 56 */
    "Gamma computing center",    /* 57 */
    "Post office",               /* 58 */
    "Main-Maple intersection",   /* 59 */
    "Main-Oaktree intersection", /* 60 */
    "Main-Vermont intersection", /* 61 */
    "Main-Sycamore intersection",/* 62 */
    "First-Maple intersection",  /* 63 */
    "First-Oaktree intersection",/* 64 */
    "First-Vermont intersection",/* 65 */
    "First-Sycamore intersection",/* 66 */
    "Second-Maple intersection", /* 67 */
    "Second-Oaktree intersection",/* 68 */
    "Second-Vermont intersection",/* 69 */
    "Second-Sycamore intersection",/* 70 */
    "Third-Maple intersection",  /* 71 */
    "Third-Oaktree intersection",/* 72 */
    "Third-Vermont intersection",/* 73 */
    "Third-Sycamore intersection",/* 74 */
    "Fourth-Maple intersection", /* 75 */
    "Fourth-Oaktree intersection",/* 76 */
    "Fourth-Vermont intersection",/* 77 */
    "Fourth-Sycamore intersection",/* 78 */
    "Fifth-Maple intersection",  /* 79 */
    "Fifth-Oaktree intersection",/* 80 */
    "Fifth-Vermont intersection",/* 81 */
    "Fifth-Sycamore intersection",/* 82 */
    "Museum entrance",           /* 83 */
    "Museum lobby",              /* 84 */
    "Geological display",        /* 85 */
    "Marine life area",          /* 86 */
    "Maintenance room",          /* 87 */
    "Classroom",                 /* 88 */
    "Vermont station",           /* 89 */
    "Museum station",            /* 90 */
    "N/S tunnel",                /* 91 */
    "North end of N/S tunnel",   /* 92 */
    "Top of subway stairs",      /* 93 */
    "Bottom of subway stairs",   /* 94 */
    "Endgame computer room",     /* 95 */
    "Endgame N/S hallway",       /* 96 */
    "Question room 1",           /* 97 */
    "Endgame N/S hallway",       /* 98 */
    "Question room 2",           /* 99 */
    "Endgame N/S hallway",       /* 100 */
    "Question room 3",           /* 101 */
    "Endgame treasure room",     /* 102 */
    "Winner's room",             /* 103 */
    "PC area"                    /* 104 */
};

/* Lowercase hyphenated names for unix ls/cd (computed from room_name) */
const char *room_short[NUM_ROOMS] = {
    "treasure-room",              /*  0 */
    "dead-end",                   /*  1 */
    "e-w-dirt-road",              /*  2 */
    "fork",                       /*  3 */
    "ne-sw-road",                 /*  4 */
    "building-front",             /*  5 */
    "se-nw-road",                 /*  6 */
    "bear-hangout",               /*  7 */
    "old-building-hallway",       /*  8 */
    "mailroom",                   /*  9 */
    "computer-room",              /* 10 */
    "meadow",                     /* 11 */
    "receiving-room",             /* 12 */
    "northbound-hallway",         /* 13 */
    "sauna",                      /* 14 */
    "end-of-n-s-hallway",         /* 15 */
    "weight-room",                /* 16 */
    "maze-button-room",           /* 17 */
    "maze",                       /* 18 */
    "maze",                       /* 19 */
    "maze",                       /* 20 */
    "maze",                       /* 21 */
    "maze",                       /* 22 */
    "reception-area",             /* 23 */
    "health-club-front",          /* 24 */
    "lakefront-north",            /* 25 */
    "lakefront-south",            /* 26 */
    "hidden-area",                /* 27 */
    "cave-entrance",              /* 28 */
    "misty-room",                 /* 29 */
    "cave-e-w-passage",           /* 30 */
    "n-s-w-junction",             /* 31 */
    "north-end-of-cave-passage",  /* 32 */
    "south-end-of-cave-passage",  /* 33 */
    "bedroom",                    /* 34 */
    "bathroom",                   /* 35 */
    "urinal",                     /* 36 */
    "ne-end-of-ne-sw-cave-passage", /* 37 */
    "ne-sw-e-w-junction",         /* 38 */
    "sw-end-of-ne-sw-cave-passage", /* 39 */
    "east-end-of-e-w-cave-passage", /* 40 */
    "west-end-of-e-w-cave-passage", /* 41 */
    "horseshoe-boulder-room",     /* 42 */
    "empty-room",                 /* 43 */
    "blue-room",                  /* 44 */
    "yellow-room",                /* 45 */
    "red-room",                   /* 46 */
    "long-n-s-hallway",           /* 47 */
    "3-4-north",                  /* 48 */
    "north-end-of-long-hallway",  /* 49 */
    "3-4-south",                  /* 50 */
    "south-end-of-long-hallway",  /* 51 */
    "stair-landing",              /* 52 */
    "up-down-staircase",          /* 53 */
    "top-of-staircase.",          /* 54 */
    "ne-crawlway",                /* 55 */
    "small-crawlspace",           /* 56 */
    "gamma-computing-center",     /* 57 */
    "post-office",                /* 58 */
    "main-maple-intersection",    /* 59 */
    "main-oaktree-intersection",  /* 60 */
    "main-vermont-intersection",  /* 61 */
    "main-sycamore-intersection", /* 62 */
    "first-maple-intersection",   /* 63 */
    "first-oaktree-intersection", /* 64 */
    "first-vermont-intersection", /* 65 */
    "first-sycamore-intersection",/* 66 */
    "second-maple-intersection",  /* 67 */
    "second-oaktree-intersection",/* 68 */
    "second-vermont-intersection",/* 69 */
    "second-sycamore-intersection",/* 70 */
    "third-maple-intersection",   /* 71 */
    "third-oaktree-intersection", /* 72 */
    "third-vermont-intersection", /* 73 */
    "third-sycamore-intersection",/* 74 */
    "fourth-maple-intersection",  /* 75 */
    "fourth-oaktree-intersection",/* 76 */
    "fourth-vermont-intersection",/* 77 */
    "fourth-sycamore-intersection",/* 78 */
    "fifth-maple-intersection",   /* 79 */
    "fifth-oaktree-intersection", /* 80 */
    "fifth-vermont-intersection", /* 81 */
    "fifth-sycamore-intersection",/* 82 */
    "museum-entrance",            /* 83 */
    "museum-lobby",               /* 84 */
    "geological-display",         /* 85 */
    "marine-life-area",           /* 86 */
    "maintenance-room",           /* 87 */
    "classroom",                  /* 88 */
    "vermont-station",            /* 89 */
    "museum-station",             /* 90 */
    "n-s-tunnel",                 /* 91 */
    "north-end-of-n-s-tunnel",    /* 92 */
    "top-of-subway-stairs",       /* 93 */
    "bottom-of-subway-stairs",    /* 94 */
    "endgame-computer-room",      /* 95 */
    "endgame-n-s-hallway",        /* 96 */
    "question-room-1",            /* 97 */
    "endgame-n-s-hallway",        /* 98 */
    "question-room-2",            /* 99 */
    "endgame-n-s-hallway",        /* 100 */
    "question-room-3",            /* 101 */
    "endgame-treasure-room",      /* 102 */
    "winner's-room",              /* 103 */
    "pc-area"                     /* 104 */
};

/* ============================================================
 * DUNGEON MAP  [room][dir] = dest | ROOM_NONE | ROOM_SPECIAL
 * Directions: N S E W NE SE NW SW UP DOWN IN OUT
 * ROOM_NONE=-1, ROOM_SPECIAL=127 (original 255 → 127 for int8_t)
 * ============================================================ */
#define S ROOM_SPECIAL
#define N ROOM_NONE
const int8_t dungeon_map[NUM_ROOMS][NUM_DIRS] = {
/*        N   S   E   W  NE  SE  NW  SW  UP  DN  IN  OT */
/* 0 */ { 96,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/* 1 */ {  N,  N,  2,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/* 2 */ {  N,  N,  3,  1,  N,  N,  N,  N,  N,  N,  N,  N },
/* 3 */ {  N,  N,  N,  2,  4,  6,  N,  N,  N,  N,  N,  N },
/* 4 */ {  N,  N,  N,  N,  5,  N,  N,  3,  N,  N,  N,  N },
/* 5 */ {  N,  N,  N,  N,  S,  N,  N,  4,  N,  N,  S,  N },
/* 6 */ {  N,  N,  N,  N,  N,  7,  3,  N,  N,  N,  N,  N },
/* 7 */ {  N,  N,  N,  N,  N,  S,  6, 27,  N,  N,  N,  N },
/* 8 */ {  S,  5,  9, 10,  N,  N,  N,  5,  N,  N,  N,  5 },
/* 9 */ {  N,  N,  N,  8,  N,  N,  N,  N,  N,  N,  N,  N },
/*10 */ {  N,  N,  8,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*11 */ {  N,  8,  N, 58,  N,  N,  N,  N,  N,  N,  N,  N },
/*12 */ {  N,  N, 13,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*13 */ { 15,  N, 14, 12,  N,  N,  N,  N,  N,  N,  N,  N },
/*14 */ {  N,  N,  N, 13,  N,  N,  N,  N,  N,  N,  N,  N },
/*15 */ {  N, 13, 16,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*16 */ {  N,  N,  N, 15,  N,  N,  N,  N,  N, 17, 16,  N },
/*17 */ {  N,  N, 17, 17, 17, 17,  S, 17,  S, 17,  N,  N },
/*18 */ { 18, 18, 18, 18, 18,  N, 18, 18, 19, 18,  N,  N },
/*19 */ {  N, 18, 18, 19, 19, 20, 19, 19,  N, 18,  N,  N },
/*20 */ {  N,  N,  N, 18,  N,  N,  N,  N,  N, 21,  N,  N },
/*21 */ {  N,  N,  N,  N,  N, 20, 22,  N,  N,  N,  N,  N },
/*22 */ { 18, 18, 18, 18, 16, 18, 23, 18, 18, 18, 18, 18 },
/*23 */ {  N,  S,  N,  N,  N, 19,  N,  N,  N,  N,  N,  N },
/*24 */ { 23, 25,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*25 */ { 24,  S,  N,  N,  N,  N,  N,  N,  N,  N,  S,  N },
/*26 */ {  S, 28,  N,  N,  N,  N,  N,  N,  N,  N,  S,  N },
/*27 */ {  N,  N,  N,  N,  7,  N,  N,  N,  N,  N,  N,  N },
/*28 */ { 26,  S,  N,  N,  N,  N,  N,  N,  N,  N,  S,  N },
/*29 */ {  N,  N, 30,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*30 */ {  N,  N, 31, 29,  N,  N,  N,  N,  N,  N,  N,  N },
/*31 */ { 32, 33,  N, 30,  N,  N,  N,  N,  N,  N,  N,  N },
/*32 */ {  N, 31,  N,  S,  N,  N,  N,  N,  N, 34,  N,  N },
/*33 */ { 31,  N,  N,  N,  N,  N,  N,  N,  N, 35,  N,  N },
/*34 */ {  N, 35,  N,  N,  N,  N,  N,  N, 32, 37,  N,  N },
/*35 */ { 34,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*36 */ {  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*37 */ {  N,  N,  N,  N,  N,  N,  N, 38, 34,  N,  N,  N },
/*38 */ {  N,  N, 40, 41, 37,  N,  N, 39,  N,  N,  N,  N },
/*39 */ {  N,  N,  N,  N, 38,  N,  N,  N,  N,  N,  N,  N },
/*40 */ {  N,  N,  N, 38,  N,  N,  N,  N, 42,  N,  N,  N },
/*41 */ {  N,  N, 38,  N,  N,  N,  N,  N,  N, 43,  N,  N },
/*42 */ {  N,  N,  N,  N,  N,  N,  N,  N,  N, 40,  N,  N },
/*43 */ { 44,  N, 46,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*44 */ {  N, 43, 45,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*45 */ {  N, 46,  N, 44,  N,  N,  N,  N,  N,  N,  N,  N },
/*46 */ { 45,  N,  N, 43,  N,  N,  N,  N,  N,  S,  N,  N },
/*47 */ { 48, 50,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*48 */ { 49, 47,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*49 */ {  N, 48,  N,  N,  N,  N,  N,  N, 52,  N,  N,  N },
/*50 */ { 47, 51,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*51 */ { 50,104,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*52 */ {  N,  N,  N,  N,  N,  N,  N,  N, 53, 49,  N,  N },
/*53 */ {  N,  N,  N,  N,  N,  N,  N,  N, 54, 52,  N,  N },
/*54 */ {  N,  N,  N,  N, 55,  N,  N,  N,  N, 53,  N,  N },
/*55 */ {  N,  N,  N,  N, 56,  N,  N, 54,  N,  N,  N, 54 },
/*56 */ {  N,  N,  N,  N,  N,  N,  N, 55,  N, 31,  N,  N },
/*57 */ {  N,  N, 32,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*58 */ { 59,  N, 11,  N,  N,  N,  N,  N,  N,  N,  S,  S },
/*59 */ { 60, 58, 63,  N,  N,  N,  S,  N,  N,  N,  S,  S },
/*60 */ { 61, 59, 64,  N,  N,  N,  N,  N,  N,  N,  S,  S },
/*61 */ { 62, 60, 65,  N,  N,  N,  N,  N,  N,  N,  S,  S },
/*62 */ {  N, 61, 66,  N,  N,  N,  N,  N,  N,  N,  S,  S },
/*63 */ { 64,  N, 67, 59,  N,  N,  N,  N,  N,  N,  S,  S },
/*64 */ { 65, 63, 68, 60,  N,  N,  N,  N,  N,  N,  S,  S },
/*65 */ { 66, 64, 69, 61,  N,  N,  N,  N,  N,  N,  S,  S },
/*66 */ {  N, 65, 70, 62,  N,  N,  N,  N,  N,  N,  S,  S },
/*67 */ { 68,  N, 71, 63,  N,  N,  N,  N,  N,  N,  S,  S },
/*68 */ { 69, 67, 72, 64,  N,  N,  N,  N,  N,  N,  S,  S },
/*69 */ { 70, 68, 73, 65,  N,  N,  N,  N,  N,  N,  S,  S },
/*70 */ {  N, 69, 74, 66,  N,  N,  N,  N,  N,  N,  S,  S },
/*71 */ { 72,  N, 75, 67,  N,  N,  N,  N,  N,  N,  S,  S },
/*72 */ { 73, 71, 76, 68,  N,  N,  N,  N,  N,  N,  S,  S },
/*73 */ { 74, 72, 77, 69,  N,  N,  N,  N,  N,  N,  S,  S },
/*74 */ {  N, 73, 78, 70,  N,  N,  N,  N,  N,  N,  S,  S },
/*75 */ { 76,  N, 79, 71,  N,  N,  N,  N,  N,  N,  S,  S },
/*76 */ { 77, 75, 80, 72,  N,  N,  N,  N,  N,  N,  S,  S },
/*77 */ { 78, 76, 81, 73,  N,  N,  N,  N,  N,  N,  S,  S },
/*78 */ {  N, 77, 82, 74,  N,  N,  N,  N,  N,  N,  S,  S },
/*79 */ { 80,  N,  N, 75,  N,  N,  N,  N,  N,  N,  S,  S },
/*80 */ { 81, 79,  S, 76,  N,  N,  N,  N,  N,  N,  S,  S },
/*81 */ { 82, 80,  N, 77,  N,  N,  N,  N,  N,  N,  S,  S },
/*82 */ {  N, 81,  N, 78,  N,  N,  N,  N,  N,  N,  S,  S },
/*83 */ { 84,  N,  N,  N,  N, 59,  N,  N,  N,  N,  S,  S },
/*84 */ {  N, 83, 85,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*85 */ { 86,  N, 87, 84,  N,  N,  N,  N,  N,  N,  N,  N },
/*86 */ {  N, 85, 88,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*87 */ { 88,  N,  N, 85,  N,  N,  N,  N,  N,  N,  N,  N },
/*88 */ {  N, 87,  S, 86,  N,  N,  N,  N,  N,  N,  N,  N },
/*89 */ {  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  S,  N },
/*90 */ { 91,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*91 */ { 92, 90,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*92 */ {  N, 91,  N,  N,  N,  N,  N,  N, 93, 94,  N,  N },
/*93 */ {  N,  N,  N, 88,  N,  N,  N,  N,  N, 92,  N,  N },
/*94 */ {  N,  N,  N,  N, 95,  N,  N,  N, 92,  N,  N,  N },
/*95 */ {  N,  N,  N,  N,  N,  N,  N, 94,  N,  N,  N,  N },
/*96 */ { 97,  0,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*97 */ {  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*98 */ { 99, 97,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*99 */ {  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*100*/ {101, 99,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*101*/ {  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*102*/ {103,101,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*103*/ {  N,102,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N },
/*104*/ { 51,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N,  N }
};
#undef S
#undef N

/* ============================================================
 * LIGHT ROOMS (no lamp needed), terminated by 0xFF
 * ============================================================ */
const uint8_t light_rooms[] = {
     0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13,
    24, 25, 26, 27, 28,
    58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
    72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83,
    0xFF
};

/* ============================================================
 * REGULAR OBJECT DATA (indices 0-27)
 * ============================================================ */
const char *obj_room_msg[NUM_OBJS] = {
    "There is a shovel here.",                          /*  0 shovel    */
    "There is a lamp nearby.",                          /*  1 lamp      */
    "There is a CPU card here.",                        /*  2 cpu       */
    "There is some food here.",                         /*  3 food      */
    "There is a shiny brass key here.",                 /*  4 key       */
    "There is a slip of paper here.",                   /*  5 paper     */
    "There is a wax statuette of Richard Stallman here.", /*  6 rms     */
    "There is a shimmering diamond here.",              /*  7 diamond   */
    "There is a 10 pound weight here.",                 /*  8 weight    */
    "There is a life preserver here.",                  /*  9 life      */
    "There is an emerald bracelet here.",               /* 10 emerald   */
    "There is a gold bar here.",                        /* 11 gold      */
    "There is a platinum bar here.",                    /* 12 platinum  */
    "There is a beach towel on the ground here.",       /* 13 towel     */
    "There is an axe here.",                            /* 14 axe       */
    "There is a silver bar here.",                      /* 15 silver    */
    "There is a bus driver's license here.",            /* 16 license   */
    "There are some valuable coins here.",              /* 17 coins     */
    "There is a jewel-encrusted egg here.",             /* 18 egg       */
    "There is a glass jar here.",                       /* 19 jar       */
    "There is a dinosaur bone here.",                   /* 20 bone      */
    "There is a packet of nitric acid here.",           /* 21 nitric    */
    "There is a packet of glycerine here.",             /* 22 glycerine */
    "There is a valuable ruby here.",                   /* 23 ruby      */
    "There is a valuable amethyst here.",               /* 24 amethyst  */
    "The Mona Lisa is here.",                           /* 25 mona      */
    "There is a 100 dollar bill here.",                 /* 26 bill      */
    "There is a floppy disk here."                      /* 27 floppy    */
};

const char *obj_inv_msg[NUM_OBJS] = {
    "A shovel",         /*  0 */
    "A lamp",           /*  1 */
    "A computer board", /*  2 */
    "Some food",        /*  3 */
    "A brass key",      /*  4 */
    "A slip of paper",  /*  5 */
    "An RMS statuette", /*  6 */
    "A diamond",        /*  7 */
    "A weight",         /*  8 */
    "A life preserver", /*  9 */
    "A bracelet",       /* 10 */
    "A gold bar",       /* 11 */
    "A platinum bar",   /* 12 */
    "A beach towel",    /* 13 */
    "An axe",           /* 14 */
    "A silver bar",     /* 15 */
    "A license",        /* 16 */
    "Some valuable coins", /* 17 */
    "A valuable egg",   /* 18 */
    "A glass jar",      /* 19 */
    "A bone",           /* 20 */
    "Some nitric acid", /* 21 */
    "Some glycerine",   /* 22 */
    "A ruby",           /* 23 */
    "An amethyst",      /* 24 */
    "The Mona Lisa",    /* 25 */
    "A $100 bill",      /* 26 */
    "A floppy disk"     /* 27 */
};

/* NULL means "I see nothing special about that." */
const char *obj_phys_desc[NUM_OBJS] = {
    /* 0 shovel */
    "It is a normal shovel with a price tag attached that says $19.99.",
    /* 1 lamp */
    "The lamp is hand-crafted by Geppetto.",
    /* 2 cpu */
    "The CPU board has a VAX chip on it.  It seems to have\n"
    "2 Megabytes of RAM onboard.",
    /* 3 food */
    "It looks like some kind of meat.  Smells pretty bad.",
    /* 4 key */
    NULL,
    /* 5 paper */
    "The paper says: Don't forget to type 'help' for help.  Also, remember\n"
    "this word: 'worms'",
    /* 6 rms */
    "The statuette is of the likeness of Richard Stallman, the author of the\n"
    "famous EMACS editor.  You notice that he is not wearing any shoes.",
    /* 7 diamond */
    NULL,
    /* 8 weight */
    "You observe that the weight is heavy.",
    /* 9 life preserver */
    "It says S. S. Minnow.",
    /* 10 emerald */
    NULL,
    /* 11 gold */
    NULL,
    /* 12 platinum */
    NULL,
    /* 13 towel */
    "It has a picture of snoopy on it.",
    /* 14 axe */
    NULL,
    /* 15 silver */
    NULL,
    /* 16 license */
    "It has your picture on it!",
    /* 17 coins */
    "They are old coins from the 19th century.",
    /* 18 egg */
    "It is a valuable Fabrege egg.",
    /* 19 jar */
    "It is a plain glass jar.",
    /* 20 bone */
    NULL,
    /* 21 nitric */
    NULL,
    /* 22 glycerine */
    NULL,
    /* 23 ruby */
    NULL,
    /* 24 amethyst */
    NULL,
    /* 25 mona */
    NULL,
    /* 26 bill */
    NULL,
    /* 27 floppy */
    NULL
};

const uint8_t obj_weight[NUM_OBJS] = {
    2,1,1,1,1,0,2,2,10,3,1,1,1,0,1,1,0,1,1,1,1,0,0,2,2,1,0,0
};

const uint8_t obj_pts[NUM_OBJS] = {
    0,0,0,0,0,0,0,10,0,0,10,10,10,0,0,10,0,10,10,0,0,0,0,10,10,10,10,0
};

const char *obj_file[NUM_OBJS] = {
    "shovel.o","lamp.o","cpu.o","food.o","key.o","paper.o",
    "rms.o","diamond.o","weight.o","preserver.o","bracelet.o",
    "gold.o","platinum.o","towel.o","axe.o","silver.o","license.o",
    "coins.o","egg.o","jar.o","bone.o","nitric.o","glycerine.o",
    "ruby.o","amethyst.o","mona.o","bill.o","floppy.o"
};

/* ============================================================
 * PERMANENT OBJECT DATA (index by abs(pobj_id), 1-based)
 * NULL means no room message / no examine text
 * ============================================================ */
const char *pobj_room_msg[NUM_POBJS] = {
    NULL,                                          /*  0 unused       */
    "There is a large boulder here.",              /*  1 boulder      */
    NULL,                                          /*  2 tree         */
    "There is a ferocious bear here!",             /*  3 bear         */
    NULL,                                          /*  4 bin          */
    NULL,                                          /*  5 computer     */
    "There is a worthless pile of protoplasm here.", /*  6 protoplasm */
    NULL,                                          /*  7 dial         */
    NULL,                                          /*  8 button       */
    NULL,                                          /*  9 chute        */
    NULL,                                          /* 10 painting     */
    NULL,                                          /* 11 bed          */
    NULL,                                          /* 12 urinal       */
    NULL,                                          /* 13 urine        */
    NULL,                                          /* 14 pipes        */
    "There is a box with a slit in it, bolted to the wall here.", /* 15 box */
    NULL,                                          /* 16 cable        */
    NULL,                                          /* 17 mail         */
    "There is a bus here.",                        /* 18 bus          */
    NULL,                                          /* 19 gate         */
    NULL,                                          /* 20 cliff        */
    NULL,                                          /* 21 dinosaur     */
    NULL,                                          /* 22 fish         */
    NULL,                                          /* 23 tanks        */
    NULL,                                          /* 24 switch       */
    NULL,                                          /* 25 blackboard   */
    NULL,                                          /* 26 disposal     */
    NULL,                                          /* 27 ladder       */
    NULL,                                          /* 28 train        */
    NULL,                                          /* 29 pc           */
    NULL,                                          /* 30 coconut      */
    NULL,                                          /* 31 (unused)     */
    NULL                                           /* 32 lake         */
};

const char *pobj_exam_desc[NUM_POBJS] = {
    NULL,                                          /*  0 unused       */
    "It is just a boulder.  It cannot be moved.",  /*  1 boulder      */
    "They are palm trees with a bountiful supply of coconuts in them.", /* 2 tree */
    "It looks like a grizzly to me.",              /*  3 bear         */
    "All of the bins are empty.  Looking closely you can see that there\n"
    "are names written at the bottom of each bin, but most of them are\n"
    "faded away so that you cannot read them.  You can only make out three\n"
    "names:\n"
    "                   Jeffrey Collier\n"
    "                   Robert Toukmond\n"
    "                   Thomas Stock\n",           /*  4 bin          */
    NULL,                                          /*  5 computer     */
    "It is just a garbled mess.",                  /*  6 protoplasm   */
    "The dial points to a temperature scale which has long since faded away.", /* 7 dial */
    NULL,                                          /*  8 button       */
    NULL,                                          /*  9 chute        */
    "It is a velvet painting of Elvis Presley.  It seems to be nailed to the\n"
    "wall, and you cannot move it.",               /* 10 painting     */
    "It is a queen sized bed, with a very firm mattress.", /* 11 bed  */
    "The urinal is very clean compared with everything else in the cave.  There\n"
    "isn't even any rust.  Upon close examination you realize that the drain at the\n"
    "bottom is missing, and there is just a large hole leading down the\n"
    "pipes into nowhere.  The hole is too small for a person to fit in.  The\n"
    "flush handle is so clean that you can see your reflection in it.", /* 12 urinal */
    NULL,                                          /* 13 urine        */
    NULL,                                          /* 14 pipes        */
    "The box has a slit in the top of it, and on it, in sloppy handwriting, is\n"
    "written: 'For key upgrade, put key in here.'", /* 15 box         */
    NULL,                                          /* 16 cable        */
    "It says 'express mail' on it.",               /* 17 mail         */
    "It is a 35 passenger bus with the company name 'mobytours' on it.", /* 18 bus */
    "It is a large metal gate that is too big to climb over.", /* 19 gate */
    "It is a HIGH cliff.",                         /* 20 cliff        */
    "Unfortunately you do not know enough about dinosaurs to tell very much about\n"
    "it.  It is very big, though.",                /* 21 dinosaur     */
    "The fish look like they were once quite beautiful.", /* 22 fish   */
    NULL,                                          /* 23 tanks        */
    NULL,                                          /* 24 switch       */
    NULL,                                          /* 25 blackboard   */
    NULL,                                          /* 26 disposal     */
    "It is a normal ladder that is permanently attached to the hole.", /* 27 ladder */
    "It is a passenger train that is ready to go.", /* 28 train       */
    "It is a personal computer that has only one floppy disk drive.", /* 29 pc */
    NULL,                                          /* 30 coconut      */
    NULL,                                          /* 31 (unused)     */
    NULL                                           /* 32 lake         */
};

/* ============================================================
 * OBJECT NAME LOOKUP TABLE
 * num: 0-27 = regular, negative = pobj, OBJ_SPECIAL for 'special'
 * Terminated by NULL word entry.
 * ============================================================ */
const struct obj_name_entry obj_name_table[] = {
    { "shovel",     OBJ_SHOVEL    },
    { "lamp",       OBJ_LAMP      },
    { "cpu",        OBJ_CPU       },
    { "board",      OBJ_CPU       },
    { "card",       OBJ_CPU       },
    { "chip",       OBJ_CPU       },
    { "food",       OBJ_FOOD      },
    { "key",        OBJ_KEY       },
    { "paper",      OBJ_PAPER     },
    { "slip",       OBJ_PAPER     },
    { "rms",        OBJ_RMS       },
    { "statue",     OBJ_RMS       },
    { "statuette",  OBJ_RMS       },
    { "stallman",   OBJ_RMS       },
    { "diamond",    OBJ_DIAMOND   },
    { "weight",     OBJ_WEIGHT    },
    { "life",       OBJ_LIFE      },
    { "preserver",  OBJ_LIFE      },
    { "bracelet",   OBJ_EMERALD   },
    { "emerald",    OBJ_EMERALD   },
    { "gold",       OBJ_GOLD      },
    { "platinum",   OBJ_PLATINUM  },
    { "towel",      OBJ_TOWEL     },
    { "beach",      OBJ_TOWEL     },
    { "axe",        OBJ_AXE       },
    { "silver",     OBJ_SILVER    },
    { "license",    OBJ_LICENSE   },
    { "coins",      OBJ_COINS     },
    { "egg",        OBJ_EGG       },
    { "jar",        OBJ_JAR       },
    { "bone",       OBJ_BONE      },
    { "acid",       OBJ_NITRIC    },
    { "nitric",     OBJ_NITRIC    },
    { "glycerine",  OBJ_GLYCERINE },
    { "ruby",       OBJ_RUBY      },
    { "amethyst",   OBJ_AMETHYST  },
    { "mona",       OBJ_MONA      },
    { "bill",       OBJ_BILL      },
    { "floppy",     OBJ_FLOPPY    },
    { "disk",       OBJ_FLOPPY    },
    { "boulder",    POBJ_BOULDER  },
    { "tree",       POBJ_TREE     },
    { "trees",      POBJ_TREE     },
    { "palm",       POBJ_TREE     },
    { "bear",       POBJ_BEAR     },
    { "bin",        POBJ_BIN      },
    { "bins",       POBJ_BIN      },
    { "cabinet",    POBJ_COMPUTER },
    { "computer",   POBJ_COMPUTER },
    { "vax",        POBJ_COMPUTER },
    { "ibm",        POBJ_COMPUTER },
    { "protoplasm", POBJ_PROTOPLASM },
    { "dial",       POBJ_DIAL     },
    { "button",     POBJ_BUTTON   },
    { "chute",      POBJ_CHUTE    },
    { "painting",   POBJ_PAINTING },
    { "bed",        POBJ_BED      },
    { "urinal",     POBJ_URINAL   },
    { "urine",      POBJ_URINE    },
    { "pipes",      POBJ_PIPES    },
    { "pipe",       POBJ_PIPES    },
    { "box",        POBJ_BOX      },
    { "slit",       POBJ_BOX      },
    { "cable",      POBJ_CABLE    },
    { "ethernet",   POBJ_CABLE    },
    { "mail",       POBJ_MAIL     },
    { "drop",       POBJ_MAIL     },
    { "bus",        POBJ_BUS      },
    { "gate",       POBJ_GATE     },
    { "cliff",      POBJ_CLIFF    },
    { "skeleton",   POBJ_DINOSAUR },
    { "dinosaur",   POBJ_DINOSAUR },
    { "fish",       POBJ_FISH     },
    { "tanks",      POBJ_TANKS    },
    { "tank",       POBJ_TANKS    },
    { "switch",     POBJ_SWITCH   },
    { "blackboard", POBJ_BLACKBOARD },
    { "disposal",   POBJ_DISPOSAL },
    { "garbage",    POBJ_DISPOSAL },
    { "ladder",     POBJ_LADDER   },
    { "subway",     POBJ_TRAIN    },
    { "train",      POBJ_TRAIN    },
    { "pc",         POBJ_PC       },
    { "drive",      POBJ_PC       },
    { "coconut",    POBJ_COCONUT  },
    { "coconuts",   POBJ_COCONUT  },
    { "lake",       POBJ_LAKE     },
    { "water",      POBJ_LAKE     },
    { NULL,         0             }  /* terminator */
};

const int obj_name_table_size = 84; /* entries excluding terminator */

/* ============================================================
 * IGNORED WORDS in verb parsing
 * ============================================================ */
const char *ignore_words[] = { "the", "to", "at", NULL };
const int ignore_words_size = 3;

/* ============================================================
 * ROOM SILENT OBJECTS (constant, permanent, never change)
 * Each row has up to 4 entries; 0 terminates (all valid pobjs negative)
 * ============================================================ */
const int8_t room_silent[NUM_ROOMS][4] = {
/*  0 */ {  0,  0,  0,  0 },
/*  1 */ { POBJ_TREE, POBJ_COCONUT, 0, 0 },
/*  2 */ { POBJ_TREE, POBJ_COCONUT, 0, 0 },
/*  3 */ {  0,  0,  0,  0 },
/*  4 */ {  0,  0,  0,  0 },
/*  5 */ {  0,  0,  0,  0 },
/*  6 */ {  0,  0,  0,  0 },
/*  7 */ {  0,  0,  0,  0 },
/*  8 */ {  0,  0,  0,  0 },
/*  9 */ { POBJ_BIN, 0, 0, 0 },
/* 10 */ { POBJ_COMPUTER, 0, 0, 0 },
/* 11 */ {  0,  0,  0,  0 },
/* 12 */ {  0,  0,  0,  0 },
/* 13 */ {  0,  0,  0,  0 },
/* 14 */ { POBJ_DIAL, 0, 0, 0 },
/* 15 */ {  0,  0,  0,  0 },
/* 16 */ { POBJ_LADDER, 0, 0, 0 },
/* 17 */ { POBJ_BUTTON, POBJ_LADDER, 0, 0 },
/* 18 */ {  0,  0,  0,  0 },
/* 19 */ {  0,  0,  0,  0 },
/* 20 */ {  0,  0,  0,  0 },
/* 21 */ {  0,  0,  0,  0 },
/* 22 */ {  0,  0,  0,  0 },
/* 23 */ {  0,  0,  0,  0 },
/* 24 */ {  0,  0,  0,  0 },
/* 25 */ { POBJ_LAKE, 0, 0, 0 },
/* 26 */ { POBJ_LAKE, 0, 0, 0 },
/* 27 */ {  0,  0,  0,  0 },
/* 28 */ { POBJ_CHUTE, 0, 0, 0 },
/* 29 */ {  0,  0,  0,  0 },
/* 30 */ {  0,  0,  0,  0 },
/* 31 */ {  0,  0,  0,  0 },
/* 32 */ {  0,  0,  0,  0 },
/* 33 */ {  0,  0,  0,  0 },
/* 34 */ { POBJ_PAINTING, POBJ_BED, 0, 0 },
/* 35 */ { POBJ_URINAL, POBJ_PIPES, 0, 0 },
/* 36 */ {  0,  0,  0,  0 },
/* 37 */ {  0,  0,  0,  0 },
/* 38 */ {  0,  0,  0,  0 },
/* 39 */ {  0,  0,  0,  0 },
/* 40 */ {  0,  0,  0,  0 },
/* 41 */ {  0,  0,  0,  0 },
/* 42 */ { POBJ_BOULDER, 0, 0, 0 },
/* 43 */ {  0,  0,  0,  0 },
/* 44 */ {  0,  0,  0,  0 },
/* 45 */ {  0,  0,  0,  0 },
/* 46 */ {  0,  0,  0,  0 },
/* 47 */ {  0,  0,  0,  0 },
/* 48 */ {  0,  0,  0,  0 },
/* 49 */ {  0,  0,  0,  0 },
/* 50 */ {  0,  0,  0,  0 },
/* 51 */ {  0,  0,  0,  0 },
/* 52 */ {  0,  0,  0,  0 },
/* 53 */ {  0,  0,  0,  0 },
/* 54 */ {  0,  0,  0,  0 },
/* 55 */ {  0,  0,  0,  0 },
/* 56 */ {  0,  0,  0,  0 },
/* 57 */ { POBJ_COMPUTER, POBJ_CABLE, 0, 0 },
/* 58 */ { POBJ_MAIL, 0, 0, 0 },
/* 59 */ { POBJ_GATE, 0, 0, 0 },
/* 60 */ {  0,  0,  0,  0 },
/* 61 */ {  0,  0,  0,  0 },
/* 62 */ {  0,  0,  0,  0 },
/* 63 */ {  0,  0,  0,  0 },
/* 64 */ {  0,  0,  0,  0 },
/* 65 */ {  0,  0,  0,  0 },
/* 66 */ {  0,  0,  0,  0 },
/* 67 */ {  0,  0,  0,  0 },
/* 68 */ {  0,  0,  0,  0 },
/* 69 */ {  0,  0,  0,  0 },
/* 70 */ {  0,  0,  0,  0 },
/* 71 */ {  0,  0,  0,  0 },
/* 72 */ {  0,  0,  0,  0 },
/* 73 */ {  0,  0,  0,  0 },
/* 74 */ {  0,  0,  0,  0 },
/* 75 */ {  0,  0,  0,  0 },
/* 76 */ {  0,  0,  0,  0 },
/* 77 */ {  0,  0,  0,  0 },
/* 78 */ {  0,  0,  0,  0 },
/* 79 */ {  0,  0,  0,  0 },
/* 80 */ { POBJ_CLIFF, 0, 0, 0 },
/* 81 */ {  0,  0,  0,  0 },
/* 82 */ {  0,  0,  0,  0 },
/* 83 */ {  0,  0,  0,  0 },
/* 84 */ { POBJ_DINOSAUR, 0, 0, 0 },
/* 85 */ {  0,  0,  0,  0 },
/* 86 */ { POBJ_FISH, POBJ_TANKS, 0, 0 },
/* 87 */ { POBJ_SWITCH, 0, 0, 0 },
/* 88 */ { POBJ_BLACKBOARD, 0, 0, 0 },
/* 89 */ { POBJ_TRAIN, 0, 0, 0 },
/* 90 */ {  0,  0,  0,  0 },
/* 91 */ {  0,  0,  0,  0 },
/* 92 */ { POBJ_DISPOSAL, 0, 0, 0 },
/* 93 */ {  0,  0,  0,  0 },
/* 94 */ {  0,  0,  0,  0 },
/* 95 */ { POBJ_COMPUTER, 0, 0, 0 },
/* 96 */ {  0,  0,  0,  0 },
/* 97 */ {  0,  0,  0,  0 },
/* 98 */ {  0,  0,  0,  0 },
/* 99 */ {  0,  0,  0,  0 },
/*100 */ {  0,  0,  0,  0 },
/*101 */ {  0,  0,  0,  0 },
/*102 */ {  0,  0,  0,  0 },
/*103 */ {  0,  0,  0,  0 },
/*104 */ { POBJ_PC, 0, 0, 0 }
};

/* ============================================================
 * INITIAL ROOM OBJECTS (copied to mutable g_room_obj at startup)
 * Values: 0-27 regular, negative pobj, OBJ_SPECIAL, OBJ_EMPTY=end
 * Note: egg (OBJ_EGG) placed randomly at startup (rooms 60-77)
 * ============================================================ */
#define E OBJ_EMPTY
#define SP OBJ_SPECIAL
const int8_t initial_room_obj[NUM_ROOMS][MAX_OBJS_PER_ROOM] = {
/* 0  treasure     */ { E, E, E, E, E, E, E, E },
/* 1  dead-end     */ { OBJ_SHOVEL, E, E, E, E, E, E, E },
/* 2  ew-dirt      */ { POBJ_BOULDER, E, E, E, E, E, E, E },
/* 3  fork         */ { E, E, E, E, E, E, E, E },
/* 4  nesw-road    */ { E, E, E, E, E, E, E, E },
/* 5  bldg-front   */ { E, E, E, E, E, E, E, E },
/* 6  senw-road    */ { OBJ_FOOD, E, E, E, E, E, E, E },
/* 7  bear-hangout */ { POBJ_BEAR, E, E, E, E, E, E, E },
/* 8  old-bldg     */ { E, E, E, E, E, E, E, E },
/* 9  mailroom     */ { E, E, E, E, E, E, E, E },
/* 10 computer-rm  */ { SP, E, E, E, E, E, E, E },
/* 11 meadow       */ { OBJ_LAMP, OBJ_LICENSE, OBJ_SILVER, E, E, E, E, E },
/* 12 receiving    */ { E, E, E, E, E, E, E, E },
/* 13 n-hallway    */ { E, E, E, E, E, E, E, E },
/* 14 sauna        */ { SP, E, E, E, E, E, E, E },
/* 15 end-ns       */ { E, E, E, E, E, E, E, E },
/* 16 weight-room  */ { OBJ_WEIGHT, OBJ_LIFE, E, E, E, E, E, E },
/* 17 maze-button  */ { E, E, E, E, E, E, E, E },
/* 18 maze         */ { E, E, E, E, E, E, E, E },
/* 19 thirsty-maze */ { OBJ_RMS, OBJ_FLOPPY, E, E, E, E, E, E },
/* 20 maze         */ { E, E, E, E, E, E, E, E },
/* 21 maze         */ { E, E, E, E, E, E, E, E },
/* 22 maze-cab     */ { E, E, E, E, E, E, E, E },
/* 23 reception    */ { E, E, E, E, E, E, E, E },
/* 24 health-front */ { E, E, E, E, E, E, E, E },
/* 25 lakefront-n  */ { E, E, E, E, E, E, E, E },
/* 26 lakefront-s  */ { E, E, E, E, E, E, E, E },
/* 27 hidden-area  */ { OBJ_EMERALD, E, E, E, E, E, E, E },
/* 28 cave-entr    */ { E, E, E, E, E, E, E, E },
/* 29 misty-room   */ { OBJ_GOLD, E, E, E, E, E, E, E },
/* 30 cave-ew      */ { E, E, E, E, E, E, E, E },
/* 31 nsw-junct    */ { E, E, E, E, E, E, E, E },
/* 32 n-cave-pass  */ { E, E, E, E, E, E, E, E },
/* 33 s-cave-pass  */ { E, E, E, E, E, E, E, E },
/* 34 bedroom      */ { E, E, E, E, E, E, E, E },
/* 35 bathroom     */ { E, E, E, E, E, E, E, E },
/* 36 urinal       */ { E, E, E, E, E, E, E, E },
/* 37 ne-cave      */ { E, E, E, E, E, E, E, E },
/* 38 nesw-ew-jnct */ { E, E, E, E, E, E, E, E },
/* 39 sw-cave      */ { E, E, E, E, E, E, E, E },
/* 40 e-cave       */ { E, E, E, E, E, E, E, E },
/* 41 w-cave       */ { E, E, E, E, E, E, E, E },
/* 42 horseshoe    */ { E, E, E, E, E, E, E, E },
/* 43 empty-room   */ { E, E, E, E, E, E, E, E },
/* 44 blue-room    */ { E, E, E, E, E, E, E, E },
/* 45 yellow-room  */ { E, E, E, E, E, E, E, E },
/* 46 red-room     */ { OBJ_TOWEL, SP, E, E, E, E, E, E },
/* 47 long-ns      */ { E, E, E, E, E, E, E, E },
/* 48 3-4-north    */ { E, E, E, E, E, E, E, E },
/* 49 n-long-hall  */ { E, E, E, E, E, E, E, E },
/* 50 3-4-south    */ { E, E, E, E, E, E, E, E },
/* 51 s-long-hall  */ { E, E, E, E, E, E, E, E },
/* 52 stair-land   */ { POBJ_BOX, E, E, E, E, E, E, E },
/* 53 ud-staircase */ { E, E, E, E, E, E, E, E },
/* 54 top-stair    */ { E, E, E, E, E, E, E, E },
/* 55 ne-crawlway  */ { E, E, E, E, E, E, E, E },
/* 56 small-crawl  */ { OBJ_AXE, E, E, E, E, E, E, E },
/* 57 gamma        */ { E, E, E, E, E, E, E, E },
/* 58 post-office  */ { E, E, E, E, E, E, E, E },
/* 59 main-maple   */ { E, E, E, E, E, E, E, E },
/* 60 main-oak     */ { E, E, E, E, E, E, E, E },
/* 61 main-vt      */ { E, E, E, E, E, E, E, E },
/* 62 main-syc     */ { E, E, E, E, E, E, E, E },
/* 63 1st-maple    */ { E, E, E, E, E, E, E, E },
/* 64 1st-oak      */ { E, E, E, E, E, E, E, E },
/* 65 1st-vt       */ { E, E, E, E, E, E, E, E },
/* 66 1st-syc      */ { E, E, E, E, E, E, E, E },
/* 67 2nd-maple    */ { E, E, E, E, E, E, E, E },
/* 68 2nd-oak      */ { E, E, E, E, E, E, E, E },
/* 69 2nd-vt       */ { E, E, E, E, E, E, E, E },
/* 70 2nd-syc      */ { E, E, E, E, E, E, E, E },
/* 71 3rd-maple    */ { E, E, E, E, E, E, E, E },
/* 72 3rd-oak      */ { E, E, E, E, E, E, E, E },
/* 73 3rd-vt       */ { E, E, E, E, E, E, E, E },
/* 74 3rd-syc      */ { E, E, E, E, E, E, E, E },
/* 75 4th-maple    */ { E, E, E, E, E, E, E, E },
/* 76 4th-oak      */ { E, E, E, E, E, E, E, E },
/* 77 4th-vt       */ { SP, E, E, E, E, E, E, E },
/* 78 4th-syc      */ { E, E, E, E, E, E, E, E },
/* 79 5th-maple    */ { E, E, E, E, E, E, E, E },
/* 80 5th-oak      */ { OBJ_COINS, E, E, E, E, E, E, E },
/* 81 5th-vt       */ { E, E, E, E, E, E, E, E },
/* 82 5th-syc      */ { POBJ_BUS, E, E, E, E, E, E, E },
/* 83 museum-entr  */ { E, E, E, E, E, E, E, E },
/* 84 museum-lobby */ { OBJ_BONE, E, E, E, E, E, E, E },
/* 85 geo-display  */ { E, E, E, E, E, E, E, E },
/* 86 marine-life  */ { OBJ_JAR, SP, OBJ_RUBY, E, E, E, E, E },
/* 87 maintenance  */ { OBJ_NITRIC, E, E, E, E, E, E, E },
/* 88 classroom    */ { OBJ_GLYCERINE, E, E, E, E, E, E, E },
/* 89 vt-station   */ { E, E, E, E, E, E, E, E },
/* 90 museum-stat  */ { E, E, E, E, E, E, E, E },
/* 91 ns-tunnel    */ { E, E, E, E, E, E, E, E },
/* 92 n-ns-tunnel  */ { E, E, E, E, E, E, E, E },
/* 93 top-sub-stair*/ { E, E, E, E, E, E, E, E },
/* 94 bot-sub-stair*/ { OBJ_AMETHYST, E, E, E, E, E, E, E },
/* 95 endgame-comp */ { E, E, E, E, E, E, E, E },
/* 96 eg-ns-hall   */ { E, E, E, E, E, E, E, E },
/* 97 question-1   */ { SP, E, E, E, E, E, E, E },
/* 98 eg-ns-hall   */ { E, E, E, E, E, E, E, E },
/* 99 question-2   */ { SP, E, E, E, E, E, E, E },
/*100 eg-ns-hall   */ { E, E, E, E, E, E, E, E },
/*101 question-3   */ { SP, E, E, E, E, E, E, E },
/*102 eg-treasure  */ { E, E, E, E, E, E, E, E },
/*103 winners-room */ { OBJ_MONA, E, E, E, E, E, E, E },
/*104 pc-area      */ { E, E, E, E, E, E, E, E }
};
#undef E
#undef SP

/* ============================================================
 * DIGGABLE OBJECTS: what appears when you dig in each room (-1=none)
 * Only rooms 3 (cpu) and 41 (platinum) have diggable objects.
 * ============================================================ */
const int8_t diggable[NUM_ROOMS] = {
/*  0 */ -1, -1, -1,
/*  3 */ OBJ_CPU,
/*  4 */ -1, -1, -1, -1, -1, -1, -1,
/* 11 */ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
/* 21 */ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
/* 31 */ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
/* 41 */ OBJ_PLATINUM,
/* 42 */ -1, -1, -1, -1, -1, -1, -1, -1, -1,
/* 51 */ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
/* 61 */ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
/* 71 */ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
/* 81 */ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
/* 91 */ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
/*101 */ -1, -1, -1, -1
};

/* ============================================================
 * ENDGAME TRIVIA QUESTIONS
 * Each entry: question string + up to 3 accepted answers (NULL-term)
 * ============================================================ */
const struct eg_question endgame_questions[NUM_EG_QUESTIONS] = {
    { "What is your password on the machine called 'pokey'?",
      { "robert", NULL, NULL } },
    /* Note: answer[0] is replaced at runtime with whatever the player
       typed as their ftp anonymous password */
    { "What password did you use during anonymous ftp to gamma?",
      { "foo", NULL, NULL } },
    { "Excluding the endgame, how many places are there where you can put\n"
      "treasures for points?",
      { "4", "four", NULL } },
    { "What is your login name on the 'endgame' machine?",
      { "toukmond", NULL, NULL } },
    { "What is the nearest whole dollar to the price of the shovel?",
      { "20", "twenty", NULL } },
    { "What is the name of the bus company serving the town?",
      { "mobytours", NULL, NULL } },
    { "Give either of the two last names in the mailroom, other than your own.",
      { "collier", "stock", NULL } },
    { "What cartoon character is on the towel?",
      { "snoopy", NULL, NULL } },
    { "What is the last name of the author of EMACS?",
      { "stallman", NULL, NULL } },
    { "How many megabytes of memory is on the CPU board for the Vax?",
      { "2", NULL, NULL } },
    { "Which street in town is named after a U.S. state?",
      { "vermont", NULL, NULL } },
    { "How many pounds did the weight weigh?",
      { "ten", "10", NULL } },
    { "Name the STREET which runs right over the subway stop.",
      { "fourth", "4", "4th" } },
    { "How many corners are there in town (excluding the one with the Post Office)?",
      { "24", "twentyfour", "twenty-four" } },
    { "What type of bear was hiding your key?",
      { "grizzly", NULL, NULL } },
    { "Name either of the two objects you found by digging.",
      { "cpu", "card", "vax" } },
    { "What network protocol is used between pokey and gamma?",
      { "tcp/ip", "ip", "tcp" } }
};

/* ============================================================
 * SAUNA LEVEL DESCRIPTIONS (levels 0-4)
 * ============================================================ */
const char *sauna_desc[5] = {
    "It is normal room temperature in here.",
    "It is luke warm in here.",
    "It is comfortably hot in here.",
    "It is refreshingly hot in here.",
    "You are dead now."
};
