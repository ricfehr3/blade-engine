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
        bl_level_set(level);
    }
}

void bl_game_state_playing_update_cb(void* context) {
    static bl_Entity* valid_entities[BL_MAX_ACTIVE_ENTITIES] = {0};

    bl_u32 valid_entity_num = 0;
    bl_u32 entity_len;
    bl_Entity* p_entity_array;

    bl_entity_update();

    p_entity_array = bl_get_entity_array(&entity_len);

    for(bl_u32 i = 0; i < entity_len; i++) {
        if(p_entity_array[i].p_rigidbody) {
            bl_rigidbody_update(p_entity_array[i].p_rigidbody, BL_FIXED_SCALE_FACTOR/60);
            valid_entities[valid_entity_num++] = &p_entity_array[i];

            // TODO: I don't know if this should be what I want. The position shouldn't be
            // tied to the rigidbody, but the rigidbody shouldn't know about it's parent
            // entity. So... just doing this for now
            p_entity_array[i].pos = p_entity_array[i].p_rigidbody->p_entity->pos;
        }
    }

    bl_collider_update(valid_entities, valid_entity_num);
}

void bl_game_state_playing_exit_cb(void* context) {
}
