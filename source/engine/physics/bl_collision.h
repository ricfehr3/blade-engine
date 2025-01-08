#ifndef _BL_COLLISION_H_
#define _BL_COLLISION_H_

#include "bl_common.h"
#include "bl_math.h"

typedef struct bl_CollisionInfo bl_CollisionInfo;
typedef struct bl_Entity bl_Entity;

typedef void (*bl_OnCollisionCallback)(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

typedef enum {
    BL_COLLISION_TYPE_SQUARE,
    BL_COLLISION_TYPE_CIRCLE,
    BL_COLLISION_TYPE_MAX,
} bl_CollisionType;

BL_STRUCT {
    bl_Vec2D origin;
    bl_Vec2D offset;
} bl_CollisionBoxInfo;

BL_STRUCT {
    bl_Vec2D origin;
    bl_Vec2D offset;
} bl_CollisionCircleInfo;

BL_STRUCT bl_CollisionInfo {
    bl_Vec2D collision_boundry_offset;
    bl_OnCollisionCallback on_collision_callback;

    // just an int here. The game should override this with it's own collision
    // type and just use this as an opaque type
    bl_u32 type;
} bl_CollisionInfo;

void bl_collision_init(void);
void bl_collision_frame(bl_Entity* p_entities, bl_u32 len);


#endif // _BL_COLLISION_H_
