#ifndef _BL_GBA_H_
#define _BL_GBA_H_

#include "tonc.h"

#define BL_MEMCPY memcpy32
#define BL_MEMSET memset32

#define BL_ALIGN
#define BL_ALIGNMENT_SIZE 4

/**
 * Defined here for example, basically copying
 * over tonc types
 */
#define BL_U8_OVERRIDE    u8
#define BL_S8_OVERRIDE    s8
#define BL_U16_OVERRIDE  u16
#define BL_S16_OVERRIDE  s16
#define BL_U32_OVERRIDE  u32
#define BL_S32_OVERRIDE  s32

#define BL_CUSTOM_SPRITE_ATTRIBUTES \
    OBJ_ATTR* attribute;            \
    bl_u32 tile_index;              \
    bl_u32 palette_bank_index;

#define BL_SPRITE_CUSTOM_INIT

#endif // _BL_GBA_H_
