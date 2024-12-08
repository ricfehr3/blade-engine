#include "blade.h"

#include "bl_game_state.h"
#include "bl_event.h"

#include "aesthetic.h"

int main() {
    bl_init();

    bl_register_game_state_change_event(BL_GAME_STATE_STILL_IMAGE, NULL);

    bl_run();

    return 0;
}
