#ifndef _BL_AUDIO_H_
#define _BL_AUDIO_H_

#include "bl_common.h"

typedef bl_U8FatPtr bl_AudioData;
typedef struct bl_AudioPlayer bl_AudioPlayer;
typedef struct bl_AudioPlayer {
    bl_u32 bitrate;

    void* p_platform_data;

    void (*set_song)(bl_AudioPlayer* p_audio_player, bl_AudioData audio_data);

    void (*init)(bl_AudioPlayer* p_audio_player);
    void (*play)(bl_AudioPlayer* p_audio_player);
    void (*stop)(bl_AudioPlayer* p_audio_player);

    void (*play_simple_noise)(bl_AudioPlayer* p_audio_player);
} bl_AudioPlayer;

bl_AudioPlayer* bl_audio_player_create(void);

void bl_audio_player_destroy(bl_AudioPlayer* p_audio_player);

#endif /* _BL_AUDIO_H_ */
