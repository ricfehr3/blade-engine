/**
 * @file bl_audio.h
 * @author Big Boi
 * @date 12 March 2025
 * @brief File containing the audio subsystem interface for the blade game engine.
 * For playing songs/sound effects/samples.
 */

#ifndef _BL_AUDIO_H_
#define _BL_AUDIO_H_

#include "bl_common.h"

/**
 * Audio data, a u8 fat pointer to have array + length
 */
typedef bl_u8FatPtr bl_AudioData;

typedef struct bl_AudioPlayer bl_AudioPlayer;

/**
 * Audio player struct
 *
 * Contains function pointers for platform specific overrides
 */
typedef struct bl_AudioPlayer {
    /** Audio sample bitrate */
    bl_u32 bitrate;

    /** Abstract pointer for platform specific data */
    void* p_platform_data;

    /**
     * @brief Set pointer to play audio data from
     *
     * @param p_audio_player: Pointer to bl_AudioPlayer for the song. Meant to pass a
     * pointer to itself for platform compatibility
     * @param audio_data: Fat pointer containing song and length
     */
    void (*set_song)(bl_AudioPlayer* p_audio_player, bl_AudioData audio_data);

    /**
     * @brief Initialize audio player
     *
     * @param p_audio_player: Pointer to audio player struct to be initialized. Meant
     * to be a pointer to itself for platform compatibility
     */
    void (*init)(bl_AudioPlayer* p_audio_player);

    /**
     * @brief Play audio player sample
     *
     * @param p_audio_player: Pointer to audio player struct. Meant
     * to be a pointer to itself for platform compatibility. Must load data with 'set_song'
     * function first.
     */
    void (*play)(bl_AudioPlayer* p_audio_player);

    /**
     * @brief Stop audio player sample
     *
     * @param p_audio_player: Pointer to audio player struct. Meant to be a pointer
     * to itself for platform compatibility.
     */
    void (*stop)(bl_AudioPlayer* p_audio_player);

    /**
     * @brief Test function for playing a basic boop. Will be removed later with
     * better implementation
     *
     * @param p_audio_player: Pointer to audio player struct. Meant to be a pointer
     * to itself for platform compatibility.
     */
    void (*play_simple_noise)(bl_AudioPlayer* p_audio_player);
} bl_AudioPlayer;

/**
 * @brief Create an audio player
 *
 * Create an audio player. Used to implement the first class ADT pattern. Implemented
 * in platform layer.
 *
 * @return Pointer to a newly created audio player.
 */
bl_AudioPlayer* bl_audio_player_create(void);

/**
 * @brief Destroy an audio player
 *
 * Destroy an audio player. Used to implement the first class ADT pattern. Implemented
 * in platform layer.
 *
 * @param p_audio_player: Valid pointer to an audio player.
 */
void bl_audio_player_destroy(bl_AudioPlayer* p_audio_player);

#endif /* _BL_AUDIO_H_ */
