#include BL_PLATFORM_HEADER_FILE

#include "breakout.h"

#include "level_0.h"

#include "bl_entity.h"
#include "bl_image.h"

#include "entity/player.h"
#include "entity/ball.h"
#include "entity/enemy.h"
#include "entity/hud.h"

#include "aesthetic.h"

static bl_Image* _p_image = BL_NULL;

static void _init(void* context) {
    //bl_load_entity(get_player_entity_callbacks());
    bl_load_entity(get_ball_entity_callbacks());
    //bl_load_entity(get_hud_entity_callbacks());
    //bl_load_entity(get_enemy_entity_callbacks());

    // TODO: graphical error if entities are loaded below this line
    _p_image = bl_image_create(BL_IMAGE_AESTHETIC);
    _p_image->bg_load(_p_image);
}

static void _update(void* context) {}

static void _exit(void* context) {
    _p_image->bg_unload(_p_image);
}

const bl_LevelCallbacksInfo get_breakout_level_0_callbacks_info(void) {
    static const bl_LevelCallbacksInfo _callbacks = {
        .on_enter_cb = _init,
        .on_update_cb = _update,
        .on_exit_cb = _exit,
    };

    return _callbacks;
}
