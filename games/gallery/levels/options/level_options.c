#include "bl_common.h"
#include "bl_gba_image.h"
#include "bl_image.h"
#include "bl_sprite.h"
#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_options.h"

#include "bl_audio.h"
#include "bl_input.h"
#include "bl_game_state.h"
#include "bl_widget.h"
#include "bl_gui.h"

#include "sound_tropical.h"

static bl_AudioPlayer* _p_audio = BL_NULL;
static bl_Image* _p_bg_image = BL_NULL;

static bl_u32 _counter = 0;
static const bl_u32 _scale = BL_INT_TO_FIXED(34);

static bl_GuiWidget* _p_theme;
static bl_GuiWidget* _p_sound_on;
static bl_GuiWidget* _p_sound;
static bl_GuiWidget* _p_cursor;
static bl_GuiWidget* _p_cursor_option;

static bl_bool _flipped_prev = bl_false;

static void move_cursor(void);

typedef enum {
    GUI_SEL_SOUND,
    GUI_SEL_THEME,
    GUI_SEL_CURSOR,
    GUI_SEL_MAX,
} _guiSelections;

static _guiSelections _gui_selection = GUI_SEL_SOUND;

#define CURSOR_OPTION_IMAGE_X          BL_INT_TO_FIXED(10)
#define CURSOR_OPTION_IMAGE_Y          BL_INT_TO_FIXED(80)

#define SOUND_IMAGE_X                  BL_INT_TO_FIXED(100)
#define SOUND_IMAGE_Y                  BL_INT_TO_FIXED(40)

#define THEME_IMAGE_X                  BL_INT_TO_FIXED(200)
#define THEME_IMAGE_Y                  BL_INT_TO_FIXED(80)

static void update_cursor_on_change(galleryGamestate* p_gs);
static void update_theme_on_change(galleryGamestate* p_gs);

static void _init_gui(void) {
    _gui_selection = GUI_SEL_SOUND;
    galleryGamestate* p_gs = getGameState();

    /*
     * BIG TODO:
     *
     * So here, your _p_theme stuff is using one button with multiple images, the good way
     * your sound and cursors are hogging sprite resoures by having one sprite per image
     * and you just hide them.
     *
     * It would be fixed if it wasn't for images jumping around when you load them for the
     * cursors. That's for later though, at this point
     *
     * You've mitigated a lot of this but you now need ensure the correct image type is loaded first.
     * since when you set it here, you later try to unload and reload shit and it messes with stuff.
     * You should be able to change it before it's initializied properly or whatever. brain tired: fix it
     * ps. you have to do the same in level_menuscreen.c:_init_cursor()
     */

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

    bl_GuiWidgetInitInfo cursor_info = {
        .pos = bl_vec2d_create(0, 0),
        .has_sprite = bl_true,
        //.image_type = cursor_image,
        .image_type = BL_IMAGE_SELECT_CURSOR,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
    };

    bl_ImageType theme_image = BL_IMAGE_THEME_A_ICON;

    switch(p_gs->theme) {
        case GALLERY_THEME_A:
            theme_image = BL_IMAGE_THEME_A_ICON;
            break;
        case GALLERY_THEME_B:
            theme_image = BL_IMAGE_THEME_B_ICON;
            break;
        case GALLERY_THEME_C:
            theme_image = BL_IMAGE_THEME_C_ICON;
            break;
        default:
            break;
    }

    bl_GuiWidgetInitInfo theme_info = {
        .pos = bl_vec2d_create(THEME_IMAGE_X, THEME_IMAGE_Y),
        .has_sprite = bl_true,
        .image_type = BL_IMAGE_THEME_A_ICON,
        //.image_type = theme_image,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
    };

    bl_ImageType sound_image = BL_IMAGE_SOUND_OFF;

    if(p_gs->sound) {
        sound_image = BL_IMAGE_SOUND_ON;
    }

    bl_GuiWidgetInitInfo sound_info = {
        .pos = bl_vec2d_create(SOUND_IMAGE_X, SOUND_IMAGE_Y),
        .has_sprite = bl_true,
        //.image_type = sound_image,
        .image_type = BL_IMAGE_SOUND_OFF,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
    };

    bl_GuiWidgetInitInfo cursor_option_info = {
        .pos = bl_vec2d_create(CURSOR_OPTION_IMAGE_X, CURSOR_OPTION_IMAGE_Y),
        .has_sprite = bl_true,
        .image_type = BL_IMAGE_CURSOR_OPTION_ICON,
        .p_text = BL_NULL,
        .on_update = BL_NULL,
        .on_select = BL_NULL,
    };

    _p_cursor = bl_widget_get(cursor_info);
    _p_theme = bl_widget_get(theme_info);
    _p_sound = bl_widget_get(sound_info);
    _p_cursor_option = bl_widget_get(cursor_option_info);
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

    //update_cursor_on_change(p_gs);
    //update_theme_on_change(p_gs);
    move_cursor();
}

