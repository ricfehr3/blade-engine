#include "bl_entity.h"
#include "tonc.h"

#ifndef BL_ENTITIES_FILE
#error "BL_ENTITY_LIST is not defined! If you don't know what that means you're probably doing something wrong!"
#endif

#include BL_ENTITIES_FILE

static bl_SpriteEntityCallbacks _sprite_entity_callbacks[BL_SPRITE_ENTITY_TYPES_MAX] = {
    #define X(x, name) \
        { .init_cb = name##_init_callback,                 \
          .frame_update_cb = name##_frame_update_callback, \
          .destroy_cb = name##_destroy_callback, },
        BL_ENTITY_LIST
    #undef X
    // SPRITE_ENTITY_EMPTY
    {
        .init_cb = NULL,
        .frame_update_cb = NULL,
        .destroy_cb = NULL,
    },
};

BL_STRUCT {
    u32 tile_index;
    u32 palette_bank_index;
    bool registered;
} bl_ObjectGraphicAttribute;

static OBJ_ATTR _obj_buffer[128] = {0};
static bl_SpriteEntity _sprite_entities[BL_SPRITE_ENTITY_TYPES_MAX] = {0};

static bl_ObjectGraphicAttribute _object_graphic_attr[BL_SPRITE_ENTITY_TYPES_MAX] = {0};

void init_sprite_entities_pool(void) {
    int i;
    oam_init(_obj_buffer, 128);

    for(i = 0; i < BL_SPRITE_ENTITY_TYPES_MAX; i++) {
        _sprite_entities[i].type = BL_SPRITE_ENTITY_EMPTY;
    }
}

void load_sprite_entity(bl_SpriteEntityType sprite_type, bl_Vec2D world_pos) {
    /*
    ObjectGraphicAttribute* p_attr = &_object_graphic_attr[sprite_type];
    if(!p_attr->registered) {
        _register_object_graphic_attribute(p_attr);
    }

    SpriteEntity* p_entity = &_sprite_entities[_entity_offset];

    p_entity->world_pos.x = world_pos.x;
    p_entity->world_pos.y = world_pos.y;
    p_entity->callbacks = _sprite_entity_callbacks[sprite_type];
    p_entity->destroyed = false;
    p_entity->visible = true;
    p_entity->type = sprite_type;
    p_entity->c_box = _sprite_collision_box_sizes[sprite_type];
    p_entity->callbacks.init_cb(
        p_entity,
        &_obj_buffer[_entity_offset],
        p_attr->tile_index,
        p_attr->palette_bank_index);

    _entity_offset++;
    */
}

void sprite_entities_frame_update(void) {
}
