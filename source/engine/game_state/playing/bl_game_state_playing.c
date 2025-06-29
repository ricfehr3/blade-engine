#include "bl_game_state_playing.h"

#include "bl_collider.h"
#include "bl_entity.h"
#include "bl_level.h"
#include "bl_queue.h"
#include "bl_rigidbody.h"

// TODO: context never makes it here. youre not passing the context here yet
void bl_game_state_playing_entry_cb(void* context) {
    bl_u32 level = context == BL_NULL ? 0 : *(bl_u32*)context;

    if(bl_level_num_registered() > 0) {
        bl_register_level_change_event(level);
    }
}

void bl_game_state_playing_update_cb(void* context) {
    bl_u32 valid_entity_num = 0;
    bl_u32 entity_len;
    bl_Entity* p_entity_array;

    bl_entity_update();

    p_entity_array = bl_get_entity_array(&entity_len);

    bl_rigidbody_update(BL_FIXED_SCALE_FACTOR/60);

    bl_collider_update(p_entity_array, entity_len);

    bl_level_frame();
}

void bl_game_state_playing_exit_cb(void* context) {
}
