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

#ifdef BL_PLATFORM_GBA
#include "tonc_bios.h"

#define bl_sqrt Sqrt;
#endif

#endif // _BL_MATH_H_
