#include BL_PLATFORM_HEADER_FILE

#include "breakout.h"

#include "level_1.h"

#include "bl_image.h"

#include "chris.h"

static bl_Image* _p_image = BL_NULL;

static void _init(void* context) {
    _p_image = bl_image_create(BL_IMAGE_CHRIS);
    _p_image->bg_load(_p_image);
    tte_erase_screen();
    if(get_breakout_game_state()->win) {
        tte_printf("#{P:48,48}you win");
    } else {
        tte_printf("#{P:48,48}YOU LOSE!!! FUCK YOU");
    }
}

static void _update(void* context) {}

static void _exit(void* context) {
    _p_image->bg_unload(_p_image);
}

const bl_LevelCallbacksInfo get_breakout_level_1_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _exit,
    };

    return _callbacks;
}
