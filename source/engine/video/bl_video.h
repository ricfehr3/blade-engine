#ifndef _BL_VIDEO_H_
#define _BL_VIDEO_H_

#include "bl_common.h"

#define MAX_VIDEO_DESCRIPTION_STRING_SIZE 128
#define MAX_FILL_QUEUE_ENTRIES 4

BL_STRUCT bl_VideoPlayer bl_VideoPlayer;

BL_STRUCT bl_VideoPlayer {
    /** Abstract pointer for platform specific data */
    void* p_platform_data;

    /**
     * @brief Initialize video player
     *
     * @param p_video_player: Pointer to video player struct to be initialized. Meant
     * to be a pointer to itself for platform compatibility
     */
    void (*init)(bl_VideoPlayer* p_video_player);

    /**
     * @brief Process and display a video frame
     *
     * @param p_video_player: Pointer to video player struct. Meant
     * to be a pointer to itself for platform compatibility. Must load data with 'set_song'
     * function first.
     */
    void (*play_frame)(bl_VideoPlayer* p_video_player);
} bl_VideoPlayer;

/**
 * @brief Create a video player
 *
 * Create a video player. Used to implement the first class ADT pattern. Implemented
 * in platform layer.
 *
 * @return Pointer to a newly created video player.
 */
bl_VideoPlayer* bl_video_player_create(void);

/**
 * @brief Destroy a video player
 *
 * Destroy a video player. Used to implement the first class ADT pattern. Implemented
 * in platform layer.
 *
 * @param p_video _player: Valid pointer to a video player.
 */
void bl_video_player_destroy(bl_VideoPlayer* p_video_player);


#endif // _BL_VIDEO_H_
