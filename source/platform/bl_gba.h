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

#endif // _BL_GBA_H_
