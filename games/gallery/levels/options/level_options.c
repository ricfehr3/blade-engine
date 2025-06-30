/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include "bl_audio.h"
#include "bl_common.h"
#include "bl_gui.h"
#include "bl_image.h"
#include "bl_input.h"
#include "bl_sprite.h"
#include "bl_widget.h"

#include "level_options.h"
#include "gallery.h"

#include "sound_tropical.h"


/******************************************************************************
 *                                  MACROS                                    *
 ******************************************************************************/


/******************************************************************************
 *                                  ENUMS                                     *
 ******************************************************************************/

typedef enum {
    GUI_SEL_SOUND,
    GUI_SEL_THEME,
    GUI_SEL_CURSOR,
    GUI_SEL_MAX,
} _GuiSelection;


/******************************************************************************
 *                                 STRUCTS                                    *
 ******************************************************************************/


/******************************************************************************
 *                     STATIC FUNCTIONS DECLARATIONS                          *
 ******************************************************************************/

static void _init_cursor(void);
static void _init_theme(void);
static void _init_sound(void);
static void _init_cursor_option(void);
static void _gui_init(void);

static void _move_cursor(void);
static void _update_cursor_on_change(galleryGamestate* p_gs);
static void _update_theme_on_change(galleryGamestate* p_gs);
static void _update_sound_on_change(galleryGamestate* p_gs);
static void _on_confirm_selection(galleryGamestate* p_gs);

static void _level_init(void* p_context);
static void _level_update(void* p_context);
static void _level_exit(void* p_context);


/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/

static const bl_u32 _cursor_offset_x = BL_INT_TO_FIXED(34);

static bl_AudioPlayer* _p_audio = BL_NULL;
static bl_Image* _p_bg_image = BL_NULL;

static bl_GuiWidget* _p_theme;
static bl_GuiWidget* _p_sound_on;
static bl_GuiWidget* _p_sound;
static bl_GuiWidget* _p_cursor;
static bl_GuiWidget* _p_cursor_option;

static bl_bool _flipped_prev = bl_false;

static _GuiSelection _gui_selection = GUI_SEL_SOUND;


/******************************************************************************
 *                    STATIC FUNCTIONS IMPLEMENTATIONS                        *
 ******************************************************************************/

static void _init_cursor() {
    bl_GuiWidgetInitInfo cursor_info = {
        .pos = bl_vec2d_zero(),
        .has_sprite = bl_true,
        .image_type = BL_IMAGE_SELECT_CURSOR,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
    };

    _p_cursor = bl_widget_get(cursor_info);
}

static void _init_theme() {
    static const bl_u32 theme_image_x = BL_INT_TO_FIXED(200);
    static const bl_u32 theme_image_y = BL_INT_TO_FIXED(80);

    bl_GuiWidgetInitInfo theme_info = {
        .pos = bl_vec2d_create(theme_image_x, theme_image_y),
        .has_sprite = bl_true,
        .image_type = BL_IMAGE_THEME_A_ICON,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
    };

    _p_theme = bl_widget_get(theme_info);
}

static void _init_sound() {
    static const bl_u32 sound_image_x = BL_INT_TO_FIXED(100);
    static const bl_u32 sound_image_y = BL_INT_TO_FIXED(40);

    bl_GuiWidgetInitInfo sound_info = {
        .pos = bl_vec2d_create(sound_image_x, sound_image_y),
        .has_sprite = bl_true,
        .image_type = BL_IMAGE_SOUND_OFF,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
    };

    _p_sound = bl_widget_get(sound_info);
}

static void _init_cursor_option() {
    static const bl_u32 cursor_option_image_x = BL_INT_TO_FIXED(10);
    static const bl_u32 cursor_option_image_y = BL_INT_TO_FIXED(80);

    bl_GuiWidgetInitInfo cursor_option_info = {
        .pos = bl_vec2d_create(cursor_option_image_x, cursor_option_image_y),
        .has_sprite = bl_true,
        .image_type = BL_IMAGE_CURSOR_OPTION_ICON,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
    };

    _p_cursor_option = bl_widget_get(cursor_option_info);
}

static void _gui_init(void) {
    _init_cursor();
    _init_theme();
    _init_sound();
    _init_cursor_option();
}

static void _move_cursor(void) {
    _p_cursor->sprite_info.p_sprite->hidden = bl_true;

    bl_bool flipped = bl_false;

    switch(_gui_selection) {
        case GUI_SEL_SOUND:
            _p_cursor->pos.x = _p_sound->pos.x + _cursor_offset_x;
            _p_cursor->pos.y = _p_sound->pos.y;
            break;
        case GUI_SEL_THEME:
            _p_cursor->pos.x = _p_theme->pos.x - _cursor_offset_x;
            _p_cursor->pos.y = _p_theme->pos.y;
            flipped = bl_true;
            break;
        case GUI_SEL_CURSOR:
            _p_cursor->pos.x = _p_cursor_option->pos.x + _cursor_offset_x;
            _p_cursor->pos.y = _p_cursor_option->pos.y;
            break;
        default:
            break;
    }

    if(flipped ^ _p_cursor->sprite_info.p_sprite->h_flip) {
        bl_sprite_flip(_p_cursor->sprite_info.p_sprite);
    }
}

