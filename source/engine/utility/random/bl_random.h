/**
 * @file bl_random.h
 * @author Big Boi
 * @date 12 March 2025
 * @brief File containing the random number subsystem for the blade game engine.
 *
 * This is a direct copy of how doom does it. There's a table with @ref BL_RANDOM_TABLE_LEN
 * values and when you get a value, it iterates the counter for the next "random" number
 */

#ifndef _BL_RANDOM_H_
#define _BL_RANDOM_H_

#include "bl_common.h"

/**
 * @brief Initialize the random number subsystem
 */
void bl_random_init(void);
/**
 * @brief Get a random number
 * @return psuedo-random number from the random table
 */
bl_u8 bl_random_get(void);
/**
 * @brief Get a random number 0 - 1 as fixed point
 * @return psuedo-random number between 0.0 and 1.0 as fixed point
 */
bl_fixed bl_random_fixed_get(void);

#endif // _BL_RANDOM_H_
