#include "bl_gba_image.h"
#include "bl_image.h"
#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_about.h"

#include "bl_audio.h"
#include "bl_input.h"
#include "bl_game_state.h"

#include "sound_menu.h"
//#include "sound_trance.h"

static bl_Image* _p_bg_image = BL_NULL;
static bl_AudioPlayer* _p_audio = BL_NULL;

static bl_u32 _counter = 0;
static const bl_u32 _scale = 8;

static void _init(void* p_context) {
    _p_bg_image = bl_image_create(BL_IMAGE_ABOUT_SCREEN);
    _p_bg_image->img_load(_p_bg_image);

    _p_audio = bl_audio_player_create();
    _p_audio->init(_p_audio);
    galleryGamestate* p_gs = getGameState();
    bl_AudioData audio_data = {
        .arr = audio_sound_menu_sample,
        .info.len = audio_sound_menu_sample_length,
    };

    _p_audio->set_song(_p_audio, audio_data);
    if(p_gs->sound) {
        _p_audio->play(_p_audio);
    }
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
    bl_audio_player_destroy(_p_audio);
}

const bl_LevelCallbacksInfo get_level_about_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _level_exit,
    };

    return _callbacks;
}
