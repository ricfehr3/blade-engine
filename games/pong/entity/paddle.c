#include "paddle.h"

static void _do_handle_walls(bl_Entity* p_entity, bl_fixed x_pos) {
    p_entity->pos.x = x_pos;
    p_entity->p_rigidbody->vel.x = -bl_fixed_div(p_entity->p_rigidbody->vel.x, BL_INT_TO_FIXED(4));
    p_entity->p_rigidbody->accel.x = 0;
}

static void _check_and_apply_force(bl_Entity* p_entity, bl_fixed force_x) {
    bl_Vec2D force = { .x = 0, .y = 0 };
    if(force_x) {
        force.x = force_x;
        if(bl_sign(force_x) != bl_sign(p_entity->p_rigidbody->vel.x)) {
            force.x = bl_fixed_mul(force.x, BL_INT_TO_FIXED(2));
        }
    } else {
        force.x = -p_entity->p_rigidbody->vel.x;
    }
    bl_rigidbody_apply_force(p_entity->p_rigidbody, force);
}

void paddle_apply_move_force(bl_Entity* p_entity, bl_fixed force_x) {
    bl_s32 x_max = BL_INT_TO_FIXED(BL_SCREEN_WIDTH) - p_entity->p_collider->info.box.offset.x;

    if(p_entity->pos.x < 0) {
        _do_handle_walls(p_entity, 0);
    } else if(p_entity->pos.x >= x_max) {
        _do_handle_walls(p_entity, x_max);
    } else {
        _check_and_apply_force(p_entity, force_x);
    }
}
