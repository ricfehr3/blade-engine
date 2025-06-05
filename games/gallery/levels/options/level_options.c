#include "bl_common.h"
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

#include "sound_tropical.h"

//#include "sound_trance.h"

static bl_AudioPlayer* _p_audio = BL_NULL;
static bl_Image* _p_bg_image = BL_NULL;

static bl_u32 _counter = 0;
static const bl_u32 _scale = 34;

static bl_GuiWidget* _p_theme_a;
static bl_GuiWidget* _p_theme_b;
//static bl_GuiWidget* _p_theme_c;
static bl_GuiWidget* _p_sound_on;
static bl_GuiWidget* _p_sound_off;
static bl_GuiWidget* _p_cursor;
static bl_GuiWidget* _p_cursor_2;
static bl_GuiWidget* _p_cursor_3;
static bl_GuiWidget* _p_cursor_option;

static bl_bool _flipped_prev = bl_false;

typedef enum {
    GUI_SEL_SOUND,
    GUI_SEL_THEME,
    GUI_SEL_CURSOR,
    GUI_SEL_MAX,
} _guiSelections;

static _guiSelections _gui_selection = GUI_SEL_SOUND;

#define CURSOR_OPTION_IMAGE_X  10
#define CURSOR_OPTION_IMAGE_Y  80

#define SOUND_IMAGE_X         100
#define SOUND_IMAGE_Y          40

#define THEME_IMAGE_X         200
#define THEME_IMAGE_Y          80

static void update_cursor_on_change(galleryGamestate* p_gs);
static void update_theme_on_change(galleryGamestate* p_gs);

static void _init_gui(void) {
    _gui_selection = GUI_SEL_SOUND;
    galleryGamestate* p_gs = getGameState();

    _p_theme_a = bl_button_get(
        bl_vec2d_create(THEME_IMAGE_X, THEME_IMAGE_Y),
        BL_IMAGE_THEME_A_ICON,
        BL_NULL,
        BL_NULL);

    _p_theme_b = bl_button_get(
        bl_vec2d_create(THEME_IMAGE_X, THEME_IMAGE_Y),
        BL_IMAGE_THEME_B_ICON,
        BL_NULL,
        BL_NULL);

    /*
    _p_theme_c = bl_button_get(
        bl_vec2d_create(THEME_IMAGE_X, THEME_IMAGE_Y),
        BL_IMAGE_THEME_C_ICON,
        BL_NULL,
        BL_NULL);
        */

    _p_sound_on = bl_button_get(
        bl_vec2d_create(SOUND_IMAGE_X, SOUND_IMAGE_Y),
        BL_IMAGE_SOUND_ON,
        BL_NULL,
        BL_NULL);

    _p_sound_off = bl_button_get(
        bl_vec2d_create(SOUND_IMAGE_X, SOUND_IMAGE_Y),
        BL_IMAGE_SOUND_OFF,
        BL_NULL,
        BL_NULL);

    _p_cursor_3 = bl_button_get(
        bl_vec2d_create(SOUND_IMAGE_X + _scale, SOUND_IMAGE_Y),
        BL_IMAGE_SELECT_CURSOR_3,
        BL_NULL,
        BL_NULL);

    _p_cursor_2 = bl_button_get(
        bl_vec2d_create(SOUND_IMAGE_X + _scale, SOUND_IMAGE_Y),
        BL_IMAGE_SELECT_CURSOR_2,
        BL_NULL,
        BL_NULL);

    _p_cursor = bl_button_get(
        bl_vec2d_create(SOUND_IMAGE_X + _scale, SOUND_IMAGE_Y),
        BL_IMAGE_SELECT_CURSOR,
        BL_NULL,
        BL_NULL);

    _p_cursor_option = bl_button_get(
        bl_vec2d_create(CURSOR_OPTION_IMAGE_X, CURSOR_OPTION_IMAGE_Y),
        BL_IMAGE_CURSOR_OPTION_ICON,
        BL_NULL,
        BL_NULL);
}

