#ifndef DUN_TYPES_H
#define DUN_TYPES_H

/* ============================================================
 * dun_types.h - Common types, constants, and defines for dunnet
 * ============================================================ */

/* --- Primitive types for cc65 compatibility ---
 * On cc65 (6502), int is 16-bit. We use explicit-width types
 * everywhere to avoid surprises. */
typedef unsigned char  uint8_t;
typedef signed char    int8_t;
typedef unsigned short uint16_t;
typedef signed short   int16_t;
typedef unsigned long  uint32_t;

/* --- Sizes --- */
#define NUM_ROOMS        105
#define NUM_DIRS         12
#define NUM_OBJS         28   /* regular (takeable) objects 0-27 */
#define MAX_OBJS_PER_ROOM 11  /* endgame treasure room must hold bill + 9 treasures + Mona Lisa */
#define MAX_INV          16   /* max inventory slots */
#define MAX_JAR           8   /* max items in jar */
#define INPUT_BUF        128  /* input line buffer */
#define MAX_TOKENS         5  /* max words per input line */
#define MAX_CDPATH        48  /* max unix cdpath length */

/* --- Direction indices (columns of dungeon_map) --- */
#define DIR_NORTH  0
#define DIR_SOUTH  1
#define DIR_EAST   2
#define DIR_WEST   3
#define DIR_NE     4
#define DIR_SE     5
#define DIR_NW     6
#define DIR_SW     7
#define DIR_UP     8
#define DIR_DOWN   9
#define DIR_IN    10
#define DIR_OUT   11

/* --- Dungeon map special values (int8_t) --- */
#define ROOM_NONE    -1   /* can't go that way */
#define ROOM_SPECIAL 127  /* special move handling (original uses 255) */

/* --- Regular object IDs (0-27) --- */
#define OBJ_SHOVEL    0
#define OBJ_LAMP      1
#define OBJ_CPU       2
#define OBJ_FOOD      3
#define OBJ_KEY       4
#define OBJ_PAPER     5
#define OBJ_RMS       6
#define OBJ_DIAMOND   7
#define OBJ_WEIGHT    8
#define OBJ_LIFE      9
#define OBJ_EMERALD  10
#define OBJ_GOLD     11
#define OBJ_PLATINUM 12
#define OBJ_TOWEL    13
#define OBJ_AXE      14
#define OBJ_SILVER   15
#define OBJ_LICENSE  16
#define OBJ_COINS    17
#define OBJ_EGG      18
#define OBJ_JAR      19
#define OBJ_BONE     20
#define OBJ_NITRIC   21
#define OBJ_GLYCERINE 22
#define OBJ_RUBY     23
#define OBJ_AMETHYST 24
#define OBJ_MONA     25
#define OBJ_BILL     26
#define OBJ_FLOPPY   27

/* --- Permanent/silent object IDs (stored as negative int8_t) --- */
#define POBJ_BOULDER    -1
#define POBJ_TREE       -2
#define POBJ_BEAR       -3
#define POBJ_BIN        -4
#define POBJ_COMPUTER   -5
#define POBJ_PROTOPLASM -6
#define POBJ_DIAL       -7
#define POBJ_BUTTON     -8
#define POBJ_CHUTE      -9
#define POBJ_PAINTING  -10
#define POBJ_BED       -11
#define POBJ_URINAL    -12
#define POBJ_URINE     -13
#define POBJ_PIPES     -14
#define POBJ_BOX       -15
#define POBJ_CABLE     -16
#define POBJ_MAIL      -17
#define POBJ_BUS       -18
#define POBJ_GATE      -19
#define POBJ_CLIFF     -20
#define POBJ_DINOSAUR  -21
#define POBJ_FISH      -22
#define POBJ_TANKS     -23
#define POBJ_SWITCH    -24
#define POBJ_BLACKBOARD -25
#define POBJ_DISPOSAL  -26
#define POBJ_LADDER    -27
#define POBJ_TRAIN     -28
#define POBJ_PC        -29
#define POBJ_COCONUT   -30
#define POBJ_LAKE      -32

