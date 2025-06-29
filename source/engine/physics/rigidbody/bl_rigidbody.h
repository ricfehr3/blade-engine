#ifndef _BL_RIGIDBODY_H_
#define _BL_RIGIDBODY_H_

#include "bl_common.h"

#include "bl_collider.h"
//#include "bl_entity.h"
#include "bl_math.h"
#include "bl_queue.h"

typedef struct bl_Entity bl_Entity;

BL_STRUCT bl_RigidBody {
    bl_Vec2D vel;
    bl_Vec2D accel;
    bl_fixed mass;

    bl_Entity* p_entity;
} bl_RigidBody;

void bl_rigidbody_apply_force(bl_RigidBody* p_body, bl_Vec2D force);

bl_RigidBody* bl_rigidbody_create(bl_fixed mass, bl_Entity* p_entity);
void bl_rigidbody_destroy(bl_RigidBody* p_body);

void bl_rigidbody_update(bl_fixed dt);

void bl_rigidbody_init(void);

#endif // _BL_RIGIDBODY_H_
