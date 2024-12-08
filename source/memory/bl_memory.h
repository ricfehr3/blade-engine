#ifndef _BL_MEMORY_H_
#define _BL_MEMORY_H_

#include "bl_common.h"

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
