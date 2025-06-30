/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include "bl_audio.h"
#include "bl_entity.h"
#include "bl_image.h"
#include "bl_level.h"


#include "level_intro.h"

#include "gallery.h"
#include "image_gallery.h"
#include "image_pairs.h"

#include "sound_intro.h"


/******************************************************************************
 *                                  MACROS                                    *
 ******************************************************************************/


/******************************************************************************
 *                                  ENUMS                                     *
 ******************************************************************************/


/******************************************************************************
 *                                 STRUCTS                                    *
 ******************************************************************************/


/******************************************************************************
 *                     STATIC FUNCTIONS DECLARATIONS                          *
 ******************************************************************************/

static void _change_level(void* p_ctx);
static void _level_intro_init(void* p_context);
static void _level_intro_update(void* p_context);
static void _level_intro_exit(void* p_context);


/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/

static bl_Image* _p_image = BL_NULL;
static bl_AudioPlayer* _p_audio = BL_NULL;

static bl_u32 _counter = 0;
static const bl_u32 _scale = 8;


static void _change_level(void* p_ctx) {
    (void)p_ctx;

    galleryGamestate* p_gs = getGameState();
    bl_register_level_change_event(p_gs->menu);
}

static void _level_intro_init(void* p_context) {
    bl_AudioData audio_data = {
        .arr = audio_sound_intro_sample,
        .info.len = audio_sound_intro_sample_length,
    };

    _p_audio = bl_audio_player_create();
    _p_audio->init(_p_audio);
    _p_audio->set_song(_p_audio, audio_data);
    _p_audio->play(_p_audio);

    bl_Entity* p_gallery_entity = bl_load_entity(get_image_gallery_entity_callbacks());

    set_image_gallery_autoplay(p_gallery_entity, bl_true);
    set_image_gallery_images(p_gallery_entity, _intro_image_pairs, 2);
    set_image_gallery_conditional_callback(p_gallery_entity, _change_level, 2);
}

static void _level_intro_update(void* p_context) {}

static void _level_intro_exit(void* p_context) {
    bl_audio_player_destroy(_p_audio);
}

/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

const bl_LevelCallbacksInfo get_level_intro_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _level_intro_init,
        .on_update_cb = _level_intro_update,
        .on_exit_cb = _level_intro_exit,
    };

    return _callbacks;
}
