/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include BL_PLATFORM_HEADER_FILE

#include "gallery.h"

#include "blade.h"

#include "bl_event.h"
#include "bl_game_state.h"
#include "bl_level.h"

#include "level_about.h"
#include "level_intro.h"
#include "level_options.h"
#include "level_menuscreen.h"
#include "level_presenting.h"


/******************************************************************************
 *                                  MACROS                                    *
 ******************************************************************************/


/******************************************************************************
 *                                  ENUMS                                     *
 ******************************************************************************/


/******************************************************************************
 *                                 STRUCTS                                    *
 ******************************************************************************/


/******************************************************************************
 *                     STATIC FUNCTIONS DECLARATIONS                          *
 ******************************************************************************/

/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/

static galleryGamestate _gs;


/******************************************************************************
 *                    STATIC FUNCTIONS IMPLEMENTATIONS                        *
 ******************************************************************************/


/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

int main() {
    bl_init();

    _gs.cursor = GALLERY_CURSOR_FINGER;

    _gs.pres = bl_register_level_callback(get_level_presenting_callbacks_info());
    _gs.intro = bl_register_level_callback(get_level_intro_callbacks_info());
    _gs.menu = bl_register_level_callback(get_level_menuscreen_callbacks_info());
    _gs.about = bl_register_level_callback(get_level_about_callbacks_info());
    _gs.options = bl_register_level_callback(get_level_options_callbacks_info());
    _gs.sound = bl_true;
    _gs.theme = GALLERY_THEME_A;

    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&_gs.intro);

    bl_run();

    // it ain't ever getting here, who am I kidding
    return 0;
}

galleryGamestate* getGameState(void) {
    return &_gs;
}
