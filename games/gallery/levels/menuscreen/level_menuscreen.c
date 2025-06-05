#include "level_menuscreen.h"

#include "bl_common.h"
#include "bl_entity.h"
#include "bl_math.h"
#include "button_generic.h"

#include "gallery.h"
#include "play_button.h"
#include "options_button.h"
#include "question_button.h"
#include "select_cursor.h"

#include "bl_input.h"

#include "tonc_memdef.h"

#include "sound_angel.h"

typedef enum {
    MENUS_SELECTION_PLAY,
    MENUS_SELECTION_OPTS,
    MENUS_SELECTION_QUESTION,
    MENUS_SELECTION_MAX,
} MENU_SELECTION;

static MENU_SELECTION _menu_selection = MENUS_SELECTION_PLAY;

static bl_Image* p_bg_image = BL_NULL;
static bl_AudioPlayer* _p_audio = BL_NULL;
static bl_bool _flipped_prev = bl_false;
static const bl_u32 _cursor_offset = 31;

static void _move_cursor(void);
static void _init(void* p_context);
static void _update(void* p_context);
static void _menu_exit(void* p_context);

static void _init(void* p_context) {
    _menu_selection = MENUS_SELECTION_PLAY;
    _flipped_prev = bl_false;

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

    bl_load_entity(get_play_button_entity());
    bl_load_entity(get_options_button_entity());
    bl_load_entity(get_question_button_entity());
    bl_load_entity(get_select_cursor_entity());

    _move_cursor();
}

static void _move_cursor(void) {
    GenericButtonInfo info;

    bl_bool flipped = bl_false;

    switch(_menu_selection) {
        case MENUS_SELECTION_PLAY:
            BL_ENTITY_CALL(get_play_button_entity(), PLAY_BUTTON_FPTR_BUTTON_INFO, &info);
            info.origin.x += BL_INT_TO_FIXED(_cursor_offset);
            break;
        case MENUS_SELECTION_OPTS:
            BL_ENTITY_CALL(get_options_button_entity(), OPTIONS_BUTTON_FPTR_BUTTON_INFO, &info);
            info.origin.x -= BL_INT_TO_FIXED(_cursor_offset);
            flipped = true;
            break;
        case MENUS_SELECTION_QUESTION:
            BL_ENTITY_CALL(get_question_button_entity(), QUESTION_BUTTON_FPTR_BUTTON_INFO, &info);
            info.origin.x -= BL_INT_TO_FIXED(_cursor_offset);
            flipped = true;
            break;
        default:
            break;
    }

    BL_ENTITY_CALL(get_select_cursor_entity(), SELECT_CURSOR_FPTR_COPY_INFO, &info);

    if(flipped != _flipped_prev) {
        BL_ENTITY_CALL(get_select_cursor_entity(), SELECT_CURSOR_FPTR_FLIP_SPRITE, &flipped);
    }

    _flipped_prev = flipped;
}

static void _update(void* p_context) {
    galleryGamestate* p_gs = getGameState();
    if(bl_key_hit(KEY_DOWN)) {
        if(p_gs->sound) {
            _p_audio->play_simple_noise(_p_audio);
        }
        _menu_selection = (_menu_selection + 1) % (MENUS_SELECTION_MAX);
        _move_cursor();
    } else if(bl_key_hit(KEY_UP)) {
        if(p_gs->sound) {
            _p_audio->play_simple_noise(_p_audio);
        }
        _menu_selection = _menu_selection - 1 < 0 ? MENUS_SELECTION_MAX - 1 : _menu_selection - 1;
        _move_cursor();
    } else if(bl_key_hit(KEY_A)) {
        switch(_menu_selection) {
            case MENUS_SELECTION_PLAY:
                BL_ENTITY_CALL(get_play_button_entity(), PLAY_BUTTON_FPTR_SELECT, BL_NULL);
                break;
            case MENUS_SELECTION_OPTS:
                BL_ENTITY_CALL(get_options_button_entity(), OPTIONS_BUTTON_FPTR_SELECT, BL_NULL);
                break;
            case MENUS_SELECTION_QUESTION:
                BL_ENTITY_CALL(get_question_button_entity(), QUESTION_BUTTON_FPTR_SELECT, BL_NULL);
                break;
            default:
                break;
        }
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
        .on_exit_cb = _menu_exit, // TODO: this also makes the screen blank from the image unload, need to add defferred "safe" or whatever loading and unloading
    };

    return _callbacks;
}
