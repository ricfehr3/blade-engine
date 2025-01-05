#include "breakout.h"
#include "player.h"

#include "bl_collision.h"
#include "bl_input.h"
#include "bl_gba.h"
#include "bl_sin_cos_lookup.h"
#include "bl_sprite.h"

#define PLAYER_START_X BL_SCREEN_WIDTH / 2 * BL_SCALE_FACTOR
#define PLAYER_START_Y 150 * BL_SCALE_FACTOR

static bl_Sprite* p_sprite_player;

static void _player_init_callback(bl_Entity* p_entity);
static void _player_frame_update_callback(bl_Entity* p_entity);
static void _player_destroy_callback(bl_Entity* p_entity);

static void _player_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

static const bl_CollisionInfo _player_collision_info = {
    .collision_boundry_offset = {.x = 32, .y = 7},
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

    p_entity->pos.x = PLAYER_START_X;
    p_entity->pos.y = PLAYER_START_Y;

    p_entity->p_collision_info = &_player_collision_info;

    p_sprite_player = bl_sprite_create(p_entity->pos, BL_IMAGE_PLAYER_BLOCK);
    p_sprite_player->render(p_sprite_player);
}

static void _player_frame_update_callback(bl_Entity* p_entity) {
    p_entity->pos.x += bl_key_tri_horz() * BL_SCALE_FACTOR * 2;

    bl_s32 x_max = (BL_SCREEN_WIDTH - p_entity->p_collision_info->collision_boundry_offset.x) * BL_SCALE_FACTOR;

    if(p_entity->pos.x < 0) {
        p_entity->pos.x = 0;
    } else if(p_entity->pos.x > x_max) {
        p_entity->pos.x = x_max;
    }

    bl_Vec2D screen_pos = {
        .x = p_entity->pos.x / BL_SCALE_FACTOR,
        .y = p_entity->pos.y / BL_SCALE_FACTOR,
    };

    p_sprite_player->set_position(p_sprite_player, screen_pos);
}

static void _player_destroy_callback(bl_Entity* p_entity) {
    p_entity->pos.x = 0;
    p_entity->pos.y = 0;

    bl_sprite_destroy(p_sprite_player);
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
