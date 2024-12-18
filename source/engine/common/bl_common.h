#ifndef _BL_COMMON_H_
#define _BL_COMMON_H_

// these should be defined outside of the project
#define BL_PLATFORM_HEADER_FILE "bl_gba.h"
#define BL_GAME_HEADER_FILE "breakout.h"
#define BL_ENTITIES_FILE "breakout_entities.h"

/**
 * BL_PLATFORM_HEADER_FILE ->
 *     Headerfile with platform specific configurations, including memory section
 *     with the following defintions:
 *         bl_memory.h:
 *             BL_MEMCPY
 *             BL_MEMSET
 */
#ifndef BL_PLATFORM_HEADER_FILE
#error "BL_PLATFORM_HEADER_FILE is not defined!"
#else
//#include BL_PLATFORM_HEADER_FILE
#endif

#ifndef BL_GAME_HEADER_FILE
#error "BL_GAME_HEADER_FILE is not defined!"
#else
//#include BL_GAME_HEADER_FILE
#endif


/**
 * BL_ALIGN ->
 *     Align structs to bytes defined by BL_ALIGNMENT_SIZE
 *
 * BL_ALIGNMENT_SIZE ->
 *     Size in bytes of struct alignment size
 */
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

#endif // _BL_COMMON_H_
