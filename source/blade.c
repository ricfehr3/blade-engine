#include "blade.h"
#include "bl_game_state.h"
#include "bl_entity.h"
#include "bl_event.h"
#include "bl_input.h"
#include "bl_level.h"
#include "bl_random.h"
#include "bl_sprite.h"
#include "bl_timer.h"
#include "bl_platform_interface.h"
#include "engine/physics/collider/bl_collider.h"
#include "engine/physics/rigidbody/bl_rigidbody.h"

void bl_init(void) {
    bl_init_entities();
    bl_init_events();
    bl_level_init();
    bl_init_game_states();
    bl_sprite_init();
    bl_frame_timers_init();
    bl_platform_init();
    bl_random_init();
    bl_collider_init();
    bl_rigidbody_init();
}

void bl_run(void) {
    while(bl_true) {
        bl_poll_input();
        bl_dispatch_events();
        bl_sprite_run();
        bl_frame_timers_update();

        bl_platform_frame_update();
        bl_run_state_update();
    }
}
