#include BL_PLATFORM_HEADER_FILE

#include "breakout.h"

#include "level_1.h"

#include "bl_image.h"

#include "chris.h"

static void _init(void* context) {
    bl_Image* p_image = bl_image_create(BL_IMAGE_CHRIS);
    p_image->bg_load(p_image);
}

static void _update(void* context) {}

static void _exit(void* context) {
    //bl_Image* p_image = context;
    //p_image->bg_unload(p_image);
}

const bl_LevelCallbacksInfo get_breakout_level_1_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _exit,
    };

    return _callbacks;
}
