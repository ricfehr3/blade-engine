#include "bl_common.h"

#include "bl_rigidbody.h"
#include "bl_entity.h"
#include "bl_math.h"
#include "bl_pool.h"

#define BL_MAX_RIGIDBODIES 16

BL_DEFINE_POOL_TYPE(_gba_body, bl_RigidBody, BL_MAX_RIGIDBODIES);

void bl_rigidbody_apply_force(bl_RigidBody* p_body, bl_Vec2D force) {
    if (p_body->mass > 0) {
        p_body->accel.x += bl_fixed_div(force.x, p_body->mass);
        p_body->accel.y += bl_fixed_div(force.y, p_body->mass);
    }
}

bl_RigidBody* bl_rigidbody_create(bl_fixed mass, bl_Entity* p_entity) {
    bl_RigidBody* p_body = (bl_RigidBody*)bl_pool_get_free_entry(&_gba_body_pool);

    p_body->vel = bl_vec2d_zero();
    p_body->accel = bl_vec2d_zero();
    p_body->mass = mass;
    p_body->p_entity = p_entity;

    return p_body;
}

void bl_rigidbody_destroy(bl_RigidBody *p_body) {
    bl_pool_release_entry(&_gba_body_pool, p_body);
}

void bl_rigidbody_update(bl_fixed dt) {
    bl_PoolIterator it = bl_pool_iterator_init(&_gba_body_pool);
    void* p_entry;

    while((p_entry = bl_pool_iterator_next(&it))) {
        bl_RigidBody* p_body = (bl_RigidBody*)p_entry;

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

void bl_rigidbody_init(void) {
    bl_pool_init(&_gba_body_pool, BL_MAX_RIGIDBODIES);
}
