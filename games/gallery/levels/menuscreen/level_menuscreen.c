/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include "bl_common.h"
#include "bl_entity.h"
#include "bl_gba_image.h"
#include "bl_gui.h"
#include "bl_input.h"
#include "bl_math.h"
#include "bl_sprite.h"
#include "bl_widget.h"

#include "level_menuscreen.h"
#include "gallery.h"

#include "sound_angel.h"


/******************************************************************************
 *                                  MACROS                                    *
 ******************************************************************************/


/******************************************************************************
 *                                  ENUMS                                     *
 ******************************************************************************/

typedef enum {
    MENUS_SEL_PLAY,
    MENUS_SEL_OPTS,
    MENUS_SEL_QUESTION,
    MENUS_SEL_MAX,
} _MenuSelection;


/******************************************************************************
 *                                 STRUCTS                                    *
 ******************************************************************************/


/******************************************************************************
 *                     STATIC FUNCTIONS DECLARATIONS                          *
 ******************************************************************************/

static _MenuSelection _menu_selection = MENUS_SEL_PLAY;

static void _init_play_button(void);
static void _init_options_button(void);
static void _init_question_button(void);
static void _init_cursor(void);
static void _gui_init(void);

static void _move_cursor(void);

static void _level_init(void* p_context);
static void _level_update(void* p_context);
static void _level_exit(void* p_context);


/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/

static const bl_u32 _cursor_offset = BL_INT_TO_FIXED(31);

static bl_AudioPlayer* _p_audio = BL_NULL;
static bl_Image* p_bg_image = BL_NULL;

static bl_GuiWidget* _p_play_button;
static bl_GuiWidget* _p_options_button;
static bl_GuiWidget* _p_question_button;
static bl_GuiWidget* _p_cursor;

static bl_bool _flipped_prev = bl_false;


/******************************************************************************
 *                    STATIC FUNCTIONS IMPLEMENTATIONS                        *
 ******************************************************************************/

static void _init_play_button() {
    static const bl_u32 play_button_x = BL_INT_TO_FIXED(10);
    static const bl_u32 play_button_y = BL_INT_TO_FIXED(15);
    static const bl_u32 play_button_distance_px = 5;
    static const bl_fixed play_button_speed = BL_INT_TO_FIXED(2);

    bl_GuiWidgetInitInfo info = {
        .pos = bl_vec2d_create(play_button_x, play_button_y),
        .has_sprite = bl_true,
        .image_type = BL_IMAGE_PLAY_BUTTON,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
        .animation_info = {
            .origin = bl_vec2d_create(play_button_x, play_button_y),
            .sine_angle = 0,
            .distance_px = play_button_distance_px,
            .speed = play_button_speed,
            .has_animation = bl_true,
        },
    };

    _p_play_button = bl_widget_get(info);
}

static void _init_options_button() {
    static const bl_u32 options_button_x = BL_INT_TO_FIXED(80);
    static const bl_u32 options_button_y = BL_INT_TO_FIXED(55);
    static const bl_u32 options_button_distance_px = 3;
    static const bl_fixed options_button_speed = BL_INT_TO_FIXED(3) / 2;

    bl_GuiWidgetInitInfo info = {
        .pos = bl_vec2d_create(options_button_x, options_button_y),
        .has_sprite = bl_true,
        .image_type = BL_IMAGE_OPTIONS_BUTTON,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
        .animation_info = {
            .origin = bl_vec2d_create(options_button_x, options_button_y),
            .sine_angle = 0,
            .distance_px = options_button_distance_px,
            .speed = options_button_speed,
            .has_animation = bl_true,
        },
    };

    _p_options_button = bl_widget_get(info);
}

static void _init_question_button() {
    static const bl_u32 question_button_x = BL_INT_TO_FIXED(35);
    static const bl_u32 question_button_y = BL_INT_TO_FIXED(100);
    static const bl_u32 question_button_distance_px = 10;
    static const bl_fixed question_button_speed = BL_INT_TO_FIXED(3);

    bl_GuiWidgetInitInfo info = {
        .pos = bl_vec2d_create(question_button_x, question_button_y),
        .has_sprite = bl_true,
        .image_type = BL_IMAGE_QUESTION_BUTTON,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
        .animation_info = {
            .origin = bl_vec2d_create(question_button_x, question_button_y),
            .sine_angle = 0,
            .distance_px = question_button_distance_px,
            .speed = question_button_speed,
            .has_animation = bl_true,
        },
    };

    _p_question_button = bl_widget_get(info);
}

