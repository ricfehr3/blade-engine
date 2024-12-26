#include "breakout.h"

#include "blade.h"

#include "bl_gba.h"

#include "bl_game_state.h"
#include "bl_entity.h"
#include "bl_event.h"
#include "bl_image.h"
#include "bl_sprite.h"

#include "aesthetic.h"
#include "entity/player.h"

static bl_ImageInfoPlatform platform_image_info = {
//#ifdef PLATFORM_GBA
    .tiles_len = aestheticTilesLen,
    .p_tiles = aestheticTiles,
    .map_len = aestheticMapLen,
    .p_map = aestheticMap,
    .palette_len = aestheticPalLen,
    .p_palette = aestheticPal,
    .sbb = 24,
    .cbb = 0,
    .bpp = BG_4BPP,
    .bg_reg = &REG_BG0CNT,
    .bg_size = BG_REG_64x64,
//#endif
};

static bl_ImageInfo image_info = {
    .p_platform_info = &platform_image_info,
    .size = {.x = 0, .y = 0},
};

void bl_user_game_update(void) {

}

int main() {
    bl_init();

    //bl_sprite_load(BL_SPRITE_DEMON);
    //bl_load_entity(get_player_entity_callbacks());

    bl_register_game_state_change_event(BL_GAME_STATE_STILL_IMAGE, (void*)&image_info);

    bl_run();

    return 0;
}
