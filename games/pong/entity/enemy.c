#include "blade.h"

#include "pong.h"
#include "enemy.h"
#include "paddle.h"

#include "bl_sin_cos_lookup.h"
#include "bl_collider.h"
#include "bl_event.h"
#include "bl_random.h"
#include "bl_sprite.h"

#include "player_block.h"

#define ENEMY_START_X BL_INT_TO_FIXED(BL_SCREEN_WIDTH / 2)
#define ENEMY_START_Y BL_INT_TO_FIXED(5)

static bl_Sprite* _p_enemy_sprite;
static bl_Vec2D _next_sprite_pos;

static bl_RigidBody _enemy_rigidbody;

static bl_CollisionInfo _enemy_collider;

static void _move_enemy_event_handler(const bl_Event* p_event);
static bl_fixed _enemy_get_force(bl_Entity* p_entity);

static void _enemy_init_callback(bl_Entity* p_entity);
static void _enemy_frame_update_callback(bl_Entity* p_entity);
static void _enemy_destroy_callback(bl_Entity* p_entity);

static void _enemy_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

static void _move_enemy_event_handler(const bl_Event* p_event) {
    _next_sprite_pos = p_event->param1.vec2d;
}

// TODO Changing the fixed point resolution made this bad! Still works but isn't fun
static bl_fixed _enemy_get_force(bl_Entity* p_entity) {
    static bl_s32 prev_pos = ENEMY_START_X;

    static const bl_fixed max_speed = BL_INT_TO_FIXED(7);

    static const bl_fixed kp = BL_INT_TO_FIXED(1);
    static const bl_fixed kd = BL_INT_TO_FIXED(2);

    bl_fixed deriv = p_entity->pos.x - prev_pos;
    bl_fixed prop = _next_sprite_pos.x - p_entity->pos.x -
        bl_fixed_div(p_entity->p_collider->info.box.offset.x, BL_INT_TO_FIXED(4));
    bl_fixed tmp = bl_fixed_mul(prop, kp) - bl_fixed_mul(deriv, kd);
    if(bl_abs(tmp) > max_speed) tmp = max_speed * bl_sign(tmp);

    prev_pos = p_entity->pos.x;

    return tmp;
}

static bl_EntityCallbackInfo _enemy_callback_info = {
    .init_cb = _enemy_init_callback,
    .frame_update_cb = _enemy_frame_update_callback,
    .destroy_cb = _enemy_destroy_callback,
};

static void _enemy_init_callback(bl_Entity* p_entity) {
    p_entity->visible = bl_true;

    p_entity->pos = bl_vec2d_create(ENEMY_START_X, ENEMY_START_Y);
    _enemy_rigidbody = bl_rigidbody_create(p_entity, PADDLE_MASS);

    _next_sprite_pos = p_entity->pos;

    p_entity->p_rigidbody = &_enemy_rigidbody;

    _enemy_collider = paddle_get_collider(COLLIDER_ENEMY);
    p_entity->p_collider = &_enemy_collider;

    _p_enemy_sprite = bl_sprite_create(p_entity->pos, BL_IMAGE_PLAYER_BLOCK);
    _p_enemy_sprite->render(_p_enemy_sprite);

    bl_register_event_handler(BL_EVENT_TYPE_MOVE_ENEMY, _move_enemy_event_handler);
}

static void _enemy_frame_update_callback(bl_Entity* p_entity) {
    paddle_apply_move_force(p_entity, _enemy_get_force(p_entity));

    _p_enemy_sprite->set_position(_p_enemy_sprite, bl_vec2d_fixed_to_int(p_entity->pos));

}

static void _enemy_destroy_callback(bl_Entity* p_entity) {
    bl_sprite_destroy(_p_enemy_sprite);
}

static void _enemy_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
}

bl_EntityCallbackInfo get_enemy_entity_callbacks(void) {
    return _enemy_callback_info;
}
