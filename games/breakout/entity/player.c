#include "breakout.h"
#include "player.h"

#include "bl_gba.h"
#include "bl_input.h"
#include "bl_sprite.h"

#include "demon.h"

static bl_SpriteInfoPlatform platform_info = {
    .tiles_len = demonTilesLen,
    .tiles = demonTiles,
    .palette_len = demonPalLen,
    .palette = demonPal,
    .graphic_attr = {
        .tile_index = 0,
        .palette_bank_index = 0,
        .registered = false,
    },
    .attribute =  BL_NULL,
};

static bl_Sprite demon_sprite = {
    .p_platform_info = &platform_info,
};


static void _player_init_callback(bl_Entity* entity);
static void _player_frame_update_callback(bl_Entity* entity);
static void _player_destroy_callback(bl_Entity* entity);

static bl_EntityCallbackInfo _player_callback_info = {
    .init_cb = _player_init_callback,
    .frame_update_cb = _player_frame_update_callback,
    .destroy_cb = _player_destroy_callback,
};

static void _player_init_callback(bl_Entity* entity) {
    entity->visible = bl_true;

    entity->screen_pos.x = BL_SCREEN_WIDTH / 2;
    entity->screen_pos.y = BL_SCREEN_HEIGHT / 2;

    bl_sprite_load(&demon_sprite, entity->screen_pos);
}

// TODO: fix the sprites here or wherever
static void _player_frame_update_callback(bl_Entity* entity) {
    entity->screen_pos.x += bl_key_tri_horz() << 2;
    entity->screen_pos.y += bl_key_tri_vert() << 2;

    bl_sprite_move(&demon_sprite, entity->screen_pos);
}

static void _player_destroy_callback(bl_Entity* entity) {

}

bl_EntityCallbackInfoPtr get_player_entity_callbacks(void) {
    return &_player_callback_info;
}
