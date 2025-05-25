#include "level_menuscreen.h"

#include "gallery.h"

#include "play_button.h"
#include "options_button.h"
#include "question_button.h"

#include "bl_text.h"
#include "bl_image.h"
#include "bl_input.h"
#include "bl_game_state.h"

#include "freak.h"
#include "tonc_memdef.h"

static bl_Image* p_bg_image = BL_NULL;

static void _init(void* p_context) {
    static bl_bool init_once = bl_false;

    if(!init_once) {
        //bl_text_init();
        //bl_printf("#{P:4,64}Payton Talbot Is Stinky");

        p_bg_image = bl_image_create(BL_IMAGE_INTRO);
        p_bg_image->img_load(p_bg_image);

        init_once = bl_true;
    }

    bl_load_entity(get_play_button_entity_callbacks());
    bl_load_entity(get_options_button_entity_callbacks());
    bl_load_entity(get_question_button_entity_callbacks());
}

static void _update(void* p_context) {
    if(bl_key_hit(KEY_A)) {
        galleryGamestate* p_gs = getGameState();
        bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->pres);
    }
}

static void _menu_exit(void* p_context) {
    p_bg_image->img_unload(p_bg_image);
}

const bl_LevelCallbacksInfo get_level_menuscreen_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        //.on_exit_cb = BL_NULL,
        .on_exit_cb = _menu_exit, // TODO: this also makes the screen blank from the image unload, need to add defferred "safe" or whatever loading and unloading
    };

    return _callbacks;
}
