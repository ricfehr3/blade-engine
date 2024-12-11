#include "bl_entity.h"
#include "tonc.h"

#ifndef BL_ENTITIES_FILE
#error "BL_ENTITY_LIST is not defined! If you don't know what that means you're probably doing something wrong!"
#endif

#include BL_ENTITIES_FILE
// TODO, let player initialize itself, register to a list of active ones so callback and stuff can be going.

static bl_EntityCallbacks _entity_callbacks[BL_ENTITY_TYPES_MAX] = {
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

static bl_Entity _entities[MAX_ACTIVE_ENTITIES] = {0};
static u32 _active_entity_offset = 0;

void bl_load_entity(bl_EntityType type) {
    _entities[_active_entity_offset].callbacks = _entity_callbacks[type];
    _entities[_active_entity_offset].callbacks.frame_update_cb(&_entities[_active_entity_offset]);
    _active_entity_offset++;
}

void bl_entity_frame(void) {
    for(int entity_itr = 0; entity_itr < _active_entity_offset; entity_itr++) {
        //j_entities[entity_itr].callbacks.frame_update_cb(&_entities[entity_itr]);
        _entities[entity_itr].callbacks.frame_update_cb(&_entities[entity_itr]);
    }
}
