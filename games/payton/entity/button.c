#include "button.h"

#include "bl_common.h"
#include "bl_entity.h"
#include "bl_math.h"
#include "bl_sin_cos_lookup.h"
#include "bl_sprite.h"

#define PLAY_BUTTON_X BL_INT_TO_FIXED(10)
#define PLAY_BUTTON_Y BL_INT_TO_FIXED(20)

static bl_Sprite* p_sprite_button;

static void _button_init_callback(bl_Entity* p_entity);
static void _button_frame_update_callback(bl_Entity* p_entity);

static bl_u32 _angle = 0;

static void _button_init_callback(bl_Entity* p_entity) {
    p_entity->visible = bl_true;

    p_entity->pos = bl_vec2d_create(PLAY_BUTTON_X, PLAY_BUTTON_Y);

    p_sprite_button = bl_sprite_create(bl_vec2d_fixed_to_int(p_entity->pos), BL_IMAGE_PLAY_BUTTON);
    p_sprite_button->render(p_sprite_button);
}

static void _button_frame_update_callback(bl_Entity* p_entity) {
    p_entity->pos.y = bl_sin_lut(_angle++) >> 2;
    p_sprite_button->set_position(p_sprite_button, bl_vec2d_fixed_to_int(p_entity->pos));
}

static bl_EntityCallbackInfo _button_callback_info = {
    .init_cb = _button_init_callback,
    .frame_update_cb = _button_frame_update_callback,
    .destroy_cb = BL_NULL,
};

bl_EntityCallbackInfo get_button_entity_callbacks(void) {
    return _button_callback_info;
}
