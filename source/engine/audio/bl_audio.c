#include "blade.h"
#include "bl_audio.h"

bl_AudioPlayer* bl_audio_player_create(void) {
#ifdef BL_PLATFORM_GBA
    return bl_gba_audio_player_create();
#endif
}

void bl_audio_player_destroy(bl_AudioPlayer* p_audio_player) {
    // should I keep this in and let slackers get away with not managing memory?
    // If an occasion arises where I may legitimately need to pass a null here,
    // I'll uncomment it. Otherwise, whatever.
    //if(!p_audio_player) return;
#ifdef BL_PLATFORM_GBA
    bl_gba_audio_player_destroy(p_audio_player);
#endif
}
