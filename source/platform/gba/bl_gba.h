#ifndef _BL_GBA_H_
#define _BL_GBA_H_

#include "bl_common.h"

#include "tonc.h"

#define MAX_ACTIVE_ENTITIES 32

#define BL_MEMCPY memcpy32
#define BL_MEMSET memset32

#define BL_ALIGN
#define BL_ALIGNMENT_SIZE 4

#define CBB_0  0
#define SBB_0  24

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

#define BL_SPRITE_CUSTOM_INIT

// Inputs
#define BL_KEY_CURR_STATE_OVERRIDE key_curr_state()
#define BL_KEY_PREV_STATE_OVERRIDE key_prev_state()
#define BL_KEY_IS_DOWN_OVERRIDE key_is_down(key)
#define BL_KEY_IS_UP_OVERRIDE key_is_up(key)
#define BL_KEY_WAS_DOWN_OVERRIDE key_was_down(key)
#define BL_KEY_WAS_UP_OVERRIDE key_was_up(key)
#define BL_KEY_TRANSIT_OVERRIDE key_transit(key)
#define BL_KEY_HELD_OVERRIDE key_held(key)
#define BL_KEY_HIT_OVERRIDE key_hit(key)
#define BL_KEY_RELEASED_OVERRIDE key_released(key)
#define BL_KEY_TRI_HORZ_OVERRIDE key_tri_horz()
#define BL_KEY_TRI_VERT_OVERRIDE key_tri_vert()
#define BL_KEY_TRI_SHOULDER_OVERRIDE key_tri_shoulder()
#define BL_KEY_TRI_FIRE_OVERRIDE key_tri_fire()

#define BL_INPUT_POLL_OVERRIDE key_poll()

typedef struct bl_ImageInfo {
    u16 tiles_len;
    const u32* p_tiles;
    u32 map_len;
    const u16* p_map;
    u32 palette_len;
    const u16* p_palette;
    u32 sbb;
    u32 cbb;
    u32 bpp;
    vu16* bg_reg;
    u32 bg_size;
} bl_ImageInfo;

typedef struct {
    u32 tile_index;
    u32 palette_bank_index;
    bool registered;
} bl_ObjectGraphicAttribute;

typedef struct {
    u32 tiles_len;
    const u32* tiles;
    u32 palette_len;
    const u16* palette;
} bl_SpriteData;

typedef struct bl_Sprite {
    bl_ObjectGraphicAttribute graphic_attr;
    bl_SpriteData data;
    OBJ_ATTR* attribute;
} bl_Sprite ;

#define PLATFORM_GBA

#define GBA_SCREEN_WIDTH 240
#define GBA_SCREEN_HEIGHT 160

#define BL_SCREEN_WIDTH GBA_SCREEN_WIDTH
#define BL_SCREEN_HEIGHT GBA_SCREEN_HEIGHT

#endif // _BL_GBA_H_
