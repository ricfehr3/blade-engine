#include "bl_rigidbody.h"

#include "bl_entity.h"
#include "bl_math.h"

void bl_rigidbody_apply_force(bl_RigidBody* p_body, bl_Vec2D force) {
    if (p_body->mass > 0) {
        p_body->accel.x += bl_fixed_div(force.x, p_body->mass);
        p_body->accel.y += bl_fixed_div(force.y, p_body->mass);
    }
}

void bl_rigidbody_update(bl_RigidBody* p_body, bl_fixed dt) {
    // Update velocity
    p_body->vel.x += bl_fixed_mul(p_body->accel.x, dt);
    p_body->vel.y += bl_fixed_mul(p_body->accel.y, dt);

    // Update position
    p_body->p_entity->pos.x += bl_fixed_mul(p_body->vel.x, dt);
    p_body->p_entity->pos.y += bl_fixed_mul(p_body->vel.y, dt);

    // Reset acceleration (forces are applied per update step)
    p_body->accel = bl_vec2d_zero();
}
