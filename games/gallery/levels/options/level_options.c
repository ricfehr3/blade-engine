#include "bl_gba_image.h"
#include "bl_image.h"
#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_options.h"

#include "bl_audio.h"
#include "bl_input.h"
#include "bl_game_state.h"
#include "bl_widget.h"
#include "bl_button.h"
#include "bl_gui.h"

//#include "sound_trance.h"

static bl_Image* _p_bg_image = BL_NULL;

static bl_u32 _counter = 0;
static const bl_u32 _scale = 8;

static bl_GuiWidget* _p_theme;
static bl_GuiWidget* _p_sound_on;
static bl_GuiWidget* _p_sound_off;
static bl_GuiWidget* _p_cursor;

static void _init_gui(void) {
    _p_theme = bl_button_get(
        bl_vec2d_create(200, 100),
        BL_IMAGE_THEME_ICON,
        BL_NULL,
        BL_NULL);

    _p_sound_on = bl_button_get(
        bl_vec2d_create(100, 60),
        BL_IMAGE_SOUND_ON,
        BL_NULL,
        BL_NULL);

    _p_sound_off = bl_button_get(
        bl_vec2d_create(100, 60),
        BL_IMAGE_SOUND_OFF,
        BL_NULL,
        BL_NULL);

    _p_cursor = bl_button_get(
        bl_vec2d_create(120, 60),
        BL_IMAGE_SELECT_CURSOR,
        BL_NULL,
        BL_NULL);
}

static void _init(void* p_context) {
    _p_bg_image = bl_image_create(BL_IMAGE_OPTIONS_SCREEN);
    _p_bg_image->img_load(_p_bg_image);
    _init_gui();

    bl_load_entity(bl_gui_get_entity_info());
}

static void _update(void* p_context) {
    galleryGamestate* p_gs = getGameState();

    if(bl_key_hit(KEY_B)) {
        bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->menu);
    } else if(bl_key_hit(KEY_A)) {
        p_gs->sound = !p_gs->sound;
    }

    if(p_gs->sound) {
        _p_sound_on->sprite_info.p_sprite->hidden = bl_true;
        _p_sound_off->sprite_info.p_sprite->hidden = bl_false;
    } else {
        _p_sound_on->sprite_info.p_sprite->hidden = bl_false;
        _p_sound_off->sprite_info.p_sprite->hidden = bl_true;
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
