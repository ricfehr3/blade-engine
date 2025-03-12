/**
 * @file bl_math.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief Blade game engine math file
 */

#ifndef _BL_MATH_H_
#define _BL_MATH_H_

#include "bl_common.h"

BL_STRUCT {
    bl_s32 x,y;
} bl_Vec2D;

static inline bl_Vec2D bl_vec2d_zero(void) {
    bl_Vec2D vec = { .x = 0, .y = 0 };
    return vec;
}

static inline bl_Vec2D bl_vec2d_fixed_to_int(bl_Vec2D vec) {
    bl_Vec2D int_vec = {
        .x = BL_FIXED_TO_INT(vec.x),
        .y = BL_FIXED_TO_INT(vec.y),
    };
    return int_vec;
}

static inline bl_Vec2D bl_vec2d_create(bl_s32 x, bl_s32 y) {
    bl_Vec2D vec = { .x = x, .y = y };
    return vec;
}

static inline bl_s32 bl_abs(bl_s32 value) {
    bl_s32 mask = value >> (sizeof(bl_s32) * 8 - 1); // Shift sign bit to all bits
    return (value + mask) ^ mask;
}

static inline bl_s32 bl_sign(bl_s32 x) {
    return (x >> (sizeof(bl_s32) * 8 - 1)) | !!x;
}

// Platform specific functons here. Can't Sqrt without help.
#ifdef BL_PLATFORM_GBA
#include "tonc_bios.h"

#define bl_sqrt Sqrt;
#endif

#endif // _BL_MATH_H_
