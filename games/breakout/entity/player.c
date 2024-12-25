#include "bl_gba.h"
#include "player.h"

#include "bl_input.h"
#include "bl_sprite.h"

static void _player_init_callback(bl_Entity* entity);
static void _player_frame_update_callback(bl_Entity* entity);
static void _player_destroy_callback(bl_Entity* entity);

static bl_EntityCallbackInfo _player_callback_info = {
    .init_cb = _player_init_callback,
    .frame_update_cb = _player_frame_update_callback,
    .destroy_cb = _player_destroy_callback,
};

static void _player_init_callback(bl_Entity* entity) {
    /*
    entity->sprite_type = BL_SPRITE_DEMON;
    entity->visible = bl_true;
    entity->type = BL_ENTITY_PLAYER;

    entity->screen_pos.x = BL_SCREEN_WIDTH / 2;
    entity->screen_pos.y = BL_SCREEN_HEIGHT / 2;
    */
}

// TODO: fix the sprites here or wherever
static void _player_frame_update_callback(bl_Entity* entity) {
    /*
    entity->screen_pos.x += bl_key_tri_horz();
    entity->screen_pos.y += bl_key_tri_vert();

    obj_set_pos(
        bl_sprite_get(entity->sprite_type)->attribute,
        entity->screen_pos.x,
        entity->screen_pos.y);
    */
}

static void _player_destroy_callback(bl_Entity* entity) {

}

bl_EntityCallbackInfoPtr get_player_entity_callbacks(void) {

}
