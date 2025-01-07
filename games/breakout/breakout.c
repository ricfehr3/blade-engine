#include BL_PLATFORM_HEADER_FILE

#include "bl_custom_events.h"

#include "breakout.h"

#include "blade.h"

#include "bl_event.h"
#include "bl_game_state.h"
#include "bl_level.h"

#include "level_0.h"
#include "level_1.h"

static BreakoutGameState _game_state = {0};

BreakoutGameState* get_breakout_game_state(void) {
    return &_game_state;
}

int main() {
    bl_init();

    bl_level level = 0;
    bl_register_level_callback(get_breakout_level_0_callbacks_info());
    bl_register_level_callback(get_breakout_level_1_callbacks_info());
    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&level);

    bl_run();

    return 0;
}
