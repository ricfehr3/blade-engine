#ifndef _PADDLE_H_
#define _PADDLE_H_

#include "bl_common.h"
#include "bl_collider.h"
#include "bl_entity.h"

#define PADDLE_MASS 100

void paddle_apply_move_force(bl_Entity* p_entity, bl_fixed force_x);

static inline bl_CollisionInfo paddle_get_collider(bl_u32 type) {
    bl_CollisionInfo collider = {
        .info.box.offset = {
            .x = BL_INT_TO_FIXED(32),
            .y = BL_INT_TO_FIXED(7)
        },
        .shape = BL_COLLISION_SHAPE_BOX,
        .on_collision_callback = BL_NULL,
        .type = type,
    };
    return collider;
}

#endif // _PADDLE_H_
