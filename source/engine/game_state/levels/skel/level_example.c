#include "level_example.h"

// functions
static void _init(void* context) {}
static void _update(void* context) {}
static void _exit(void* context) {}

const bl_LevelCallbacksInfo get_breakout_level_example_callbacks(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _exit,
    };

    return _callbacks;
}
