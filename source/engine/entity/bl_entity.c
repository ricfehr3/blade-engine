#include "bl_entity.h"
#include "bl_memory.h"

static void _entity_set_all_values_zero(void);

static bl_Entity _entities[BL_MAX_ACTIVE_ENTITIES] = {0};
static bl_u32 _active_entity_offset = 0;

void bl_init_entities(void) {
    bl_unload_entities();
    _entity_set_all_values_zero();
}

void bl_unload_entities(void) {
    for(int entity_itr = 0; entity_itr < _active_entity_offset; entity_itr++) {
        _entities[entity_itr].p_callback_info->destroy_cb(&_entities[entity_itr]);
    }
    _active_entity_offset = 0;
}

bl_bool bl_load_entity(bl_EntityCallbackInfoPtr p_entity_callback_info) {
    if(_active_entity_offset == BL_MAX_ACTIVE_ENTITIES) return bl_false;
    bl_Entity* p_entity = &_entities[_active_entity_offset];
    p_entity->p_callback_info = p_entity_callback_info;
    p_entity->p_callback_info->init_cb(p_entity);
    _active_entity_offset++;
    return bl_true;
}

void bl_entity_frame(void) {
    for(int entity_itr = 0; entity_itr < _active_entity_offset; entity_itr++) {
        _entities[entity_itr].p_callback_info->frame_update_cb(&_entities[entity_itr]);
    }
}

bl_Entity* bl_get_entity_array(bl_u32* p_len) {
    *p_len = _active_entity_offset;
    return _entities;
}

static void _entity_set_all_values_zero(void) {
    // FIXME bl memset should do the translations and we should always assume byte by byte
    BL_MEMSET(_entities, 0, sizeof(_entities) / 4);
    _active_entity_offset = 0;
}
