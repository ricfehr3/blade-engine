/**
 * @file bl_game_state_playing.h
 * @author Big Boi
 * @date 2 Jan 2025
 * @brief Callback functions for blade engine playing game state.
 *
 * The "playing" game state is the main gameplay section where the player is
 * in control the game entities frame callback are processed.
 */

#ifndef _BL_GAME_STATE_PLAYING_H_
#define _BL_GAME_STATE_PLAYING_H_

#include "bl_common.h"

/**
 * @brief Blade engine playing state callback for entering state
 * @param[in] context: generic data behind void* pointer
 */
void bl_game_state_playing_entry_cb(void* context);
/**
 * @brief Blade engine playing state callback for frame updates
 * @param[in] context: generic data behind void* pointer
 */
void bl_game_state_playing_update_cb(void* context);
/**
 * @brief Blade engine playing state callback for exiting state
 * @param[in] context: generic data behind void* pointer
 */
void bl_game_state_playing_exit_cb(void* context);

#endif // _BL_GAME_STATE_PLAYING_H_
