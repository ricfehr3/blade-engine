/**
 * @file bl_gba.h
 * @brief This file contains the GBA platform layer definitions and wrappers
 */

#ifndef _BL_GBA_H_
#define _BL_GBA_H_

// HACK! No idea why, but this needs to be defined for the devkitARM `stdio.h`
// to have iprintf, which is needed for bl_printf -> tte_printf -> iprintf
#define _GNU_SOURCE

#ifdef BL_ASSETS_FILE
#include BL_ASSETS_FILE
#else
#warning "BL_ASSETS_FILE is not defined!"
#endif

#include "bl_gba_audio.h"
#include "bl_gba_image.h"
#include "bl_gba_sprite.h"
#include "bl_gba_text.h"
#include "bl_gba_video.h"

#include "bl_common.h"

#include "tonc.h"
#include "tonc_tte.h"

#define BL_MEMCPY(dest, src, count) memcpy32(dest, src, count / (sizeof(u32)))
#define BL_MEMSET(dest, value, count) memset32(dest, value, count / (sizeof(u32)))

/**
 * @def BL_ALIGN
 * @brief Align structs to bytes defined by BL_ALIGNMENT_SIZE
 */
#define BL_ALIGN

/**
 * @def BL_ALIGNMENT_SIZE
 * @brief Size in bytes of struct alignment size
 */
#define BL_ALIGNMENT_SIZE 4

/**
 * @def CBB_0
 * @brief index of first char block bank
 */
#define CBB_0  0

/**
 * @def SBB_0
 * @brief index of screen block bank
 */
#define SBB_0  24

/**
 * @def BL_U8_OVERRIDE
 * @brief Using tonc u8 type
 */
#define BL_U8_OVERRIDE    u8

/**
 * @def BL_S8_OVERRIDE
 * @brief Using tonc s8 type
 */
#define BL_S8_OVERRIDE    s8

/**
 * @def BL_U16_OVERRIDE
 * @brief Using tonc u16 type
 */
#define BL_U16_OVERRIDE  u16

/**
 * @def BL_S16_OVERRIDE
 * @brief Using tonc s16 type
 */
#define BL_S16_OVERRIDE  s16

/**
 * @def BL_U32_OVERRIDE
 * @brief Using tonc u32 type
 */
#define BL_U32_OVERRIDE  u32

/**
 * @def BL_S32_OVERRIDE
 * @brief Using tonc s32 type
 */
#define BL_S32_OVERRIDE  s32

// Inputs
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_CURR_STATE_OVERRIDE key_curr_state()
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_PREV_STATE_OVERRIDE key_prev_state()
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_IS_DOWN_OVERRIDE key_is_down(key)
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_IS_UP_OVERRIDE key_is_up(key)
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_WAS_DOWN_OVERRIDE key_was_down(key)
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_WAS_UP_OVERRIDE key_was_up(key)
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_TRANSIT_OVERRIDE key_transit(key)
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_HELD_OVERRIDE key_held(key)
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_HIT_OVERRIDE key_hit(key)
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_RELEASED_OVERRIDE key_released(key)
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_TRI_HORZ_OVERRIDE key_tri_horz()
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_TRI_VERT_OVERRIDE key_tri_vert()
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_TRI_SHOULDER_OVERRIDE key_tri_shoulder()
/**
 * @brief Using tonc input as wrapper
 */
#define BL_KEY_TRI_FIRE_OVERRIDE key_tri_fire()

#define BL_INPUT_POLL_OVERRIDE key_poll()

#define GBA_SCREEN_WIDTH 240
#define GBA_SCREEN_HEIGHT 160

#define BL_SCREEN_WIDTH GBA_SCREEN_WIDTH
#define BL_SCREEN_HEIGHT GBA_SCREEN_HEIGHT

#endif // _BL_GBA_H_
