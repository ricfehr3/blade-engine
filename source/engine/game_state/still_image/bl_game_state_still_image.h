/**
 * @file bl_game_state_still_image.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief Callback functions for still image display state
 */

#ifndef _BL_GAME_STATE_STILL_IMAGE_H_
#define _BL_GAME_STATE_STILL_IMAGE_H_

/**
 * @brief Still image state callback for entering state
 * @param[in] context: generic data behind void* pointer
 */
void bl_game_state_still_image_entry_cb(void* context);
/**
 * @brief Still image state callback for frame updates
 * @param[in] context: generic data behind void* pointer
 */
void bl_game_state_still_image_update_cb(void* context);
/**
 * @brief Still image state callback for exiting state
 * @param[in] context: generic data behind void* pointer
 */
void bl_game_state_still_image_exit_cb(void* context);

#endif // _BL_GAME_STATE_ENTRY_H_
