#include "bl_entity.h"
#include "bl_image.h"
#include "tonc_memmap.h"
#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_intro.h"

#include "bl_audio.h"

#include "gallery_intro.h"
#include "selectable_gallery.h"

#include "sound_trance.h"

static bl_Image* _p_image = BL_NULL;
static bl_AudioPlayer* _p_audio = BL_NULL;

static bl_u32 _counter = 0;
static const bl_u32 _scale = 8;

static void _init(void* p_context) {
    bl_AudioData audio_data = {
        .arr = audio_sound_trance_sample,
        .info.len = audio_sound_trance_sample_length,
    };

    _p_audio = bl_audio_player_create();
    _p_audio->init(_p_audio);
    _p_audio->set_song(_p_audio, audio_data);
    _p_audio->play(_p_audio);

    bl_load_entity(get_gallery_intro_entity_callbacks());
}

static void _update(void* p_context) {}

static void _level_exit(void* p_context) {
    bl_audio_player_destroy(_p_audio);
}

const bl_LevelCallbacksInfo get_level_intro_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _level_exit,
    };

    return _callbacks;
}
