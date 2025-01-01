#include "breakout.h"
#include "player.h"

#include "bl_collision.h"
#include "bl_input.h"
#include "bl_sprite.h"
#include "bl_gba.h"

#include "demon.h"

static bl_Sprite* p_sprite_demon;

static void _player_init_callback(bl_Entity* p_entity);
static void _player_frame_update_callback(bl_Entity* p_entity);
static void _player_destroy_callback(bl_Entity* p_entity);

static void _player_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

static const bl_CollisionInfo _player_collision_info = {
    .collision_boundry_offset = {.x = 16, .y = 16},
    .on_collision_callback = _player_on_collision_callback,
    .type = COLLIDER_PLAYER,
};

static bl_EntityCallbackInfo _player_callback_info = {
    .init_cb = _player_init_callback,
    .frame_update_cb = _player_frame_update_callback,
    .destroy_cb = _player_destroy_callback,
};

static void _player_init_callback(bl_Entity* p_entity) {
    p_entity->visible = bl_true;

    p_entity->pos.x = BL_SCREEN_WIDTH / 4;
    p_entity->pos.y = BL_SCREEN_HEIGHT / 4;

    p_entity->p_collision_info = &_player_collision_info;

    p_sprite_demon = bl_sprite_create(p_entity->pos, BL_IMAGE_DEMON);
    p_sprite_demon->render(p_sprite_demon);
    //bl_sprite_load(&demon_sprite, entity->screen_pos);
}

// TODO: fix the sprites here or wherever
static void _player_frame_update_callback(bl_Entity* p_entity) {
    p_entity->pos.x += bl_key_tri_horz() << 2;
    p_entity->pos.y += bl_key_tri_vert() << 2;

    p_sprite_demon->set_position(p_sprite_demon, p_entity->pos);
}

static void _player_destroy_callback(bl_Entity* p_entity) {
    p_entity->pos.x = 0;
    p_entity->pos.y = 0;
}

static void _player_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
    if(p_entity_me->p_collision_info->type == COLLIDER_PLAYER &&
       p_entity_other->p_collision_info->type == COLLIDER_ENEMY)  {
        p_entity_me->pos.x = 0;
        p_entity_me->pos.y = 0;
    }
}

bl_EntityCallbackInfoPtr get_player_entity_callbacks(void) {
    return &_player_callback_info;
}
