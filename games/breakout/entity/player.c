#include "breakout.h"
#include "player.h"

#include "bl_gba.h"
#include "bl_input.h"
#include "bl_sprite.h"

#include "demon.h"

static bl_Sprite* p_sprite_demon;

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

    p_sprite_demon = bl_sprite_create(entity->screen_pos, BL_IMAGE_DEMON);
    p_sprite_demon->render(p_sprite_demon);
    //bl_sprite_load(&demon_sprite, entity->screen_pos);
}

// TODO: fix the sprites here or wherever
static void _player_frame_update_callback(bl_Entity* entity) {
    entity->screen_pos.x += bl_key_tri_horz() << 2;
    entity->screen_pos.y += bl_key_tri_vert() << 2;

    p_sprite_demon->set_position(p_sprite_demon, entity->screen_pos);
}

static void _player_destroy_callback(bl_Entity* entity) {

}

bl_EntityCallbackInfoPtr get_player_entity_callbacks(void) {
    return &_player_callback_info;
}
