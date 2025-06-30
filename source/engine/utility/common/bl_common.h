/**
 * @file bl_common.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief File containing common types and utility functions for the blade
 * game engine
 *
 * # Types
 *
 * ## Basic Types
 *
 * Since standard sized types may differentiate between architectures and the standard
 * library is not used, basic types are explicitly declared here. These types are the
 * preferred types, though it will work if you chose to use c types like char and int.
 *
 * The basic types are: \n
 * bl_u8: @ref BL_U8_OVERRIDE \n
 * bl_s8: @ref BL_S8_OVERRIDE \n
 * bl_u16: @ref BL_U16_OVERRIDE \n
 * bl_s16: @ref BL_S16_OVERRIDE \n
 * bl_u32: @ref BL_U32_OVERRIDE \n
 * bl_s32: @ref BL_S32_OVERRIDE \n \n
 *
 * ## Fixed Point
 *
 * Since handheld Nintendo consoles don't have FPU's on their boards, floating point
 * arithmatic is implemented in software and as a result is extremely slow. To fix
 * this, [fixed point](https://en.wikipedia.org/wiki/Fixed-point_arithmetic) arithmatic
 * is used. While addition and subtraction work normally in fixed point format, multiplication
 * and division must be done with the scaling factor in mind, hence the following convenience
 * functions/macros are provided.
 *
 * @ref BL_FIXED_SCALE_FACTOR \n
 * @ref BL_FIXED_TO_INT \n
 * @ref BL_INT_TO_FIXED \n
 * @ref bl_fixed_mul \n
 * @ref bl_fixed_div \n
 *
 * @ref BL_ALIGN \n
 * @ref BL_ALIGNMENT_SIZE \n
 */

#ifndef _BL_COMMON_H_
#define _BL_COMMON_H_

/**
 * Wrapper around structs to ensure correct packing if required
 */
#ifdef BL_ALIGN
#ifndef BL_ALIGNMENT_SIZE
#error "BL_ALIGN defined but not BL_ALIGNMENT_SIZE"
#endif
#define BL_STRUCT typedef struct __attribute__((aligned(BL_ALIGNMENT_SIZE)))
#else
#define BL_STRUCT typedef struct
#endif

/**
 * Blade unsigned 8-bit primative type
 */
#ifdef BL_U8_OVERRIDE
typedef BL_U8_OVERRIDE bl_u8;
#else
typedef unsigned char bl_u8;
#endif

/**
 * Blade Char Type
 */
typedef bl_u8 bl_char;

/**
 * Blade signed 8-bit primative type
 */
#ifdef BL_S8_OVERRIDE
typedef BL_S8_OVERRIDE bl_s8;
#else
typedef char bl_s8;
#endif

/**
 * Blade unsigned 16-bit primative type
 */
#ifdef BL_U16_OVERRIDE
typedef BL_U16_OVERRIDE bl_u16;
#else
typedef unsigned short bl_u16;
#endif

/**
 * Blade signed 16-bit primative type
 */
#ifdef BL_S16_OVERRIDE
typedef BL_S16_OVERRIDE bl_s16;
#else
typedef short bl_s16;
#endif

/**
 * Blade unsigned 32-bit primative type
 */
#ifdef BL_U32_OVERRIDE
typedef BL_U32_OVERRIDE bl_u32;
#else
typedef unsigned int bl_u32;
#endif

/**
 * Blade signed 32-bit primative type
 */
#ifdef BL_S32_OVERRIDE
typedef BL_S32_OVERRIDE bl_s32;
#else
typedef int bl_s32;
#endif

/**
 * Nothing, zilch, nada.
 * It's NULL but with BL_ in front of it
 */
#define BL_NULL (void*)0

/**
 * bool type
 *
 * defined by @ref bl_true and @ref bl_false
 */
typedef bl_s8 bl_bool;

/**
 * @brief stdbool.h substitute for true
 */
#define bl_true  1

/**
 * @brief stdbool.h substitute for false
 */
#define bl_false 0

/**
 * General callback type. No return, void* pointer for generic argument passing
 */
typedef void (*bl_FunctionPointer)(void* context);
typedef bl_FunctionPointer bl_GeneralCallback;

/**
 * Basic fixed point type, same as signed 32-bit integer
 */
typedef bl_s32 bl_fixed;

/**
 * Scaling factor for fixed point. Basically theres this many values between 0.0 and 1.0
 */
#define BL_FIXED_SCALE_FACTOR 10000

/**
 * Convert an integer into fixed point value
 */
#define BL_INT_TO_FIXED(x) ((bl_fixed)((x) * BL_FIXED_SCALE_FACTOR))

/**
 * Convert an fixed point value into an integer
 */
#define BL_FIXED_TO_INT(x) ((x) / BL_FIXED_SCALE_FACTOR)

/**
 * @brief Multiply two fixed point values
 *
 * @param[in] a: first value to multiply
 * @param[in] b: second value to multiply
 * @return a*b in fixed point
 */
static inline bl_fixed bl_fixed_mul(bl_fixed a, bl_fixed b) {
    return (a * b) / BL_FIXED_SCALE_FACTOR;
}

/**
 * @brief Multiply two fixed point values
 *
 * @param[in] a: numerator
 * @param[in] b: denominator
 * @return a/b in fixed point
 */
static inline bl_fixed bl_fixed_div(bl_fixed a, bl_fixed b) {
    return (a * BL_FIXED_SCALE_FACTOR) / b;
}

typedef struct {
    /** Length of array */
    bl_u32 len;
    /** Current iterator */
    bl_u32 itr;
} bl_FatPtrInfo;

#define BL_MAKE_TYPED_FAT_POINTER(type)                                        \
    typedef struct {                                                           \
        type * arr;                                                            \
        bl_FatPtrInfo info;                                                    \
    } type##FatPtr;

//#define BL_MAKE_FAT_POINTER_STATIC_ARRAY(type, len) \


BL_MAKE_TYPED_FAT_POINTER(bl_u8);
BL_MAKE_TYPED_FAT_POINTER(bl_u16);
BL_MAKE_TYPED_FAT_POINTER(bl_u32);

// TODO: these don't work with struct members cuz the '.', you
// shoudl fix this and use it in the gallery
#define BL_ARRAY_AT_ITR(array) array.arr[array.info.itr]
#define BL_ARRAY_AT_INC_ITR(array) array.arr[array.info.itr++]
#define BL_ARRAY_REMAINING(array) array.info.len - array.info.itr
#define BL_ARRAY_INC_ITR(array) array.info.itr++
#define BL_ARRAY_ADD_ITR(array, val) array.info.itr+=val
#define BL_ARRAY_ITR(array) array.info.itr
#define BL_ARRAY_RESET_ITR(array) array.info.itr=0

static inline bl_u32 bl_set_bit(bl_u32 value, bl_u8 bit) {
    return value | (1U << bit);
}

static inline bl_u32 bl_clear_bit(bl_u32 value, bl_u8 bit) {
    return value & ~(1U << bit);
}

static inline bl_bool bl_get_bit(bl_u32 value, bl_u8 bit) {
    return (value >> bit) & 1U;
}


#endif // _BL_COMMON_H_
