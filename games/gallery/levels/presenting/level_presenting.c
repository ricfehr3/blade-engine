#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_presenting.h"

#include "bl_audio.h"

#include "bl_game_state.h"

//#include "sound_shit.h"
#include "sound_star.h"
//#include "gallery_image.h"
#include "selectable_gallery.h"

#include "presenting_cbs.h"

#include "bl_input.h"
#include "bl_button.h"

#include "bl_widget.h"
#include "bl_gui.h"

static bl_AudioPlayer* _p_audio = BL_NULL;
static bl_GuiWidget* _p_instructions;

static bl_bool _hidden = bl_false;

static void _init_gui(void) {
    _p_instructions = bl_button_get(
        bl_vec2d_create(2, 126),
        BL_IMAGE_PRESENTATION_INSTRUCTIONS,
        BL_NULL,
        BL_NULL);
}

static void _init(void* p_context) {
    galleryGamestate* p_gs = getGameState();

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

    bl_load_entity(get_selectable_gallery_entity_callbacks());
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
