#include "bl_entity.h"
#include "tonc.h"

#ifndef BL_ENTITIES_FILE
#error "BL_ENTITY_LIST is not defined! If you don't know what that means you're probably doing something wrong!"
#endif

#include BL_ENTITIES_FILE

static bl_EntityCallbacks _sprite_entity_callbacks[BL_SPRITE_ENTITY_TYPES_MAX] = {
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
