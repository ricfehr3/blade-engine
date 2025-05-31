#include "bl_gba_image.h"
#include "bl_image.h"
#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_options.h"

#include "bl_audio.h"
#include "bl_input.h"
#include "bl_game_state.h"

//#include "sound_trance.h"

static bl_Image* _p_bg_image = BL_NULL;

static bl_u32 _counter = 0;
static const bl_u32 _scale = 8;

static void _init(void* p_context) {
    _p_bg_image = bl_image_create(BL_IMAGE_OPTIONS_SCREEN);
    _p_bg_image->img_load(_p_bg_image);
}

static void _update(void* p_context) {
    if(bl_key_hit(KEY_B)) {
        galleryGamestate* p_gs = getGameState();
        bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->menu);
    }
}

static void _level_exit(void* p_context) {
    _p_bg_image->img_unload(_p_bg_image);
    _p_bg_image = BL_NULL;
}

const bl_LevelCallbacksInfo get_level_options_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _level_exit,
    };

    return _callbacks;
}
