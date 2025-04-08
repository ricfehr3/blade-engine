#include BL_PLATFORM_HEADER_FILE

#include "payton.h"

#include "level_0.h"

#include "play_button.h"
#include "options_button.h"
#include "question_button.h"

#include "bl_text.h"
#include "bl_image.h"

#include "freak.h"

static void _init(void* context) {
    static bl_Image* p_bg_image = BL_NULL;
    static bl_bool init_once = bl_false;

    if(!init_once) {
        //bl_text_init();
        //bl_printf("#{P:4,64}Payton Talbot Is Stinky");

        p_bg_image = bl_image_create(BL_IMAGE_FREAK);
        p_bg_image->img_load(p_bg_image);

        init_once = bl_true;
    }

    bl_load_entity(get_play_button_entity_callbacks());
    bl_load_entity(get_options_button_entity_callbacks());
    bl_load_entity(get_question_button_entity_callbacks());
}

const bl_LevelCallbacksInfo get_payton_level_0_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = BL_NULL,
        .on_exit_cb = BL_NULL,
    };

    return _callbacks;
}
