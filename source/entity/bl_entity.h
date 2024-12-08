#ifndef _BL_ENTITY_H_
#define _BL_ENTITY_H_

#include "bl_common.h"
#include "bl_math.h"
#include "bl_graphic.h"

#ifndef BL_ENTITY_LIST
#warning "BL_ENTITY_LIST is not defined! If you don't know what that means you're probably doing something wrong!"
#endif

typedef enum {
    #ifdef BL_ENTITY_LIST
    #define X(name, x) BL_SPRITE_ENTITY_##name ,
    BL_ENTITY_LIST
    #undef X
    #endif
    BL_SPRITE_ENTITY_EMPTY,
    BL_SPRITE_ENTITY_TYPES_MAX,
} bl_SpriteEntityType;

typedef struct bl_SpriteEntity bl_SpriteEntity;

typedef void (*InitCallback)(bl_SpriteEntity* sprite_entity, bl_SpriteAttributes sprite_attributes);
typedef void (*FrameCallback)(bl_SpriteEntity* sprite_entity);
typedef void (*DestroyCallback)(bl_SpriteEntity* sprite_entity);

BL_STRUCT {
    InitCallback init_cb;
    FrameCallback frame_update_cb;
    DestroyCallback destroy_cb;
} bl_SpriteEntityCallbacks;

BL_STRUCT bl_SpriteEntity {
    bl_SpriteEntityCallbacks callbacks;
    bl_SpriteEntityType type;

    bl_SpriteAttributes sprite;

    bl_Vec2D screen_pos;
    bl_Vec2D world_pos;

    bl_bool visible;
} bl_SpriteEntity;

void init_sprite_entities_pool(void);
void load_sprite_entity(bl_SpriteEntityType sprite_type, bl_Vec2D world_pos);
void sprite_entities_frame_update(void);

#endif /* _ENTITY_H_ */
