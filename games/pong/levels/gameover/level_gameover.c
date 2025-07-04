#include BL_PLATFORM_HEADER_FILE

#include "pong.h"

#include "level_gameover.h"

#include "bl_game_state.h"
#include "bl_image.h"
#include "bl_timer.h"
#include "bl_text.h"

#include "chris.h"

static bl_Image* _p_image = BL_NULL;
static bl_FrameTimer* _p_timer = BL_NULL;

static void _timer_callback(void* p_context) {
    (void)p_context;

    static bl_u32 level = 0;
    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&level);
}

static void _init(void* context) {
    _p_image = bl_image_create(BL_IMAGE_CHRIS);
    _p_image->img_load(_p_image);
    bl_erase_screen();
    if(get_pong_game_state()->win) {
        bl_printf("#{P:48,48}you win");
    } else {
        bl_printf("#{P:48,48}YOU LOSE!!! FUCK YOU");
    }

    _p_timer = bl_frame_timer_get(60*3, _timer_callback, BL_NULL);
    bl_frame_timer_start(_p_timer);
}

static void _update(void* context) {}

static void _level_exit(void* context) {
    _p_image->img_unload(_p_image);
    tte_erase_screen();
}

const bl_LevelCallbacksInfo get_pong_level_gameover_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _level_exit,
    };

    return _callbacks;
}
