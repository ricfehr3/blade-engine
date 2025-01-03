#include "bl_game_state_playing.h"

#include "bl_collision.h"
#include "bl_entity.h"
#include "bl_level.h"

// TODO: context never makes it here. youre not passing the context here yet
void bl_game_state_playing_entry_cb(void* context) {
    bl_u32 level = context == BL_NULL ? 0 : *(bl_u32*)context;

    if(bl_level_num_registered() > 0) {
        bl_level_set(level);
    }
}

void bl_game_state_playing_update_cb(void* context) {
    bl_u32 entity_len;
    bl_Entity* p_entity_array;

    bl_entity_frame();

    p_entity_array = bl_get_entity_array(&entity_len);
    bl_collision_frame(p_entity_array, entity_len);
}

void bl_game_state_playing_exit_cb(void* context) {
}
