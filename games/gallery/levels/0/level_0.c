#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "level_0.h"

#include "gallery_image.h"

static void _init(void* context) {
    bl_load_entity(get_gallery_image_entity_callbacks());
}

const bl_LevelCallbacksInfo get_payton_level_0_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = BL_NULL,
        .on_exit_cb = BL_NULL,
    };

    return _callbacks;
}
