#include "breakout.h"

#include "blade.h"

#include "bl_gba.h"

#include "bl_game_state.h"
#include "bl_entity.h"
#include "bl_event.h"
#include "bl_image.h"
#include "bl_sprite.h"

#include "aesthetic.h"

#include "entity/ball.h"
#include "entity/enemy.h"
#include "entity/player.h"

void bl_user_game_update(void) {

}

int main() {
    bl_init();

    bl_load_entity(get_player_entity_callbacks());
    //bl_load_entity(get_enemy_entity_callbacks());
    bl_load_entity(get_ball_entity_callbacks());

    bl_Image* p_image = bl_image_create(BL_IMAGE_AESTHETIC);

    bl_register_game_state_change_event(BL_GAME_STATE_STILL_IMAGE, (void*)p_image);

    bl_run();

    return 0;
}
