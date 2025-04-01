#include BL_PLATFORM_HEADER_FILE

#include "payton.h"

#include "level_0.h"

#include "button.h"

#include "bl_text.h"

static bl_bool _init_once = bl_false;

static void _init(void* context) {
    if(!_init_once) {
        bl_text_init();
        bl_printf("#{P:4,64}Payton Talbot Is Stinky");
    }

    bl_load_entity(get_button_entity_callbacks());
}

const bl_LevelCallbacksInfo get_payton_level_0_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = BL_NULL,
        .on_exit_cb = BL_NULL,
    };

    return _callbacks;
}
