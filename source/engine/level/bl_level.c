#include "bl_level.h"

#include "bl_entity.h"
#include "bl_event.h"
#include "bl_gba_sprite.h"
#include "bl_sprite.h"

// TODO make this a config in the pretend config file
#define BL_MAX_LEVELS 32

static bl_level _current_level;
static bl_level _registered_levels;
static bl_bool _initialized = bl_false;

static bl_LevelCallbacksInfo _callbacks[BL_MAX_LEVELS] = {0};

static void _change_level_event_handler(const bl_Event* event);

bl_level bl_register_level_callback(const bl_LevelCallbacksInfo callbacks) {
    bl_level ret = _registered_levels;
    _callbacks[_registered_levels++] = callbacks;
    return ret;
}

bl_level bl_current_level_get(void) {
    return _current_level;
}

void bl_register_level_change_event(bl_level level) {
    bl_Event change_level_event;
    change_level_event.type = BL_EVENT_TYPE_CHANGE_LEVEL;
    change_level_event.param1.integer = level;

    bl_push_event(change_level_event);
}

bl_u32 bl_level_num_registered(void) {
    return _registered_levels;
}

void bl_level_init(void) {
    bl_register_event_handler(BL_EVENT_TYPE_CHANGE_LEVEL, _change_level_event_handler);
}

void bl_level_frame(void) {
    if(_callbacks[_current_level].on_update_cb) {
        _callbacks[_current_level].on_update_cb(BL_NULL);
    }
}

static void _change_level_event_handler(const bl_Event* p_event) {
    if(_initialized) {
        _callbacks[_current_level].on_exit_cb(BL_NULL);
    }

    // reset entities and sprites
    bl_unload_entities();
    bl_entities_init();
    bl_sprite_init();
    bl_image_init();
    bl_collider_init();
    bl_rigidbody_init();

    _current_level = p_event->param1.integer;

    _callbacks[_current_level].on_enter_cb(BL_NULL);

    _initialized = bl_true;
}
