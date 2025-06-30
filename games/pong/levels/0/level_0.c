/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include BL_PLATFORM_HEADER_FILE

#include "bl_audio.h"
#include "bl_entity.h"
#include "bl_event.h"
#include "bl_game_state.h"
#include "bl_image.h"
#include "bl_text.h"

#include "level_0.h"
#include "pong.h"

#include "ball.h"
#include "enemy.h"
#include "hud.h"
#include "player.h"

#include "aesthetic.h"
#include "aesthetic_song.h"


/******************************************************************************
 *                                  MACROS                                    *
 ******************************************************************************/


/******************************************************************************
 *                                  ENUMS                                     *
 ******************************************************************************/


/******************************************************************************
 *                                 STRUCTS                                    *
 ******************************************************************************/


/******************************************************************************
 *                     STATIC FUNCTIONS DECLARATIONS                          *
 ******************************************************************************/

static void _level_init(void* context);
static void _level_update(void* context);
static void _level_exit(void* context);

static void _play_noise_event_handler(const bl_Event* p_event);
static void _game_over_event_handler(const bl_Event* p_event);


/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/

static bl_Image* _p_image = BL_NULL;
static bl_AudioPlayer* _p_audio = BL_NULL;

static bl_bool _init_once = bl_false;


/******************************************************************************
 *                    STATIC FUNCTIONS IMPLEMENTATIONS                        *
 ******************************************************************************/

static void _level_init(void* context) {
    if(!_init_once) {
        bl_text_init();
        bl_printf("#{P:4,64}First to 5 wins!");

        bl_AudioData audio_data = {
            .arr = aesthetic_song,
            .info.len = aesthetic_song_length,
        };

        _p_audio = bl_audio_player_create();
        _p_audio->init(_p_audio);
        _p_audio->set_song(_p_audio, audio_data);
        _p_audio->play(_p_audio);
        _init_once = bl_true;
    }

    _p_image = bl_image_create(BL_IMAGE_AESTHETIC);
    _p_image->img_load(_p_image);


    bl_register_event_handler(BL_EVENT_TYPE_PLAY_NOISE, _play_noise_event_handler);
    bl_register_event_handler(BL_EVENT_TYPE_GAME_OVER, _game_over_event_handler);

    bl_load_entity(get_player_entity_callbacks());
    bl_load_entity(get_ball_entity_callbacks());
    bl_load_entity(get_ball_entity_callbacks());
    bl_load_entity(get_ball_entity_callbacks());
    bl_load_entity(get_ball_entity_callbacks());
    bl_load_entity(get_hud_entity_callbacks());
    bl_load_entity(get_enemy_entity_callbacks());
}

static void _level_update(void* context) {}

static void _level_exit(void* context) {
    bl_image_destroy(_p_image);
}

static void _play_noise_event_handler(const bl_Event* p_event) {
    (void)p_event;
    _p_audio->play_simple_noise(_p_audio);
}

static void _game_over_event_handler(const bl_Event* p_event) {
    if(p_event->param1.boolean) {
        get_pong_game_state()->win = bl_true;
    } else {
        get_pong_game_state()->win = bl_false;
    }

    _init_once = bl_false;

    static bl_u32 level = 1;
    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&level);
}


/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

const bl_LevelCallbacksInfo get_pong_level_0_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _level_init,
        .on_update_cb = _level_update,
        .on_exit_cb = _level_exit,
    };

    return _callbacks;
}