/* OBJ_SPECIAL: marks a room-object slot that triggers special_object() */
#define OBJ_SPECIAL    126  /* fits in int8_t; original is 255 */

/* Sentinel: empty slot in room_objs, inventory, jar arrays.
 * Must fit in int8_t and not collide with obj (0-27), pobj (-1..-32),
 * OBJ_SPECIAL (126), or ROOM_SPECIAL (127). -128 is safe. */
#define OBJ_EMPTY     ((int8_t)-128)

/* --- Room indices --- */
#define ROOM_TREASURE        0
#define ROOM_DEAD_END        1
#define ROOM_EW_DIRT         2
#define ROOM_FORK            3
#define ROOM_NESW_ROAD       4
#define ROOM_BUILDING_FRONT  5
#define ROOM_SENW_ROAD       6
#define ROOM_BEAR_HANGOUT    7
#define ROOM_OLD_BUILDING    8
#define ROOM_MAILROOM        9
#define ROOM_COMPUTER       10
#define ROOM_MEADOW         11
#define ROOM_RECEIVING      12
#define ROOM_N_HALLWAY      13
#define ROOM_SAUNA          14
#define ROOM_END_NS         15
#define ROOM_WEIGHT         16
#define ROOM_MAZE_BUTTON    17
#define ROOM_MAZE           18
#define ROOM_THIRSTY_MAZE   19
#define ROOM_RECEPTION      23
#define ROOM_HEALTH_FRONT   24
#define ROOM_LAKEFRONT_N    25
#define ROOM_LAKEFRONT_S    26
#define ROOM_HIDDEN         27
#define ROOM_CAVE_ENTRANCE  28
#define ROOM_MISTY          29
#define ROOM_BEDROOM        34
#define ROOM_BATHROOM       35
#define ROOM_URINAL         36
#define ROOM_HORSESHOE      42
#define ROOM_RED            46
#define ROOM_LONG_NS        47
#define ROOM_FOURTH_VERMONT 77
#define ROOM_GAMMA          57
#define ROOM_POST_OFFICE    58
#define ROOM_MAIN_MAPLE     59
#define ROOM_MUSEUM_ENTRANCE 83
#define ROOM_MUSEUM_LOBBY   84
#define ROOM_MARINE         86
#define ROOM_MAINTENANCE    87
#define ROOM_CLASSROOM      88
#define ROOM_VERMONT_STATION 89
#define ROOM_MUSEUM_STATION  90
#define ROOM_N_TUNNEL       92
#define ROOM_ENDGAME_COMPUTER 95
#define ROOM_ENDGAME_NS1    96
#define ROOM_QUESTION1      97
#define ROOM_ENDGAME_NS2    98
#define ROOM_QUESTION2      99
#define ROOM_ENDGAME_NS3   100
#define ROOM_QUESTION3     101
#define ROOM_ENDGAME_TREAS 102
#define ROOM_WINNERS       103
#define ROOM_PC_AREA       104
#define ROOM_STAIR_LANDING  52
#define ROOM_FIFTH_OAKTREE  80
#define ROOM_NORTH_CAVE     32

/* --- Game modes --- */
#define MODE_MOBY   0  /* normal (brief after first visit) */
#define MODE_LONG   1  /* always show full description */
#define MODE_SUPERB 2  /* superb mode */

/* --- Dungeon interaction modes --- */
#define DMODE_DUNGEON 0
#define DMODE_UNIX    1
#define DMODE_DOS     2

/* --- FTP transfer type --- */
#define FTPTYPE_ASCII  0
#define FTPTYPE_BINARY 1

/* --- Number of endgame trivia questions --- */
#define NUM_EG_QUESTIONS 17

/* --- sleep stub (cc65 may lack sleep; game works without delays) --- */
#define DUN_SLEEP(n) ((void)0)

/* --- Boolean convenience --- */
#define TRUE  1
#define FALSE 0

#endif /* DUN_TYPES_H */