static void move_cursor(void) {
    bl_bool flipped = bl_false;

    switch(_gui_selection) {
        case GUI_SEL_SOUND:
            _p_cursor->pos.x = _p_sound->pos.x + _scale;
            _p_cursor->pos.y = _p_sound->pos.y;
            break;
        case GUI_SEL_THEME:
            _p_cursor->pos.x = _p_theme->pos.x - _scale;
            _p_cursor->pos.y = _p_theme->pos.y;
            flipped = bl_true;
            break;
        case GUI_SEL_CURSOR:
            _p_cursor->pos.x = _p_cursor_option->pos.x + _scale;
            _p_cursor->pos.y = _p_cursor_option->pos.y;
            break;
        default:
            break;
    }

    if(flipped != _flipped_prev) {
        if(flipped ^ _p_cursor->sprite_info.p_sprite->h_flip) {
            bl_sprite_flip(_p_cursor->sprite_info.p_sprite);
        }
    }

    _flipped_prev = flipped;
}

static void update_cursor_on_change(galleryGamestate* p_gs) {
    // Hide here since it flashes when the new one is loaded
    // Unhide it at tick update
    _p_cursor->sprite_info.p_sprite->hidden = bl_true;

    bl_Sprite* p_sprite = _p_cursor->sprite_info.p_sprite;
    //bl_image_destroy(p_sprite->p_image);

    switch(p_gs->cursor) {
        case GALLERY_CURSOR_FINGER:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_SELECT_CURSOR);
            //p_sprite->p_image = bl_image_create(BL_IMAGE_SELECT_CURSOR);
            break;
        case GALLERY_CURSOR_FROG:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_SELECT_CURSOR_2);
            //p_sprite->p_image = bl_image_create(BL_IMAGE_SELECT_CURSOR_2);
            break;
        case GALLERY_CURSOR_FOOT:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_SELECT_CURSOR_3);
            //p_sprite->p_image = bl_image_create(BL_IMAGE_SELECT_CURSOR_3);
            break;
        default:
            break;
    }

    //p_sprite->render(p_sprite);
}

static void update_theme_on_change(galleryGamestate* p_gs) {
    // Hide here since it flashes when the new one is loaded
    // Unhide it at tick update
    _p_theme->sprite_info.p_sprite->hidden = bl_true;

    //bl_image_destroy(_p_theme->sprite_info.p_sprite->p_image);
    bl_Sprite* p_sprite = _p_theme->sprite_info.p_sprite;

    switch(p_gs->theme) {
        case GALLERY_THEME_A:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_THEME_A_ICON);
            //_p_theme->sprite_info.p_sprite->p_image = bl_image_create(BL_IMAGE_THEME_A_ICON);
            break;
        case GALLERY_THEME_B:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_THEME_B_ICON);
            //_p_theme->sprite_info.p_sprite->p_image = bl_image_create(BL_IMAGE_THEME_B_ICON);
            break;
        case GALLERY_THEME_C:
            bl_gba_sprite_change_image(p_sprite, BL_IMAGE_THEME_C_ICON);
            //_p_theme->sprite_info.p_sprite->p_image = bl_image_create(BL_IMAGE_THEME_C_ICON);
            break;
        default:
            break;
    }

    //_p_theme->sprite_info.p_sprite->render(_p_theme->sprite_info.p_sprite);
}

static void _update(void* p_context) {
    galleryGamestate* p_gs = getGameState();

    _p_cursor->sprite_info.p_sprite->hidden = bl_false;
    _p_theme->sprite_info.p_sprite->hidden = bl_false;
    _p_sound->sprite_info.p_sprite->hidden = bl_false;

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

                _p_sound->sprite_info.p_sprite->hidden = bl_true;
                bl_image_destroy(_p_sound->sprite_info.p_sprite->p_image);

                if(p_gs->sound) {
                    _p_sound->sprite_info.p_sprite->p_image = bl_image_create(BL_IMAGE_SOUND_ON);
                } else {
                    _p_sound->sprite_info.p_sprite->p_image = bl_image_create(BL_IMAGE_SOUND_OFF);
                }

                _p_sound->sprite_info.p_sprite->render(_p_sound->sprite_info.p_sprite);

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
