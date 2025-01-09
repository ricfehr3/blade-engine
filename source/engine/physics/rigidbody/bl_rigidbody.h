#ifndef _BL_RIGIDBODY_H_
#define _BL_RIGIDBODY_H_

#include "bl_common.h"

#include "bl_collider.h"
#include "bl_math.h"
#include "bl_queue.h"

BL_STRUCT bl_RigidBody {
    bl_Vec2D pos;
    bl_Vec2D vel;
    bl_Vec2D accel;
    bl_fixed mass;

    const bl_Collider* p_collider;
} bl_RigidBody;

static inline bl_RigidBody bl_rigidbody_default(const bl_Collider* p_collider) {
    bl_RigidBody body = {
        .pos = bl_vec2d_zero(),
        .vel = bl_vec2d_zero(),
        .accel = bl_vec2d_zero(),
        .mass = BL_INT_TO_FIXED(1),
        .p_collider = p_collider,
    };

    return body;
}

void bl_rigidbody_apply_force(bl_RigidBody* p_body, bl_Vec2D force);

void bl_rigidbody_update(bl_RigidBody* p_body, bl_fixed dt);

#endif // _BL_RIGIDBODY_H_
