#ifndef _BL_GBA_AUDIO_H_
#define _BL_GBA_AUDIO_H_

#include "bl_audio.h"
#include "bl_gba.h"

typedef struct {
} bl_GBAAudioData;

void (*set_song)(bl_AudioPlayer* p_audio_player, bl_AudioData audio_data);

void (*init)(bl_AudioPlayer* p_audio_player);
void (*play)(bl_AudioPlayer* p_audio_player);
void (*stop)(bl_AudioPlayer* p_audio_player);

#endif // _BL_GBA_AUDIO_H_
