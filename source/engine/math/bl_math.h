/**
 * @file bl_math.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief Blade game engine math file
 */

#ifndef _BL_MATH_H_
#define _BL_MATH_H_

#include "bl_common.h"

/**
 * @brief  Basic vector type. Usable as integer or fixed point
 *
 * TODO: Maybe also provide and explicit typedef to "bl_Vec2DFixed" or something
 * just so it's easier to know what format it should be in. Also, vector math functions
 */
BL_STRUCT {
    bl_s32 x,y;
} bl_Vec2D;

/**
 * @brief Create a vector with x = 0, y = 0
 *
 * @return Newly constructed vector
 */
static inline bl_Vec2D bl_vec2d_zero(void) {
    bl_Vec2D vec = { .x = 0, .y = 0 };
    return vec;
}

/**
 * @brief Convert an integer vector to a fixed point vector
 *
 * @param[in] vec: Integer vector
 * @return Integer value vector from fixed point vector
 */
static inline bl_Vec2D bl_vec2d_fixed_to_int(bl_Vec2D vec) {
    bl_Vec2D int_vec = {
        .x = BL_FIXED_TO_INT(vec.x),
        .y = BL_FIXED_TO_INT(vec.y),
    };
    return int_vec;
}

/**
 * @brief Convert an fixed point vector to a integer vector
 *
 * @param[in] vec: Integer vector
 * @return Fixed point vector from integer vector
 */
static inline bl_Vec2D bl_vec2d_int_to_fixed(bl_Vec2D vec) {
    bl_Vec2D fixed_point_vec = {
        .x = BL_INT_TO_FIXED(vec.x),
        .y = BL_INT_TO_FIXED(vec.y),
    };
    return fixed_point_vec;
}

/**
 * @brief Convert an integer vector to a fixed point vector
 *
 * @param[in] x: Integer/Fixed Point "x" value
 * @param[in] y: Integer/Fixed Point "y" value
 * @return Integer value vector from fixed point vector
 */
static inline bl_Vec2D bl_vec2d_create(bl_s32 x, bl_s32 y) {
    bl_Vec2D vec = { .x = x, .y = y };
    return vec;
}

/**
 * @brief Add two Vectors
 *
 * @return Result as new vector
 */
static inline bl_Vec2D bl_vec2d_add(bl_Vec2D a, bl_Vec2D b) {
    bl_Vec2D vec = { .x = a.x + b.x, .y = a.y + b.y };
    return vec;
}

/**
 * @brief Subtract two Vectors
 *
 * @return Result as new vector
 */
static inline bl_Vec2D bl_vec2d_sub(bl_Vec2D a, bl_Vec2D b) {
    bl_Vec2D vec = { .x = a.x - b.x, .y = a.y - b.y };
    return vec;
}

/**
 * @brief Get absolute value. Compatible with integer and fixed point
 *
 * @param[in] value: Value to get absolute value of
 * @return Absolute value of input value
 */
static inline bl_s32 bl_abs(bl_s32 value) {
    bl_s32 mask = value >> (sizeof(bl_s32) * 8 - 1); // Shift sign bit to all bits
    return (value + mask) ^ mask;
}

/**
 * @brief Get sign +/- of value
 *
 * @param[in] value: Value to get sign +/- of
 * @return -1 or 1 depending on sign +/- of input value
 */
static inline bl_s32 bl_sign(bl_s32 value) {
    return (value >> (sizeof(bl_s32) * 8 - 1)) | !!value;
}

// Platform specific functons here. Can't Sqrt without help.
#ifdef BL_PLATFORM_GBA
#include "tonc_bios.h"

#define bl_sqrt Sqrt;
#endif

#endif // _BL_MATH_H_
