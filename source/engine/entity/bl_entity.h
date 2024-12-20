#ifndef _BL_ENTITY_H_
#define _BL_ENTITY_H_

#include "bl_common.h"
#include "bl_math.h"
#include "bl_graphic.h"
#include "bl_sprite.h"

#define BL_MAX_ACTIVE_ENTITIES 32

#ifndef BL_ENTITY_LIST
#warning "BL_ENTITY_LIST is not defined! If you don't know what that means you're probably doing something wrong!"
#endif

typedef enum {
    #ifdef BL_ENTITY_LIST
    #define X(name, x) BL_ENTITY_##name ,
    BL_ENTITY_LIST
    #undef X
    #endif
    BL_ENTITY_EMPTY,
    BL_ENTITY_TYPES_MAX,
} bl_EntityType;

typedef struct bl_Entity bl_Entity;

typedef void (*bl_EntityCallback)(bl_Entity* sprite_entity);
typedef bl_EntityCallback bl_InitEntityCallback;
typedef bl_EntityCallback bl_FrameEntityCallback;
typedef bl_EntityCallback bl_DestroyEntityCallback;

BL_STRUCT {
    bl_InitEntityCallback init_cb;
    bl_FrameEntityCallback frame_update_cb;
    bl_DestroyEntityCallback destroy_cb;
} bl_EntityCallbacks;

BL_STRUCT bl_Entity {
    bl_EntityCallbacks callbacks;
    bl_EntityType type;

    bl_SpriteType sprite_type;

    bl_Vec2D screen_pos;
    bl_Vec2D world_pos;

    bl_bool visible;
} bl_Entity;

void bl_load_entity(bl_EntityType type);
void bl_entity_frame(void);

#endif /* _ENTITY_H_ */
