#include "blade.h"
#include "bl_game_state.h"
#include "bl_entity.h"
#include "bl_event.h"
#include "bl_input.h"
#include "bl_sprite.h"
#include "bl_platform_interface.h"

void bl_init(void) {
    bl_init_entities();
    bl_init_events();
    bl_init_game_states();
    bl_sprite_init();
    bl_platform_init();
}

void bl_run(void) {
    while(bl_true) {
        bl_u32 entity_len;
        bl_Entity* p_entity_array;

        bl_poll_input();
        bl_dispatch_events();
        bl_sprite_run();
        bl_entity_frame();

        p_entity_array = bl_get_entity_array(&entity_len);
        bl_collision_frame(p_entity_array, entity_len);

        bl_user_game_update();
        bl_platform_frame_update();
        bl_run_state_update();
    }
}
