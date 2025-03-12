/**
 * @file bl_memory.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief Blade game engine memory file
 */

#ifndef _BL_MEMORY_H_
#define _BL_MEMORY_H_

#include "bl_common.h"
// TODO: this should be like ifndef'd or whatev, it's platform specific
#ifdef BL_PLATFORM_GBA
#include "bl_gba.h"
#endif

/**
 * BL_MEMCPY ->
 *     Platform specific memcpy implementation
 */
#ifndef BL_MEMCPY
#include <string.h>
#warning "BL_MEMCPY is not defined! Using <string.h> memcpy"
#define BL_MEMCPY(dest, src, count) memcpy(dest, src, count)
#endif

/**
 * BL_MEMSET ->
 *     Platform specific memset implementation
 */
#ifndef BL_MEMSET
#include <string.h>
#warning "BL_MEMSET is not defined! Using <string.h> memset"
#define BL_MEMSET(dest, value, count) memset(dest, value, count)
#endif

#endif // _BL_MEMORY_H_
