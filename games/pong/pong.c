#include BL_PLATFORM_HEADER_FILE

#include "bl_custom_events.h"

#include "pong.h"

#include "blade.h"

#include "bl_event.h"
#include "bl_game_state.h"
#include "bl_level.h"

#include "level_play.h"
#include "level_gameover.h"

static PongGameState _game_state = {0};

PongGameState* get_pong_game_state(void) {
    return &_game_state;
}

int main() {
    bl_init();

    bl_level level = 0;
    _game_state.lvl_play = bl_register_level_callback(get_pong_level_play_callbacks_info());
    _game_state.lvl_gameover = bl_register_level_callback(get_pong_level_gameover_callbacks_info());
    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&level);

    bl_run();

    return 0;
}
