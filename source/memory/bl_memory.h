#ifndef _BL_MEMORY_H_
#define _BL_MEMORY_H_


#define BL_PLATFORM_HEADER_FILE "bl_gba.h"

/**
 * BL_PLATFORM_HEADER_FILE ->
 *     Headerfile with platform specific configurations, including memory section
 *     with the following defintions:
 *         BL_MEMCPY
 *         BL_MEMSET
 */
#ifndef BL_PLATFORM_HEADER_FILE
#error "BL_PLATFORM_HEADER_FILE is not defined!"
#endif

#include BL_PLATFORM_HEADER_FILE

/**
 * BL_MEMCPY ->
 *     Platform specific memcpy implementation
 */
#ifndef BL_MEMCPY
#error "BL_MEMCPY is not defined!"
#endif

/**
 * BL_MEMSET ->
 *     Platform specific memset implementation
 */
#ifndef BL_MEMSET
#error "BL_MEMSET is not defined!"
#endif

#endif // _BL_MEMORY_H_
