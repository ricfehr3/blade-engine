#include "bl_game_state_still_image.h"
#include "bl_image.h"

void bl_game_state_still_image_entry_cb(void* context) {
    bl_image_load(context);
}

void bl_game_state_still_image_update_cb(void* context) {
}

void bl_game_state_still_image_exit_cb(void* context) {
}
