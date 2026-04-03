#ifndef DUN_PACK_H
#define DUN_PACK_H

/*
 * dun_pack.h - Packed-text opcodes and generated dictionary
 */

#include "dun_types.h"

#define DUN_PACK_SPACE '\a'
#define DUN_PACK_DICT  '\r'
#define DUN_PACK_DICT_MAX 100

extern const char *dun_pack_dict[];

#endif /* DUN_PACK_H */
