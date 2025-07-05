#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_presenting.h"

#include "bl_audio.h"

#include "bl_game_state.h"

//#include "sound_shit.h"
#include "sound_star.h"
//#include "gallery_image.h"
#include "selectable_gallery.h"
#include "image_pairs.h"


#include "bl_input.h"

#include "bl_widget.h"
#include "bl_gui.h"

#define INSTRUCTIONS_IMAGE_X         BL_INT_TO_FIXED(2)
#define INSTRUCTIONS_IMAGE_Y         BL_INT_TO_FIXED(126)

static bl_AudioPlayer* _p_audio = BL_NULL;
static bl_GuiWidget* _p_instructions;

static bl_bool _hidden = bl_false;
static bl_u32 _image_count = 0;

static void _init_gui(void) {
    bl_GuiWidgetInitInfo instructions_info = {
        .pos = bl_vec2d_create(INSTRUCTIONS_IMAGE_X, INSTRUCTIONS_IMAGE_Y),
        .has_sprite = bl_true,
        .image_type = BL_IMAGE_PRESENTATION_INSTRUCTIONS,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
    };
    _p_instructions = bl_widget_get(instructions_info);
}

static void _init(void* p_context) {
    galleryGamestate* p_gs = getGameState();

    _image_count = 0;

    if(p_gs->sound) {
        bl_AudioData audio_data = {
            .arr = audio_sound_star_sample,
            .info.len = audio_sound_star_sample_length,
        };

        _p_audio = bl_audio_player_create();
        _p_audio->init(_p_audio);
        _p_audio->set_song(_p_audio, audio_data);
        _p_audio->play(_p_audio);
    }

    _init_gui();

    _hidden = bl_false;

    bl_Entity* p_gallery_entity = bl_load_entity(get_selectable_gallery_entity_callbacks());
    set_selectable_gallery_images(p_gallery_entity, _image_pairs, IMAGE_PAIR_NUM);
    set_selectable_gallery_autoplay(p_gallery_entity, bl_false);

    bl_load_entity(bl_gui_get_entity_info());
}

static void _update(void* p_context) {
    if(bl_key_hit(KEY_B)) {
        galleryGamestate* p_gs = getGameState();
        bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->menu);
    } else if(bl_key_hit(KEY_L)) {
        _hidden = !_hidden;
        bl_gui_hide(_hidden);
    }
}

static void _level_exit(void* p_context) {
    bl_audio_player_destroy(_p_audio);
}

const bl_LevelCallbacksInfo get_level_presenting_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _level_exit,
    };

    return _callbacks;
}
