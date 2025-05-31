#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_presenting.h"

#include "bl_audio.h"

#include "bl_game_state.h"

#include "sound_shit.h"
//#include "gallery_image.h"
#include "selectable_gallery.h"

#include "presenting_cbs.h"

#include "bl_input.h"
#include "bl_button.h"

#include "bl_widget.h"
#include "bl_gui.h"

static bl_AudioPlayer* _p_audio = BL_NULL;
static bl_GuiWidget* _p_button_a_instruction;

static void _init(void* p_context) {

    bl_AudioData audio_data = {
        .arr = audio_sound_shit_sample,
        .info.len = audio_sound_shit_sample_length,
    };

    _p_audio = bl_audio_player_create();
    _p_audio->init(_p_audio);
    _p_audio->set_song(_p_audio, audio_data);
    _p_audio->play(_p_audio);

    _p_button_a_instruction = bl_button_get(
        bl_vec2d_create(3, 150),
        BL_IMAGE_A_ICON,
        BL_NULL,
        BL_NULL);

    bl_load_entity(get_selectable_gallery_entity_callbacks());
    bl_load_entity(get_gui_entity_info());
}

static void _update(void* p_context) {
    if(bl_key_hit(KEY_B)) {
        galleryGamestate* p_gs = getGameState();
        bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->menu);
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
