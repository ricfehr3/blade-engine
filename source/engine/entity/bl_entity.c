#include "bl_entity.h"
#include "bl_math.h"
#include "bl_memory.h"
#include "bl_sprite.h"

static void _entity_set_all_values_zero(void);

static bl_Entity _entities[BL_MAX_ACTIVE_ENTITIES] = {0};
static bl_u32 _active_entity_offset = 0;

void bl_entities_init(void) {
    bl_unload_entities();
    _entity_set_all_values_zero();
}

void bl_unload_entities(void) {
    for(int i = 0; i < _active_entity_offset; i++) {
        bl_Entity* p_entity = &_entities[i];
        p_entity->vtable.destroy_cb(p_entity);
    }
    _active_entity_offset = 0;
}

bl_Entity* bl_load_entity(bl_EntityVTable entity_info) {
    if(_active_entity_offset == BL_MAX_ACTIVE_ENTITIES) return bl_false;
    bl_Entity* p_entity = &_entities[_active_entity_offset];
    p_entity->vtable = entity_info;
    p_entity->vtable.init_cb(p_entity);
    _active_entity_offset++;
    return p_entity;
}

void bl_entity_update(void) {
    for(int i = 0; i < _active_entity_offset; i++) {
        bl_Entity* p_entity = &_entities[i];
        p_entity->vtable.frame_update_cb(p_entity);
    }
}

bl_Entity* bl_get_entity_array(bl_u32* p_len) {
    *p_len = _active_entity_offset;
    return _entities;
}

static void _entity_set_all_values_zero(void) {
    BL_MEMSET(_entities, 0, sizeof(_entities));
    _active_entity_offset = 0;
}
