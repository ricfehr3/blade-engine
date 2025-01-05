#include "bl_audio.h"

#ifdef BL_PLATFORM_GBA
#include "bl_gba.h"
#else
#error "Sorry, only GBA rn"
#endif

bl_AudioPlayer* bl_audio_player_create(void) {
#ifdef BL_PLATFORM_GBA
    return bl_gba_audio_player_create();
#endif
}

void bl_audio_player_destroy(bl_AudioPlayer* p_audio_player) {
#ifdef BL_PLATFORM_GBA
    bl_gba_audio_player_destroy(p_audio_player);
#endif
}
