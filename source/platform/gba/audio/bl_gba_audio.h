#ifndef _BL_GBA_AUDIO_H_
#define _BL_GBA_AUDIO_H_

#include "bl_audio.h"
#include "bl_gba.h"

typedef struct {
    bl_AudioData data;
    bl_u32 offset;
} bl_GBAAudioData;

bl_AudioPlayer* bl_gba_audio_player_create(void);
void bl_gba_audio_player_destroy(bl_AudioPlayer* p_audio_player);

#endif // _BL_GBA_AUDIO_H_
