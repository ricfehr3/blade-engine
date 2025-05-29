#ifndef _BUTTON_GENERIC_H_
#define _BUTTON_GENERIC_H_

#include "bl_common.h"
#include "bl_entity.h"
#include "bl_image.h"
#include "bl_math.h"
#include "bl_sprite.h"

BL_STRUCT ButtonMovementInfo {
    bl_fixed sine_angle;
    bl_u32 distance_px;
    bl_u32 speed;
} ButtonMovementInfo;

BL_STRUCT GenericButtonInfo {
    bl_Entity* p_entity;
    bl_Sprite* p_sprite;
    bl_Vec2D origin;
    bl_ImageType image_type;
    ButtonMovementInfo move_info;
    bl_FunctionPointer p_select_function;
} GenericButtonInfo;

// returns the sprite pointer from the image
GenericButtonInfo button_generic_init(bl_Entity* p_entity,
                                      bl_Vec2D origin,
                                      bl_ImageType image_type,
                                      bl_fixed speed,
                                      bl_u32 distance_px);
void button_generic_frame_update(GenericButtonInfo* p_info);
bl_FunctionPointer* button_generic_get_function_pointers(GenericButtonInfo* p_info);

#endif // _BUTTON_GENERIC_H_
