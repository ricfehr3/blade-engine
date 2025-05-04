/**
 * @file bl_level.h
 * @author Big Boi
 * @date 14 March 2025
 *
 * @brief This file defines the interface to setup and manage level changes as well as
 * specific level update functions via a set of callback functions.
 *
 */

#ifndef _BL_LEVEL_H_
#define _BL_LEVEL_H_

#include "bl_common.h"

/**
 * Define callback function structure, a typedef of @ref bl_GeneralCallback
 */
typedef bl_GeneralCallback bl_LevelCallback;

/**
 * Define level type as unsigned int. Levels are assumed to start at 0 and be
 * associated with a level number.
 */
typedef bl_u32 bl_level;

/**
 * @brief Level Callbacks.
 */
BL_STRUCT {
    /** Function called upon transitioning into state */
    bl_LevelCallback on_enter_cb;
    /** Function called every frame update */
    bl_LevelCallback on_update_cb;
    /** Function called upon exiting a state */
    bl_LevelCallback on_exit_cb;
} bl_LevelCallbacksInfo;

// need to register in order of levels
/**
 * @brief Register level callbacks. Need to register in order
 * TODO: Maybe add struct so you know what callbacks are mapped to what number, and have this return that number?
 *
 * @param[in] callbacks: Callbacks to register for level
 * @returns The offset of the newly registered level
 */
bl_level bl_register_level_callback(const bl_LevelCallbacksInfo callbacks);

/**
 * @brief Get current (active) level
 *
 * @return current level
 */
bl_level bl_current_level_get(void);

/**
 * @brief Register level change as an event. On update this will run the exit callback of the current level, then run the new levels
 * intro callback. Registers an event rather than directly changing the level to ensure consistency
 * in how functions are ran (like maybe theres something that needs to be updated in the event queue
 * before just overriding the current level)
 *
 * @param[in] level: New level to change to
 */
void bl_register_level_change_event(bl_level level);

/**
 * @brief Get the number of levels registered. Useful for ensuring level changes
 * have associated callbacks at level index from @ref bl_register_level_callback
 *
 * @return Number of registered levels
 */
bl_u32 bl_level_num_registered(void);

/**
 * @brief Initialize level manager subsystem
 */
void bl_level_init(void);

/**
 * @brief Frame update for level manager subsystem
 */
void bl_level_frame(void);

#endif // _BL_LEVEL_H_
