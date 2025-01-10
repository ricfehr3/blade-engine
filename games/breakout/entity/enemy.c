#include "blade.h"

#include "breakout.h"
#include "enemy.h"

#include "bl_sin_cos_lookup.h"
#include "bl_collider.h"
#include "bl_event.h"
#include "bl_random.h"
#include "bl_sprite.h"

#include "player_block.h"

#define ENEMY_START_X BL_INT_TO_FIXED(BL_SCREEN_WIDTH / 2)
#define ENEMY_START_Y BL_INT_TO_FIXED(5)

static bl_Sprite* p_enemy_paddle;
static bl_Vec2D _next_sprite_pos;

static bl_RigidBody _enemy_rigidbody;

static void _enemy_init_callback(bl_Entity* p_entity);
static void _enemy_frame_update_callback(bl_Entity* p_entity);
static void _enemy_destroy_callback(bl_Entity* p_entity);

static void _enemy_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

static void _move_enemy_event_handler(const bl_Event* p_event) {
    _next_sprite_pos = p_event->param1.vec2d;
}

static const bl_CollisionInfo _enemy_collider = {
    .info.box.offset = {
        .x = BL_INT_TO_FIXED(32),
        .y = BL_INT_TO_FIXED(7)
    },
    .shape = BL_COLLISION_SHAPE_BOX,
    .on_collision_callback = _enemy_on_collision_callback,
    .type = COLLIDER_ENEMY,
};

static bl_EntityCallbackInfo _enemy_callback_info = {
    .init_cb = _enemy_init_callback,
    .frame_update_cb = _enemy_frame_update_callback,
    .destroy_cb = _enemy_destroy_callback,
};

static void _enemy_init_callback(bl_Entity* p_entity) {
    p_entity->visible = bl_true;

    _enemy_rigidbody = bl_rigidbody_default(p_entity);
    _enemy_rigidbody.p_entity->pos.x = ENEMY_START_X;
    _enemy_rigidbody.p_entity->pos.y = ENEMY_START_Y;
    _enemy_rigidbody.mass = 100;

    _next_sprite_pos = p_entity->pos;
    p_entity->p_rigidbody = &_enemy_rigidbody;

    p_entity->p_collider = &_enemy_collider;

    p_enemy_paddle = bl_sprite_create(p_entity->pos, BL_IMAGE_PLAYER_BLOCK);
    p_enemy_paddle->render(p_enemy_paddle);

    bl_register_event_handler(BL_EVENT_TYPE_MOVE_ENEMY, _move_enemy_event_handler);
}

static void _enemy_frame_update_callback(bl_Entity* p_entity) {
    static const bl_s32 max_speed = BL_INT_TO_FIXED(100);
    static bl_s32 prev_pos = ENEMY_START_X;

    bl_fixed deriv = p_entity->pos.x - prev_pos;

    bl_s32 rand = bl_random_get();
    bl_s32 sign = rand > 128 ? -1 : 1;
    bl_fixed prop = _next_sprite_pos.x - p_entity->pos.x -
        bl_fixed_div(p_entity->p_collider->info.box.offset.x, BL_INT_TO_FIXED(4));
    //bl_fixed tmp = bl_fixed_mul(prop, BL_INT_TO_FIXED(20)) - bl_fixed_mul(deriv, BL_INT_TO_FIXED(100));
    bl_fixed tmp = bl_fixed_mul(prop, BL_INT_TO_FIXED(25)) - bl_fixed_mul(deriv, BL_INT_TO_FIXED(100));
    if(bl_abs(tmp) > max_speed) tmp = max_speed * bl_sign(tmp);

    bl_Vec2D force = { .x = tmp, .y = 0};

    if(bl_sign(force.x) != bl_sign(p_entity->p_rigidbody->vel.x)) {
        force.x = bl_fixed_mul(force.x, BL_INT_TO_FIXED(2));
    }

    bl_rigidbody_apply_force(p_entity->p_rigidbody + BL_INT_TO_FIXED(rand/2), force);
    //p_entity->p_rigidbody->pos.x = _next_sprite_pos.x;

    //prev_pos = p_entity->pos.x;
    prev_pos = p_entity->pos.x;

    bl_s32 x_max = BL_INT_TO_FIXED(BL_SCREEN_WIDTH) - p_entity->p_collider->info.box.offset.x;
    if(p_entity->pos.x < 0) {
        p_entity->pos.x = 0;
        p_entity->p_rigidbody->vel.x = -bl_fixed_div(p_entity->p_rigidbody->vel.x, BL_INT_TO_FIXED(4));
        p_entity->p_rigidbody->accel.x = 0;
    } else if(p_entity->pos.x > x_max) {
        p_entity->pos.x = x_max;
        p_entity->p_rigidbody->vel.x = -bl_fixed_div(p_entity->p_rigidbody->vel.x, BL_INT_TO_FIXED(4));
        p_entity->p_rigidbody->accel.x = 0;
    }

    bl_Vec2D screen_pos = {
        .x = BL_FIXED_TO_INT(p_entity->pos.x),
        .y = BL_FIXED_TO_INT(p_entity->pos.y),
    };

    p_enemy_paddle->set_position(p_enemy_paddle, screen_pos);
}

static void _enemy_destroy_callback(bl_Entity* p_entity) {
    bl_sprite_destroy(p_enemy_paddle);
}

static void _enemy_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
}

bl_EntityCallbackInfoPtr get_enemy_entity_callbacks(void) {
    return &_enemy_callback_info;
}