static void _init(void* p_context) {
    _flipped_prev = bl_false;
    _p_bg_image = bl_image_create(BL_IMAGE_OPTIONS_SCREEN);
    _p_bg_image->img_load(_p_bg_image);
    _init_gui();

    bl_load_entity(bl_gui_get_entity_info());

    _p_audio = bl_audio_player_create();
    _p_audio->init(_p_audio);
    galleryGamestate* p_gs = getGameState();
    bl_AudioData audio_data = {
        .arr = audio_sound_tropical_sample,
        .info.len = audio_sound_tropical_sample_length,
    };

    _p_audio->set_song(_p_audio, audio_data);
    if(p_gs->sound) {
        _p_audio->play(_p_audio);
    }

    update_cursor_on_change(p_gs);
    update_theme_on_change(p_gs);
}

static void move_cursor(void) {
    bl_bool flipped = bl_false;

    switch(_gui_selection) {
        case GUI_SEL_SOUND:
            _p_cursor->pos.x = _p_sound_off->pos.x + _scale;
            _p_cursor->pos.y = _p_sound_off->pos.y;
            _p_cursor_2->pos.x = _p_sound_off->pos.x + _scale;
            _p_cursor_2->pos.y = _p_sound_off->pos.y;
            _p_cursor_3->pos.x = _p_sound_off->pos.x + _scale;
            _p_cursor_3->pos.y = _p_sound_off->pos.y;
            break;
        case GUI_SEL_THEME:
            _p_cursor->pos.x = _p_theme_a->pos.x - _scale;
            _p_cursor->pos.y = _p_theme_a->pos.y;
            _p_cursor_2->pos.x = _p_theme_a->pos.x - _scale;
            _p_cursor_2->pos.y = _p_theme_a->pos.y;
            _p_cursor_3->pos.x = _p_theme_a->pos.x - _scale;
            _p_cursor_3->pos.y = _p_theme_a->pos.y;
            flipped = bl_true;
            break;
        case GUI_SEL_CURSOR:
            _p_cursor->pos.x = _p_cursor_option->pos.x + _scale;
            _p_cursor->pos.y = _p_cursor_option->pos.y;
            _p_cursor_2->pos.x = _p_cursor_option->pos.x + _scale;
            _p_cursor_2->pos.y = _p_cursor_option->pos.y;
            _p_cursor_3->pos.x = _p_cursor_option->pos.x + _scale;
            _p_cursor_3->pos.y = _p_cursor_option->pos.y;
            break;
        default:
            break;
    }

    if(flipped != _flipped_prev) {
        if(flipped ^ _p_cursor->sprite_info.p_sprite->h_flip) {
            bl_sprite_flip(_p_cursor->sprite_info.p_sprite);
            bl_sprite_flip(_p_cursor_2->sprite_info.p_sprite);
            bl_sprite_flip(_p_cursor_3->sprite_info.p_sprite);
        }
    }

    _flipped_prev = flipped;
}

static void update_cursor_on_change(galleryGamestate* p_gs) {
    switch(p_gs->cursor) {
        case GALLERY_CURSOR_FINGER:
            _p_cursor->sprite_info.p_sprite->hidden = bl_false;
            _p_cursor_2->sprite_info.p_sprite->hidden = bl_true;
            _p_cursor_3->sprite_info.p_sprite->hidden = bl_true;
            break;
        case GALLERY_CURSOR_FROG:
            _p_cursor->sprite_info.p_sprite->hidden = bl_true;
            _p_cursor_2->sprite_info.p_sprite->hidden = bl_false;
            _p_cursor_3->sprite_info.p_sprite->hidden = bl_true;
            break;
        case GALLERY_CURSOR_FOOT:
            _p_cursor->sprite_info.p_sprite->hidden = bl_true;
            _p_cursor_2->sprite_info.p_sprite->hidden = bl_true;
            _p_cursor_3->sprite_info.p_sprite->hidden = bl_false;
            break;
        default:
            break;
    }
}