static void _init_cursor() {
    galleryGamestate* p_gs = getGameState();

    bl_ImageType cursor_image = BL_IMAGE_SELECT_CURSOR;

    switch(p_gs->cursor) {
        case GALLERY_CURSOR_FINGER:
            cursor_image = BL_IMAGE_SELECT_CURSOR;
            break;
        case GALLERY_CURSOR_FROG:
            cursor_image = BL_IMAGE_SELECT_CURSOR_2;
            break;
        case GALLERY_CURSOR_FOOT:
            cursor_image = BL_IMAGE_SELECT_CURSOR_3;
            break;
        default:
            break;
    }

    bl_GuiWidgetInitInfo info = {
        .pos = bl_vec2d_zero(),
        .has_sprite = bl_true,
        .image_type = cursor_image,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
        .animation_info.has_animation = bl_false,
    };
    _p_cursor = bl_widget_get(info);
}

static void _gui_init(void) {
    _init_play_button();
    _init_options_button();
    _init_question_button();
    _init_cursor();
}

static void _move_cursor(void) {
    _p_cursor->sprite_info.p_sprite->hidden = bl_true;

    bl_bool flipped = bl_false;

    switch(_menu_selection) {
        case MENUS_SEL_PLAY:
            _p_cursor->animation_info = _p_play_button->animation_info;
            _p_cursor->animation_info.origin.x += _cursor_offset;
            break;
        case MENUS_SEL_OPTS:
            _p_cursor->animation_info = _p_options_button->animation_info;
            _p_cursor->animation_info.origin.x -= _cursor_offset;
            flipped = true;
            break;
        case MENUS_SEL_QUESTION:
            _p_cursor->animation_info = _p_question_button->animation_info;
            _p_cursor->animation_info.origin.x -= _cursor_offset;
            flipped = true;
            break;
        default:
            break;
    }

    if(flipped != _flipped_prev) {
        bl_sprite_flip(_p_cursor->sprite_info.p_sprite);
    }

    _flipped_prev = flipped;
}

static void _level_init(void* p_context) {
    _menu_selection = MENUS_SEL_PLAY;
    _flipped_prev = bl_false;

    _gui_init();

    galleryGamestate* p_gs = getGameState();
    if(p_gs->sound) {
        bl_AudioData audio_data = {
            .arr = audio_sound_angel_sample,
            .info.len = audio_sound_angel_sample_length,
        };

        _p_audio = bl_audio_player_create();
        _p_audio->init(_p_audio);
        _p_audio->set_song(_p_audio, audio_data);
        _p_audio->play(_p_audio);
    }

    switch(p_gs->theme) {
        case GALLERY_THEME_A:
            p_bg_image = bl_image_create(BL_IMAGE_THEME_A);
            break;
        case GALLERY_THEME_B:
            p_bg_image = bl_image_create(BL_IMAGE_THEME_B);
            break;
        case GALLERY_THEME_C:
            p_bg_image = bl_image_create(BL_IMAGE_THEME_C);
            break;
        default:
            break;
    }

    p_bg_image->img_load(p_bg_image);

    bl_load_entity(bl_gui_get_entity_info());

    _move_cursor();
}

static void _level_update(void* p_context) {
    galleryGamestate* p_gs = getGameState();

    _p_cursor->sprite_info.p_sprite->hidden = bl_false;

    if(bl_key_hit(KEY_DOWN)) {
        if(p_gs->sound) {
            _p_audio->play_simple_noise(_p_audio);
        }
        _menu_selection = (_menu_selection + 1) % (MENUS_SEL_MAX);
        _move_cursor();
    } else if(bl_key_hit(KEY_UP)) {
        if(p_gs->sound) {
            _p_audio->play_simple_noise(_p_audio);
        }
        _menu_selection = _menu_selection - 1 < 0 ? MENUS_SEL_MAX - 1 : _menu_selection - 1;
        _move_cursor();
    } else if(bl_key_hit(KEY_A)) {
        switch(_menu_selection) {
            case MENUS_SEL_PLAY:
                bl_register_level_change_event(p_gs->pres);
                break;
            case MENUS_SEL_OPTS:
                bl_register_level_change_event(p_gs->options);
                break;
            case MENUS_SEL_QUESTION:
                bl_register_level_change_event(p_gs->about);
                break;
            default:
                break;
        }
    }
}

static void _level_exit(void* p_context) {
    p_bg_image->img_unload(p_bg_image);
    p_bg_image = BL_NULL;
    bl_audio_player_destroy(_p_audio);
}


/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

const bl_LevelCallbacksInfo get_level_menuscreen_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _level_init,
        .on_update_cb = _level_update,
        .on_exit_cb = _level_exit,
    };

    return _callbacks;
}
