#include "bl_level.h"

#include "bl_entity.h"
#include "bl_sprite.h"

// TODO make this a config in the pretend config file
#define BL_MAX_LEVELS 32

static bl_level _current_level;
static bl_level _registered_levels;
static bl_bool _initialized;

static bl_LevelCallbacksInfo _callbacks[BL_MAX_LEVELS] = {0};

void bl_register_level_callback(const bl_LevelCallbacksInfo callbacks) {
    _callbacks[_registered_levels++] = callbacks;
}

bl_level bl_level_get(void) {
    return _current_level;
}

void bl_level_set(bl_level level) {
    if(_initialized) {
        _callbacks[_current_level].on_exit_cb(BL_NULL);
    }

    // reset entities and sprites
    //bl_unload_entities();
    bl_init_entities();
    bl_sprite_init();
    bl_image_init();

    _current_level = level;

    _callbacks[_current_level].on_enter_cb(BL_NULL);

    _initialized = bl_true;
}

bl_u32 bl_level_num_registered(void) {
    return _registered_levels;
}

void bl_level_frame(void) {
    _callbacks[_current_level].on_update_cb(BL_NULL);
}