static void update_theme_on_change(galleryGamestate* p_gs) {
    _p_theme_a->sprite_info.p_sprite->p_image->img_unload(_p_theme_a->sprite_info.p_sprite->p_image);

    switch(p_gs->theme) {
        case GALLERY_THEME_A:
            //_p_theme_a->sprite_info.p_sprite->p_image = bl_image_create(BL_IMAGE_THEME_A_ICON);
            //_p_theme_a->sprite_info.p_sprite->hidden = bl_false;
            //_p_theme_b->sprite_info.p_sprite->hidden = bl_true;
            //_p_theme_c->sprite_info.p_sprite->hidden = bl_true;
            break;
        case GALLERY_THEME_B:
            //_p_theme_a->sprite_info.p_sprite->p_image = bl_image_create(BL_IMAGE_THEME_B_ICON);
            //_p_theme_a->sprite_info.p_sprite->hidden = bl_true;
            //_p_theme_b->sprite_info.p_sprite->hidden = bl_false;
            //_p_theme_c->sprite_info.p_sprite->hidden = bl_true;
            break;
        //case GALLERY_THEME_C:
            //_p_theme_a->sprite_info.p_sprite->hidden = bl_true;
            //_p_theme_b->sprite_info.p_sprite->hidden = bl_true;
            //_p_theme_c->sprite_info.p_sprite->hidden = bl_false;
            break;
        default:
            break;
    }

    _p_theme_a->sprite_info.p_sprite->render(_p_theme_a->sprite_info.p_sprite);
}

static void _update(void* p_context) {
    galleryGamestate* p_gs = getGameState();

    if(bl_key_hit(KEY_RIGHT)) {
        if(p_gs->sound) {
            _p_audio->play_simple_noise(_p_audio);
        }
        _gui_selection = (_gui_selection + 1) % (GUI_SEL_MAX);
        move_cursor();
    } else if(bl_key_hit(KEY_LEFT)) {
        if(p_gs->sound) {
            _p_audio->play_simple_noise(_p_audio);
        }
        _gui_selection = _gui_selection - 1 < 0 ? GUI_SEL_MAX - 1 : _gui_selection - 1;
        move_cursor();
    } else if(bl_key_hit(KEY_B)) {
        bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->menu);
    } else if(bl_key_hit(KEY_A)) {
        switch(_gui_selection) {
            case GUI_SEL_SOUND:
                p_gs->sound = !p_gs->sound;
                if(p_gs->sound) {
                    _p_audio->play_simple_noise(_p_audio);
                    _p_audio->play(_p_audio);
                } else {
                    _p_audio->stop(_p_audio);
                }
                break;
            case GUI_SEL_THEME:
                p_gs->theme = (p_gs->theme + 1) % (GALLERY_THEME_MAX);
                update_theme_on_change(p_gs);
                break;
            case GUI_SEL_CURSOR:
                p_gs->cursor = (p_gs->cursor + 1) % (GALLERY_CURSOR_MAX);
                update_cursor_on_change(p_gs);
                break;
            default:
                break;
        }
    }

    if(p_gs->sound) {
        _p_sound_on->sprite_info.p_sprite->hidden = bl_false;
        _p_sound_off->sprite_info.p_sprite->hidden = bl_true;
    } else {
        _p_sound_on->sprite_info.p_sprite->hidden = bl_true;
        _p_sound_off->sprite_info.p_sprite->hidden = bl_false;
    }

}

static void _level_exit(void* p_context) {
    _p_bg_image->img_unload(_p_bg_image);
    _p_bg_image = BL_NULL;
    bl_audio_player_destroy(_p_audio);
}

const bl_LevelCallbacksInfo get_level_options_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _level_exit,
    };

    return _callbacks;
}
