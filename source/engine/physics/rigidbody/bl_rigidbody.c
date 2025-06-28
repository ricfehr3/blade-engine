#include "bl_rigidbody.h"

#include "bl_common.h"
#include "bl_entity.h"
#include "bl_math.h"

#define BL_MAX_RIGIDBODIES 16
bl_u32 _body_use_flag = 0;
bl_RigidBody _body[BL_MAX_RIGIDBODIES] = {0};

static inline bl_s32 get_free_offset(bl_u32 flag) {
    bl_u32 i = 0;

    do {
        if(!bl_get_bit(flag, i)) return i;
    } while(++i < BL_MAX_RIGIDBODIES);

    return -1;
}

void bl_rigidbody_apply_force(bl_RigidBody* p_body, bl_Vec2D force) {
    if (p_body->mass > 0) {
        p_body->accel.x += bl_fixed_div(force.x, p_body->mass);
        p_body->accel.y += bl_fixed_div(force.y, p_body->mass);
    }
}

bl_RigidBody* bl_rigidbody_create(bl_fixed mass, bl_Entity* p_entity) {
    bl_u32 offset = get_free_offset(_body_use_flag);
    _body_use_flag = bl_set_bit(_body_use_flag, offset);

    bl_RigidBody* p_body =  &_body[offset];

    p_body->vel = bl_vec2d_zero();
    p_body->accel = bl_vec2d_zero();
    p_body->mass = mass;
    p_body->p_entity = p_entity;

    return p_body;
}

void bl_rigidbody_destroy(bl_RigidBody *p_body) {
    for(bl_u32 i = 0; i < BL_MAX_RIGIDBODIES; i++) {
        bl_RigidBody* p_b =  &_body[get_free_offset(_body_use_flag)];
        if(p_b == p_body) {
            _body_use_flag = bl_clear_bit(_body_use_flag, i);
            return;
        }
    }
}

void bl_rigidbody_update(bl_fixed dt) {
    for(bl_u32 i = 0; i < BL_MAX_RIGIDBODIES; i++) {
        if(!bl_get_bit(_body_use_flag, i)) continue;

        bl_RigidBody* p_body = &_body[i];

        // Update velocity
        p_body->vel.x += bl_fixed_mul(p_body->accel.x, dt);
        p_body->vel.y += bl_fixed_mul(p_body->accel.y, dt);

        // Update position
        p_body->p_entity->pos.x += bl_fixed_mul(p_body->vel.x, dt);
        p_body->p_entity->pos.y += bl_fixed_mul(p_body->vel.y, dt);

        // Reset acceleration (forces are applied per update step)
        p_body->accel = bl_vec2d_zero();
    }
}
