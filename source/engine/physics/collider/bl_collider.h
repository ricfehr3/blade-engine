#ifndef _BL_COLLISION_H_
#define _BL_COLLISION_H_

#include "bl_common.h"
#include "bl_math.h"
#include "bl_sprite.h"

typedef struct bl_Collider bl_Collider;
typedef struct bl_Entity bl_Entity;

typedef void (*bl_OnCollisionCallback)(bl_Collider* p_collider_me, bl_Collider* p_collider_other);

typedef enum {
    BL_COLLISION_SHAPE_BOX,
    BL_COLLISION_SHAPE_CIRCLE,
    BL_COLLISION_SHAPE_MAX,
} bl_CollisionShape;

BL_STRUCT {
    bl_Vec2D offset;
} bl_CollisionBoxInfo;

BL_STRUCT {
    bl_Vec2D origin;
    bl_fixed radius;
} bl_CollisionCircleInfo;

BL_STRUCT bl_Collider {
    union {
        bl_CollisionBoxInfo box;
        bl_CollisionCircleInfo circle;
    } info;

    bl_CollisionShape shape;

    bl_OnCollisionCallback on_collision_callback;

    // just an int here. The game should override this with it's own collision
    // type and just use this as an opaque type
    bl_u32 type;

    bl_Entity* p_entity;
} bl_Collider;

void bl_collision_init(void);

bl_Collider* bl_collider_create_box(bl_CollisionBoxInfo info,
                                    bl_OnCollisionCallback collision_callback,
                                    bl_u32 type,
                                    bl_Entity* p_entity);

bl_Collider* bl_collider_create_circle(bl_CollisionCircleInfo info,
                                       bl_OnCollisionCallback collision_callback,
                                       bl_u32 type,
                                       bl_Entity* p_entity);

void bl_collider_update(bl_Entity* p_entities, bl_u32 len);

void bl_collider_destroy(bl_Collider* p_collider);


#endif // _BL_COLLISION_H_
