#ifndef _PADDLE_H_
#define _PADDLE_H_

#include "bl_common.h"
#include "bl_collider.h"
#include "bl_entity.h"

#define PADDLE_MASS 100

void paddle_apply_move_force(bl_RigidBody* p_body, bl_fixed force_x);

static inline bl_CollisionBoxInfo paddle_get_collider_info(void) {
    bl_CollisionBoxInfo collision_info = {
        .offset = bl_vec2d_create(BL_INT_TO_FIXED(32), BL_INT_TO_FIXED(7)),
    };

    return collision_info;
}

#endif // _PADDLE_H_
