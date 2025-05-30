#include "level_menuscreen.h"

#include "gallery.h"

#include "play_button.h"
#include "options_button.h"
#include "question_button.h"
#include "select_cursor.h"

#include "bl_text.h"
#include "bl_image.h"
#include "bl_input.h"
#include "bl_game_state.h"

#include "freak.h"
#include "tonc_memdef.h"

#include "sound_congrat.h"

typedef enum {
    MENUS_SELECTION_PLAY,
    MENUS_SELECTION_OPTS,
    MENUS_SELECTION_QUESTION,
    MENUS_SELECTION_MAX,
} MENU_SELECTION;

static MENU_SELECTION _menu_selection = MENUS_SELECTION_PLAY;

static bl_Image* p_bg_image = BL_NULL;
static bl_AudioPlayer* _p_audio = BL_NULL;

static void _init(void* p_context) {
    bl_AudioData audio_data = {
        .arr = audio_sound_congrat_sample,
        .info.len = audio_sound_congrat_sample_length,
    };

    _p_audio = bl_audio_player_create();
    _p_audio->init(_p_audio);
    _p_audio->set_song(_p_audio, audio_data);
    _p_audio->play(_p_audio);

    p_bg_image = bl_image_create(BL_IMAGE_MENU);
    p_bg_image->img_load(p_bg_image);

    bl_load_entity(get_play_button_entity_info());
    bl_load_entity(get_options_button_entity());
    bl_load_entity(get_question_button_entity());
    bl_load_entity(get_select_cursor_entity());
}

static void _update(void* p_context) {
    if(bl_key_hit(KEY_B)) {
        _menu_selection = (_menu_selection + 1) % MENUS_SELECTION_MAX;
        get_play_button_entity_info().p_functions[PLAY_BUTTON_FPTR_SELECT](BL_NULL);
    } else if(bl_key_hit(KEY_A)) {
        galleryGamestate* p_gs = getGameState();
        bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->pres);
    }
}

static void _menu_exit(void* p_context) {
    bl_audio_player_destroy(_p_audio);
    p_bg_image->img_unload(p_bg_image);
}

const bl_LevelCallbacksInfo get_level_menuscreen_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        //.on_exit_cb = BL_NULL,
        .on_exit_cb = _menu_exit, // TODO: this also makes the screen blank from the image unload, need to add defferred "safe" or whatever loading and unloading
    };

    return _callbacks;
}
