#include "blade.h"
#include "breakout.h"
#include "player.h"
#include "paddle.h"

#include "bl_collider.h"
#include "bl_input.h"
#include "bl_rigidbody.h"
#include "bl_sin_cos_lookup.h"
#include "bl_sprite.h"

#define PLAYER_START_X BL_INT_TO_FIXED(BL_SCREEN_WIDTH / 2)
#define PLAYER_START_Y BL_INT_TO_FIXED(150)

static bl_Sprite* p_sprite_player;

static bl_RigidBody _player_rigidbody;

static void _player_init_callback(bl_Entity* p_entity);
static void _player_frame_update_callback(bl_Entity* p_entity);
static void _player_destroy_callback(bl_Entity* p_entity);

static void _player_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

static bl_CollisionInfo _player_collider;

static bl_EntityCallbackInfo _player_callback_info = {
    .init_cb = _player_init_callback,
    .frame_update_cb = _player_frame_update_callback,
    .destroy_cb = _player_destroy_callback,
};

static void _player_init_callback(bl_Entity* p_entity) {
    p_entity->visible = bl_true;

    p_entity->pos = bl_vec2d_create(PLAYER_START_X, PLAYER_START_Y);
    _player_rigidbody = bl_rigidbody_create(p_entity, PADDLE_MASS);

    p_entity->p_rigidbody = &_player_rigidbody;

    _player_collider = paddle_get_collider(COLLIDER_PLAYER);
    p_entity->p_collider = &_player_collider;

    p_sprite_player = bl_sprite_create(p_entity->pos, BL_IMAGE_PLAYER_BLOCK);
    p_sprite_player->render(p_sprite_player);
}

static void _player_frame_update_callback(bl_Entity* p_entity) {
    bl_u32 player_speed = 50;

    bl_s32 move_x = BL_INT_TO_FIXED(bl_key_tri_horz()*player_speed);

    paddle_apply_move_force(p_entity, move_x);

    p_sprite_player->set_position(p_sprite_player, bl_vec2d_fixed_to_int(p_entity->pos));
}

static void _player_destroy_callback(bl_Entity* p_entity) {
    p_entity->pos.x = 0;
    p_entity->pos.y = 0;

    bl_sprite_destroy(p_sprite_player);
}

bl_EntityCallbackInfo get_player_entity_callbacks(void) {
    return _player_callback_info;
}
