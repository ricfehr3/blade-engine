#include "bl_entity.h"
#include "tonc.h"

#ifndef BL_ENTITIES_FILE
#error "BL_ENTITIES_FILE is not defined! If you don't know what that means you're probably doing something wrong!"
#endif

//#include BL_ENTITIES_FILE
// TODO, let player initialize itself, register to a list of active ones so callback and stuff can be going.

static bl_Entity* _entities[BL_MAX_ACTIVE_ENTITIES] = {0};
static u32 _active_entity_offset = 0;

static bl_Entity _get_default_entity() {
    bl_Entity entity = {
        .p_callback_info = BL_NULL,
        .type = BL_ENTITY_EMPTY,
        .sprite_type = BL_SPRITE_EMPTY,
        .screen_pos = {.x = 0, .y = 0},
        .world_pos = {.x = 0, .y = 0},
        .visible = bl_false,
    };
    return entity;
}

void bl_load_entity(bl_EntityCallbackInfo* p_entity_callback_info) {
    bl_Entity* p_entity = _entities[_active_entity_offset];
    p_entity->p_callback_info = p_entity_callback_info;
    p_entity->p_callback_info->init_cb(p_entity);
    _active_entity_offset++;
}

void bl_entity_frame(void) {
    for(int entity_itr = 0; entity_itr < _active_entity_offset; entity_itr++) {
        _entities[entity_itr]->p_callback_info->frame_update_cb(_entities[entity_itr]);
    }
}
