#include "blade.h"
#include "bl_game_state.h"
#include "bl_event.h"
#include "bl_input.h"
#include "bl_platform_interface.h"

void bl_init(void) {
    bl_init_game_states();

    bl_platform_init();
}

void bl_run(void) {
    while(true) {
        //bl_poll_input();
        bl_dispatch_events();
        bl_platform_frame_update();
        //bl_run_state_update();
    }
}
