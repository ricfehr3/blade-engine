#include "bl_entity.h"
#include "bl_math.h"
#include "bl_memory.h"
#include "bl_sprite.h"

static void _entity_set_all_values_zero(void);

static bl_Entity _entities[BL_MAX_ACTIVE_ENTITIES] = {0};
static bl_u32 _active_entity_offset = 0;

void bl_init_entities(void) {
    bl_unload_entities();
    _entity_set_all_values_zero();
}

void bl_unload_entities(void) {
    for(int i = 0; i < _active_entity_offset; i++) {
        bl_Entity* p_entity = &_entities[i];
        p_entity->info.destroy_cb(p_entity);
        bl_sprite_destroy(p_entity->p_sprite);
    }
    _active_entity_offset = 0;
}

bl_bool bl_load_entity(bl_EntityInfo entity_info) {
    if(_active_entity_offset == BL_MAX_ACTIVE_ENTITIES) return bl_false;
    bl_Entity* p_entity = &_entities[_active_entity_offset];
    p_entity->info = entity_info;
    p_entity->info.init_cb(p_entity);
    _active_entity_offset++;
    return bl_true;
}

static void _update_sprite_pos(bl_Entity* p_entity) {
    bl_Vec2D sprite_pos = bl_vec2d_add(p_entity->pos, p_entity->p_sprite->offset);
    p_entity->p_sprite->set_position(p_entity->p_sprite, bl_vec2d_fixed_to_int(sprite_pos));
}

void bl_entity_update(void) {
    for(int i = 0; i < _active_entity_offset; i++) {
        bl_Entity* p_entity = &_entities[i];
        p_entity->info.frame_update_cb(p_entity);
        if(p_entity->p_sprite) _update_sprite_pos(p_entity);
    }
}

bl_Entity* bl_get_entity_array(bl_u32* p_len) {
    *p_len = _active_entity_offset;
    return _entities;
}

void bl_entity_add_sprite(bl_Entity* p_entity, bl_Vec2D offset, bl_ImageType image_type) {
    if(!p_entity->p_sprite) {
        p_entity->p_sprite = bl_sprite_create(offset, image_type);
        p_entity->p_sprite->render(p_entity->p_sprite);
    }
}

static void _entity_set_all_values_zero(void) {
    BL_MEMSET(_entities, 0, sizeof(_entities));
    _active_entity_offset = 0;
}