static void _update_cursor_on_change(galleryGamestate* p_gs) {
    // Hide here since it flashes when the new one is loaded
    // Unhide it at tick update
    _p_cursor->sprite_info.p_sprite->hidden = bl_true;

    bl_Sprite* p_sprite = _p_cursor->sprite_info.p_sprite;

    switch(p_gs->cursor) {
        case GALLERY_CURSOR_FINGER:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_SELECT_CURSOR);
            break;
        case GALLERY_CURSOR_FROG:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_SELECT_CURSOR_2);
            break;
        case GALLERY_CURSOR_FOOT:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_SELECT_CURSOR_3);
            break;
        default:
            break;
    }
}

static void _update_theme_on_change(galleryGamestate* p_gs) {
    // Hide here since it flashes when the new one is loaded
    // Unhide it at tick update
    _p_theme->sprite_info.p_sprite->hidden = bl_true;

    bl_Sprite* p_sprite = _p_theme->sprite_info.p_sprite;

    switch(p_gs->theme) {
        case GALLERY_THEME_A:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_THEME_A_ICON);
            break;
        case GALLERY_THEME_B:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_THEME_B_ICON);
            break;
        case GALLERY_THEME_C:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_THEME_C_ICON);
            break;
        default:
            break;
    }
}

static void _update_sound_on_change(galleryGamestate* p_gs) {
    _p_sound->sprite_info.p_sprite->hidden = bl_true;

    bl_Sprite* p_sprite = _p_sound->sprite_info.p_sprite;

    if(p_gs->sound) {
        bl_gba_sprite_change_image(p_sprite, BL_IMAGE_SOUND_ON);
    } else {
        bl_gba_sprite_change_image(p_sprite, BL_IMAGE_SOUND_OFF);
    }
}

static void _on_confirm_selection(galleryGamestate* p_gs) {
    switch(_gui_selection) {
        case GUI_SEL_SOUND:
            p_gs->sound = !p_gs->sound;

            _update_sound_on_change(p_gs);

            if(p_gs->sound) {
                _p_audio->play_simple_noise(_p_audio);
                _p_audio->play(_p_audio);
            } else {
                _p_audio->stop(_p_audio);
            }
            break;
        case GUI_SEL_THEME:
            p_gs->theme = (p_gs->theme + 1) % (GALLERY_THEME_MAX);
            _update_theme_on_change(p_gs);
            break;
        case GUI_SEL_CURSOR:
            p_gs->cursor = (p_gs->cursor + 1) % (GALLERY_CURSOR_MAX);
            _update_cursor_on_change(p_gs);
            break;
        default:
            break;
    }
}

static void _level_init(void* p_context) {
    _gui_selection = GUI_SEL_SOUND;
    _flipped_prev = bl_false;

    _p_bg_image = bl_image_create(BL_IMAGE_OPTIONS_SCREEN);
    _p_bg_image->img_load(_p_bg_image);

    _gui_init();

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

    _update_cursor_on_change(p_gs);
    _update_theme_on_change(p_gs);
    _update_sound_on_change(p_gs);
    _move_cursor();
}

static void _level_update(void* p_context) {
    galleryGamestate* p_gs = getGameState();

    _p_cursor->sprite_info.p_sprite->hidden = bl_false;
    _p_theme->sprite_info.p_sprite->hidden = bl_false;
    _p_sound->sprite_info.p_sprite->hidden = bl_false;

    if(bl_key_hit(KEY_RIGHT)) {
        if(p_gs->sound) {
            _p_audio->play_simple_noise(_p_audio);
        }
        _gui_selection = (_gui_selection + 1) % (GUI_SEL_MAX);
        _move_cursor();
    } else if(bl_key_hit(KEY_LEFT)) {
        if(p_gs->sound) {
            _p_audio->play_simple_noise(_p_audio);
        }
        _gui_selection = _gui_selection - 1 < 0 ? GUI_SEL_MAX - 1 : _gui_selection - 1;
        _move_cursor();
    } else if(bl_key_hit(KEY_B)) {
        bl_register_level_change_event(p_gs->menu);
    } else if(bl_key_hit(KEY_A)) {
        _on_confirm_selection(p_gs);
    }

}

static void _level_exit(void* p_context) {
    _p_bg_image->img_unload(_p_bg_image);
    _p_bg_image = BL_NULL;
    bl_audio_player_destroy(_p_audio);
}


/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

const bl_LevelCallbacksInfo get_level_options_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _level_init,
        .on_update_cb = _level_update,
        .on_exit_cb = _level_exit,
    };

    return _callbacks;
}
