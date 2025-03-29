#include "blade.h"
#include "bl_video.h"

bl_VideoPlayer* bl_video_player_create(void) {
#ifdef BL_PLATFORM_GBA
    return bl_gba_video_player_create();
#endif
}

void bl_video_player_destroy(bl_VideoPlayer* p_video_player) {
#ifdef BL_PLATFORM_GBA
    bl_gba_video_player_destroy(p_video_player);
#endif
}
