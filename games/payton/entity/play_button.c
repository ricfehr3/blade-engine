#include "play_button.h"
#include "button_generic.h"

#define PLAY_BUTTON_X BL_INT_TO_FIXED(10)
#define PLAY_BUTTON_Y BL_INT_TO_FIXED(20)

static GenericButtonInfo button_info;

static void _play_button_init_callback(bl_Entity* p_entity);
static void _play_button_frame_update_callback(bl_Entity* p_entity);

static void _play_button_init_callback(bl_Entity* p_entity) {
    bl_Vec2D button_origin = bl_vec2d_create(PLAY_BUTTON_X, PLAY_BUTTON_Y);
    button_info = button_generic_init(p_entity, button_origin, BL_IMAGE_PLAY_BUTTON);
}

static void _play_button_frame_update_callback(bl_Entity* p_entity) {
    button_generic_frame_update(&button_info);
}

static bl_EntityCallbackInfo _play_button_callback_info = {
    .init_cb = _play_button_init_callback,
    .frame_update_cb = _play_button_frame_update_callback,
    .destroy_cb = BL_NULL,
};

bl_EntityCallbackInfo get_play_button_entity_callbacks(void) {
    return _play_button_callback_info;
}
