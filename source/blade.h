/**
 * @file blade.h
 * @author Big Boi
 * @date 14 March 2025
 * @brief Include header for all things Blade game engine. It provides basic
 * functions for initializing and running the engine, as well as including the
 * @ref bl_common.h header to bring in all engine subsystems and includes the
 * correct platform header.
 */

#ifndef _BLADE_H_
#define _BLADE_H_

#include "bl_common.h"

#ifdef BL_PLATFORM_GBA
    #include "bl_gba.h"
#endif

/**
 * @brief Initialize the Blade game engine
 */
void bl_init(void);

/**
 * @brief Run the Blade game engine
 */
void bl_run(void);

#endif // _BLADE_H_
