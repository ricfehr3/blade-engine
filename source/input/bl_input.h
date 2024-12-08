#ifndef _BL_INPUT_H_
#define _BL_INPUT_H_

#include "bl_common.h"

// custom enum for keys

inline bl_u32 bl_key_curr_state(void) {
#ifdef BL_KEY_CURR_STATE_OVERRIDE
    BL_KEY_CURR_STATE_OVERRIDE;
#else
    #error "BL_KEY_CURR_STATE_OVERRIDE is not defined!"
#endif
}

inline bl_u32 bl_key_prev_state(void) {
#ifdef BL_KEY_PREV_STATE_OVERRIDE
    BL_KEY_PREV_STATE_OVERRIDE;
#else
    #error "BL_KEY_PREV_STATE_OVERRIDE is not defined!"
#endif
}

inline bl_u32 bl_key_is_down(bl_u32 key) {
#ifdef BL_KEY_IS_DOWN_OVERRIDE
    BL_KEY_IS_DOWN_OVERRIDE;
#else
    #error "BL_KEY_IS_DOWN_OVERRIDE is not defined!"
#endif
}

inline bl_u32 bl_key_is_up(bl_u32 key) {
#ifdef BL_KEY_IS_UP_OVERRIDE
    BL_KEY_IS_UP_OVERRIDE;
#else
    #error "BL_KEY_IS_UP_OVERRIDE is not defined!"
#endif
}

inline bl_u32 bl_key_was_down(bl_u32 key) {
#ifdef BL_KEY_WAS_DOWN_OVERRIDE
    BL_KEY_WAS_DOWN_OVERRIDE;
#else
    #error "BL_KEY_WAS_DOWN_OVERRIDE is not defined!"
#endif
}

inline bl_u32 bl_key_was_up(bl_u32 key) {
#ifdef BL_KEY_WAS_UP_OVERRIDE
    BL_KEY_WAS_UP_OVERRIDE;
#else
    #error "BL_KEY_WAS_UP_OVERRIDE is not defined!"
#endif
}

//! \name Transitional keystates
inline bl_u32 bl_key_transit(bl_u32 key) {
#ifdef BL_KEY_TRANSIT_OVERRIDE
    BL_KEY_TRANSIT_OVERRIDE;
#else
    #error "BL_KEY_TRANSIT_OVERRIDE is not defined!"
#endif
}

inline bl_u32 bl_key_held(bl_u32 key) {
#ifdef BL_KEY_HELD_OVERRIDE
    BL_KEY_HELD_OVERRIDE;
#else
    #error "BL_KEY_HELD_OVERRIDE is not defined!"
#endif
}

inline bl_u32 bl_key_hit(bl_u32 key) {
#ifdef BL_KEY_HIT_OVERRIDE
    BL_KEY_HIT_OVERRIDE;
#else
    #error "BL_KEY_HIT_OVERRIDE is not defined!"
#endif
}

inline bl_u32 bl_key_released(bl_u32 key) {
#ifdef BL_KEY_RELEASED_OVERRIDE
    BL_KEY_RELEASED_OVERRIDE;
#else
    #error "BL_KEY_RELEASED_OVERRIDE is not defined!"
#endif
}

//! \name Tribools
inline bl_s32 bl_key_tri_horz(void) {
#ifdef BL_KEY_TRI_HORZ_OVERRIDE
    BL_KEY_TRI_HORZ_OVERRIDE;
#else
    #error "BL_KEY_TRI_HORZ_OVERRIDE is not defined!"
#endif
}

inline bl_s32 bl_key_tri_vert(void) {
#ifdef BL_KEY_TRI_VERT_OVERRIDE
    BL_KEY_TRI_VERT_OVERRIDE;
#else
    #error "BL_KEY_TRI_VERT_OVERRIDE is not defined!"
#endif
}

inline bl_s32 bl_key_tri_shoulder(void) {
#ifdef BL_KEY_TRI_SHOULDER_OVERRIDE
    BL_KEY_TRI_SHOULDER_OVERRIDE;
#else
    #error "BL_KEY_TRI_SHOULDER_OVERRIDE is not defined!"
#endif
}

inline bl_s32 bl_key_tri_fire(void) {
#ifdef BL_KEY_TRI_FIRE_OVERRIDE
    BL_KEY_TRI_FIRE_OVERRIDE;
#else
    #error "BL_KEY_TRI_FIRE_OVERRIDE is not defined!"
#endif
}

void bl_poll_input(void);

#endif // _BL_INPUT_H_
