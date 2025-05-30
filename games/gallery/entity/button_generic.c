#include "button_generic.h"
#include "bl_image.h"
#include "bl_sin_cos_lookup.h"
#include "bl_sprite.h"

static bl_fixed _calculate_y_offset(ButtonMovementInfo* p_move_info);

static int fart = 0;

GenericButtonInfo button_generic_init(bl_Entity* p_entity,
                                      bl_Vec2D origin,
                                      bl_ImageType image_type,
                                      bl_fixed speed,
                                      bl_u32 distance_px) {
    GenericButtonInfo info;
    ButtonMovementInfo move_info;

    move_info.sine_angle = 0;
    move_info.speed = speed;
    move_info.distance_px = distance_px;

    info.p_entity = p_entity;
    info.origin = origin;
    info.image_type = image_type;
    info.move_info = move_info;

    info.p_entity->visible = bl_true;

    info.p_entity->pos = info.origin;

    info.p_sprite =
        bl_sprite_create(
            bl_vec2d_fixed_to_int(info.p_entity->pos),
            info.image_type);

    info.p_sprite->render(info.p_sprite);

    return info;
}

GenericButtonInfo button_generic_destroy(GenericButtonInfo info) {
    bl_sprite_destroy(info.p_sprite);
}

void button_generic_frame_update(GenericButtonInfo* p_info) {
    bl_fixed offset_y = _calculate_y_offset(&p_info->move_info);
    p_info->p_entity->pos.x = p_info->origin.x;
    p_info->p_entity->pos.y = p_info->origin.y + offset_y;

    p_info->p_sprite->set_position(p_info->p_sprite, bl_vec2d_fixed_to_int(p_info->p_entity->pos));
}

static bl_fixed _calculate_y_offset(ButtonMovementInfo* p_move_info) {
    return
        bl_sin_lut(BL_FIXED_TO_INT(p_move_info->speed * p_move_info->sine_angle++))
            * p_move_info->distance_px;
}
