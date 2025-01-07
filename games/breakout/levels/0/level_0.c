#include BL_PLATFORM_HEADER_FILE

#include "breakout.h"

#include "level_0.h"

#include "bl_audio.h"
#include "bl_entity.h"
#include "bl_event.h"
#include "bl_game_state.h"
#include "bl_image.h"
#include "bl_text.h"


#include "entity/player.h"
#include "entity/ball.h"
#include "entity/enemy.h"
#include "entity/hud.h"

#include "aesthetic.h"
#include "aesthetic_song.h"

static bl_Image* _p_image = BL_NULL;
static bl_AudioPlayer* _p_audio = BL_NULL;

static bl_bool _audio_init = bl_false;
static bl_bool _text_init = bl_false;

static void _play_noise_event_handler(const bl_Event* p_event);
static void _game_over_event_handler(const bl_Event* p_event);

static void _init(void* context) {
    if(!_text_init) {
        bl_text_init();
        bl_printf("#{P:4,64}First to 5 wins!");
        _text_init = bl_true;
    }

    _p_image = bl_image_create(BL_IMAGE_AESTHETIC);
    _p_image->bg_load(_p_image);

    bl_register_event_handler(BL_EVENT_TYPE_PLAY_NOISE, _play_noise_event_handler);
    bl_register_event_handler(BL_EVENT_TYPE_GAME_OVER, _game_over_event_handler);

    bl_load_entity(get_player_entity_callbacks());
    bl_load_entity(get_ball_entity_callbacks());
    bl_load_entity(get_hud_entity_callbacks());
    bl_load_entity(get_enemy_entity_callbacks());

    bl_AudioData audio_data = {
        .arr = aesthetic_song,
        .len = aesthetic_song_length,
    };

    if(!_audio_init) {
        _p_audio = bl_audio_player_create();
        _p_audio->init(_p_audio);
        _p_audio->set_song(_p_audio, audio_data);
        _p_audio->play(_p_audio);
        _audio_init = bl_true;
    }

}

static void _update(void* context) {}

static void _exit(void* context) {
    _p_image->bg_unload(_p_image);
}

static void _play_noise_event_handler(const bl_Event* p_event) {
    (void)p_event;
    _p_audio->play_simple_noise(_p_audio);
}

static void _game_over_event_handler(const bl_Event* p_event) {
    if(p_event->param1.boolean) {
        get_breakout_game_state()->win = true;
    }
    _text_init = bl_false;
    static bl_u32 level = 1;
    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&level);
}

const bl_LevelCallbacksInfo get_breakout_level_0_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _exit,
    };

    return _callbacks;
}
