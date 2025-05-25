#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_presenting.h"

#include "bl_audio.h"

#include "sound_shit.h"
//#include "gallery_image.h"
#include "selectable_gallery.h"

#include "presenting_cbs.h"

static bl_Image* _p_image = BL_NULL;
static bl_AudioPlayer* _p_audio = BL_NULL;

static void _init(void* context) {
    //bl_load_entity(get_gallery_image_entity_callbacks());
    bl_load_entity(get_selectable_gallery_entity_callbacks());

    bl_AudioData audio_data = {
        .arr = audio_sound_shit_sample,
        .info.len = audio_sound_shit_sample_length,
    };

    _p_audio = bl_audio_player_create();
    _p_audio->init(_p_audio);
    _p_audio->set_song(_p_audio, audio_data);
    _p_audio->play(_p_audio);
}

const bl_LevelCallbacksInfo get_level_presenting_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = BL_NULL,
        .on_exit_cb = BL_NULL,
    };

    return _callbacks;
}
