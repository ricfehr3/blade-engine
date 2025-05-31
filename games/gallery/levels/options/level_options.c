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

//#include "sound_trance.h"

static bl_Image* _p_bg_image = BL_NULL;

static bl_u32 _counter = 0;
static const bl_u32 _scale = 34;

static bl_GuiWidget* _p_theme;
static bl_GuiWidget* _p_sound_on;
static bl_GuiWidget* _p_sound_off;
static bl_GuiWidget* _p_cursor;
static bl_GuiWidget* _p_cursor_2;
static bl_GuiWidget* _p_cursor_option;

static bl_bool _flipped_prev = bl_false;

typedef enum {
    GUI_SEL_SOUND,
    GUI_SEL_THEME,
    GUI_SEL_CURSOR,
    GUI_SEL_MAX,
} _guiSelections;

static _guiSelections _gui_selection = GUI_SEL_SOUND;

static void _init_gui(void) {
    _gui_selection = GUI_SEL_SOUND;
    galleryGamestate* p_gs = getGameState();
    bl_ImageType cursor_image;

    _p_theme = bl_button_get(
        bl_vec2d_create(200, 80),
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
        bl_vec2d_create(_p_sound_off->pos.x + _scale, 60),
        BL_IMAGE_SELECT_CURSOR,
        BL_NULL,
        BL_NULL);

    _p_cursor_2 = bl_button_get(
        bl_vec2d_create(_p_sound_off->pos.x + _scale, 60),
        BL_IMAGE_SELECT_CURSOR_2,
        BL_NULL,
        BL_NULL);

    _p_cursor_option = bl_button_get(
        bl_vec2d_create(15, 120),
        BL_IMAGE_CURSOR_OPTION_ICON,
        BL_NULL,
        BL_NULL);
}

static void _init(void* p_context) {
    _p_bg_image = bl_image_create(BL_IMAGE_OPTIONS_SCREEN);
    _p_bg_image->img_load(_p_bg_image);
    _init_gui();

    bl_load_entity(bl_gui_get_entity_info());
}

static void move_cursor(void) {
    bl_bool flipped = bl_false;

    switch(_gui_selection) {
        case GUI_SEL_SOUND:
            _p_cursor->pos.x = _p_sound_off->pos.x + _scale;
            _p_cursor->pos.y = _p_sound_off->pos.y;
            _p_cursor_2->pos.x = _p_sound_off->pos.x + _scale;
            _p_cursor_2->pos.y = _p_sound_off->pos.y;
            break;
        case GUI_SEL_THEME:
            _p_cursor->pos.x = _p_theme->pos.x - _scale;
            _p_cursor->pos.y = _p_theme->pos.y;
            _p_cursor_2->pos.x = _p_theme->pos.x - _scale;
            _p_cursor_2->pos.y = _p_theme->pos.y;
            flipped = bl_true;
            break;
        case GUI_SEL_CURSOR:
            _p_cursor->pos.x = _p_cursor_option->pos.x + _scale;
            _p_cursor->pos.y = _p_cursor_option->pos.y;
            _p_cursor_2->pos.x = _p_cursor_option->pos.x + _scale;
            _p_cursor_2->pos.y = _p_cursor_option->pos.y;
            break;
        default:
            break;
    }

    if(flipped != _flipped_prev) {
        if(flipped ^ _p_cursor->sprite_info.p_sprite->h_flip) {
            bl_sprite_flip(_p_cursor->sprite_info.p_sprite);
            bl_sprite_flip(_p_cursor_2->sprite_info.p_sprite);
        }
    }

    _flipped_prev = flipped;
}

static void _update(void* p_context) {
    galleryGamestate* p_gs = getGameState();

    if(bl_key_hit(KEY_DOWN)) {
        _gui_selection = (_gui_selection + 1) % (GUI_SEL_MAX);
        move_cursor();
    } else if(bl_key_hit(KEY_UP)) {
        _gui_selection = _gui_selection - 1 < 0 ? GUI_SEL_MAX - 1 : _gui_selection - 1;
        move_cursor();
    } else if(bl_key_hit(KEY_B)) {
        bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->menu);
    } else if(bl_key_hit(KEY_A)) {
        switch(_gui_selection) {
            case GUI_SEL_SOUND:
                p_gs->sound = !p_gs->sound;
                break;
            case GUI_SEL_THEME:
                break;
            case GUI_SEL_CURSOR:
                if(p_gs->cursor == GALLERY_CURSOR_FINGER) {
                    p_gs->cursor = GALLERY_CURSOR_SIGN;
                } else {
                    p_gs->cursor = GALLERY_CURSOR_FINGER;
                }
                //p_gs->cursor = (p_gs->cursor + 1) % (GALLERY_CURSOR_MAX);
                //p_gs->cursor = p_gs->cursor - 1 < 0 ? GALLERY_CURSOR_MAX - 1 : p_gs->cursor - 1;
                break;
            default:
                break;
        }
    }

    if(p_gs->sound) {
        _p_sound_on->sprite_info.p_sprite->hidden = bl_true;
        _p_sound_off->sprite_info.p_sprite->hidden = bl_false;
    } else {
        _p_sound_on->sprite_info.p_sprite->hidden = bl_false;
        _p_sound_off->sprite_info.p_sprite->hidden = bl_true;
    }

    switch(p_gs->cursor) {
        case GALLERY_CURSOR_FINGER:
            _p_cursor->sprite_info.p_sprite->hidden = bl_false;
            _p_cursor_2->sprite_info.p_sprite->hidden = bl_true;
            break;
        case GALLERY_CURSOR_SIGN:
            _p_cursor->sprite_info.p_sprite->hidden = bl_true;
            _p_cursor_2->sprite_info.p_sprite->hidden = bl_false;
            break;
        default:
            break;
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
