/**
 * @file bl_common.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief File containing common types and utility functions for the blade
 * game engine
 *
 * @ref BL_ALIGN \n
 * @ref BL_ALIGNMENT_SIZE \n
 *
 * @note Optional macros are described in @ref optional_macros.h
 */

#ifndef _BL_COMMON_H_
#define _BL_COMMON_H_

#ifdef BL_ALIGN
#ifndef BL_ALIGNMENT_SIZE
#error "BL_ALIGN defined but not BL_ALIGNMENT_SIZE"
#endif
#define BL_STRUCT typedef struct __attribute__((aligned(BL_ALIGNMENT_SIZE)))
#else
#define BL_STRUCT typedef struct
#endif

#ifdef BL_U8_OVERRIDE
typedef BL_U8_OVERRIDE bl_u8;
#else
typedef unsigned char bl_u8;
#endif

typedef bl_u8 bl_char;

#ifdef BL_S8_OVERRIDE
typedef BL_S8_OVERRIDE bl_s8;
#else
typedef char bl_s8;
#endif

#ifdef BL_U16_OVERRIDE
typedef BL_U16_OVERRIDE bl_u16;
#else
typedef unsigned short bl_u16;
#endif

#ifdef BL_S16_OVERRIDE
typedef BL_S16_OVERRIDE bl_s16;
#else
typedef short bl_s16;
#endif

#ifdef BL_U32_OVERRIDE
typedef BL_U32_OVERRIDE bl_u32;
#else
typedef unsigned int bl_u32;
#endif

#ifdef BL_S32_OVERRIDE
typedef BL_S32_OVERRIDE bl_s32;
#else
typedef int bl_s32;
#endif
#define BL_NULL (void*)0

typedef bl_s8 bl_bool;

#define bl_true  1
#define bl_false 0

typedef void (*bl_GeneralCallback)(void* context);

typedef bl_s32 bl_fixed;

#define BL_FIXED_SCALE_FACTOR 1024

#define BL_INT_TO_FIXED(x) ((bl_fixed)((x) * BL_FIXED_SCALE_FACTOR))
#define BL_FIXED_TO_INT(x) ((x) / BL_FIXED_SCALE_FACTOR)

static inline bl_fixed bl_fixed_mul(bl_fixed a, bl_fixed b) {
    return (a * b) / BL_FIXED_SCALE_FACTOR;
}

static inline bl_fixed bl_fixed_div(bl_fixed a, bl_fixed b) {
    return (a * BL_FIXED_SCALE_FACTOR) / b;
}

typedef struct {
    bl_u8* arr;
    bl_u32 len;
} bl_U8FatPtr;

#endif // _BL_COMMON_H_
