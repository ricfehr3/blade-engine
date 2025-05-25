#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "blade.h"

#include "bl_event.h"
#include "bl_game_state.h"
#include "bl_level.h"

#include "level_presenting.h"

int main() {
    bl_init();

    bl_level level_pres = bl_register_level_callback(get_payton_level_0_callbacks_info());
    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&level_pres);

    bl_run();

    return 0;
}
