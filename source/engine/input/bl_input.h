/**
 * @file bl_input.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief Blade game engine input file
 *
 * key_type is a name for a u32 assumed to be overriden by custom
 * inputs defined at the platform level. Macros are use since
 * these function need to be `static inline`. The current required
 * macro overrides are: \n
 *  BL_KEY_CURR_STATE_OVERRIDE -> bl_u32 bl_key_curr_state(void) \n
 *  BL_KEY_PREV_STATE_OVERRIDE -> bl_u32 bl_key_prev_state(void) \n
 *  BL_KEY_IS_DOWN_OVERRIDE -> bl_u32 bl_key_is_down(key_type key) \n
 *  BL_KEY_IS_UP_OVERRIDE -> bl_u32 bl_key_is_up(key_type key) \n
 *  BL_KEY_WAS_DOWN_OVERRIDE -> bl_u32 bl_key_was_down(key_type key) \n
 *  BL_KEY_WAS_UP_OVERRIDE -> bl_u32 bl_key_was_up(key_type key) \n
 *  BL_KEY_TRANSIT_OVERRIDE -> bl_u32 bl_key_transit(key_type key) \n
 *  BL_KEY_HELD_OVERRIDE -> static inline bl_u32 bl_key_held(key_type key) \n
 *  BL_KEY_HIT_OVERRIDE -> static inline bl_u32 bl_key_hit(key_type key) \n
 *  BL_KEY_RELEASED_OVERRIDE -> static inline bl_u32 bl_key_released(key_type key) \n
 *  BL_KEY_TRI_HORZ_OVERRIDE -> static inline bl_s32 bl_key_tri_horz(void) \n
 *  BL_KEY_TRI_VERT_OVERRIDE -> static inline bl_s32 bl_key_tri_vert(void) \n
 *  BL_KEY_TRI_SHOULDER_OVERRIDE -> static inline bl_s32 bl_key_tri_shoulder(void) \n
 *  BL_KEY_TRI_FIRE_OVERRIDE -> static inline bl_s32 bl_key_tri_fire(void) \n
 */

#ifndef _BL_INPUT_H_
#define _BL_INPUT_H_

#ifdef BL_PLATFORM_GBA
    #include "bl_gba.h"
#endif

#include "bl_common.h"

typedef bl_u32 key_type;

static inline bl_u32 bl_key_curr_state(void) {
#ifdef BL_KEY_CURR_STATE_OVERRIDE
    return BL_KEY_CURR_STATE_OVERRIDE;
#else
    #warning "BL_KEY_CURR_STATE_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_u32 bl_key_prev_state(void) {
#ifdef BL_KEY_PREV_STATE_OVERRIDE
    return BL_KEY_PREV_STATE_OVERRIDE;
#else
    #warning "BL_KEY_PREV_STATE_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_u32 bl_key_is_down(key_type key) {
#ifdef BL_KEY_IS_DOWN_OVERRIDE
    return BL_KEY_IS_DOWN_OVERRIDE;
#else
    #warning "BL_KEY_IS_DOWN_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_u32 bl_key_is_up(key_type key) {
#ifdef BL_KEY_IS_UP_OVERRIDE
    return BL_KEY_IS_UP_OVERRIDE;
#else
    #warning "BL_KEY_IS_UP_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_u32 bl_key_was_down(key_type key) {
#ifdef BL_KEY_WAS_DOWN_OVERRIDE
    return BL_KEY_WAS_DOWN_OVERRIDE;
#else
    #warning "BL_KEY_WAS_DOWN_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_u32 bl_key_was_up(key_type key) {
#ifdef BL_KEY_WAS_UP_OVERRIDE
    return BL_KEY_WAS_UP_OVERRIDE;
#else
    #warning "BL_KEY_WAS_UP_OVERRIDE is not defined!"
    return 0;
#endif
}

//! \name Transitional keystates
static inline bl_u32 bl_key_transit(key_type key) {
#ifdef BL_KEY_TRANSIT_OVERRIDE
    return BL_KEY_TRANSIT_OVERRIDE;
#else
    #warning "BL_KEY_TRANSIT_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_u32 bl_key_held(key_type key) {
#ifdef BL_KEY_HELD_OVERRIDE
    return BL_KEY_HELD_OVERRIDE;
#else
    #warning "BL_KEY_HELD_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_u32 bl_key_hit(key_type key) {
#ifdef BL_KEY_HIT_OVERRIDE
    return BL_KEY_HIT_OVERRIDE;
#else
    #warning "BL_KEY_HIT_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_u32 bl_key_released(key_type key) {
#ifdef BL_KEY_RELEASED_OVERRIDE
    return BL_KEY_RELEASED_OVERRIDE;
#else
    #warning "BL_KEY_RELEASED_OVERRIDE is not defined!"
    return 0;
#endif
}

//! \name Tribools
static inline bl_s32 bl_key_tri_horz(void) {
#ifdef BL_KEY_TRI_HORZ_OVERRIDE
    return BL_KEY_TRI_HORZ_OVERRIDE;
#else
    #warning "BL_KEY_TRI_HORZ_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_s32 bl_key_tri_vert(void) {
#ifdef BL_KEY_TRI_VERT_OVERRIDE
    return BL_KEY_TRI_VERT_OVERRIDE;
#else
    #warning "BL_KEY_TRI_VERT_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_s32 bl_key_tri_shoulder(void) {
#ifdef BL_KEY_TRI_SHOULDER_OVERRIDE
    return BL_KEY_TRI_SHOULDER_OVERRIDE;
#else
    #warning "BL_KEY_TRI_SHOULDER_OVERRIDE is not defined!"
    return 0;
#endif
}

static inline bl_s32 bl_key_tri_fire(void) {
#ifdef BL_KEY_TRI_FIRE_OVERRIDE
    return BL_KEY_TRI_FIRE_OVERRIDE;
#else
    #warning "BL_KEY_TRI_FIRE_OVERRIDE is not defined!"
    return 0;
#endif
}

/**
 * @brief Poll input to get current input state
 */
void bl_poll_input(void);

#endif // _BL_INPUT_H_
