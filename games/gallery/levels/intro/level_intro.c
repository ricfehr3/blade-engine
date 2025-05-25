#include "bl_entity.h"
#include "bl_image.h"
#include "tonc_memmap.h"
#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_intro.h"

#include "bl_audio.h"

#include "gallery_image.h"

#include "sound_trance.h"

static bl_Image* _p_image = BL_NULL;
static bl_AudioPlayer* _p_audio = BL_NULL;

static bl_u32 _counter = 0;
static const bl_u32 _scale = 8;

static void _init(void* context) {
    //REG_BLDCNT= BLD_BG0 | BLD_WHITE;
    //REG_BLDY = 0x1f;

    bl_AudioData audio_data = {
        .arr = audio_sound_trance_sample,
        .info.len = audio_sound_trance_sample_length,
    };

    _p_audio = bl_audio_player_create();
    _p_audio->init(_p_audio);
    _p_audio->set_song(_p_audio, audio_data);
    _p_audio->play(_p_audio);

    bl_load_entity(get_gallery_image_entity_callbacks());

    //bl_Image* image = bl_image_create(BL_IMAGE_INTRO);
    //image->img_load(image);

    //_counter = 0;
}

static void _update(void* context) {
    //bl_u32 fade =  0xf - (_counter / _scale);
    //if(fade > 0) _counter++;

    //REG_BLDY = fade;
}

static void _exit(void* context) {
    bl_audio_player_destroy(_p_audio);
    bl_unload_entities();
}

const bl_LevelCallbacksInfo get_level_intro_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _exit,
    };

    return _callbacks;
}
