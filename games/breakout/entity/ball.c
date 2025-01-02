#include "breakout.h"
#include "ball.h"

#include "bl_collision.h"
#include "bl_input.h"
#include "bl_gba.h"
#include "bl_sin_cos_lookup.h"
#include "bl_sprite.h"

#define BALL_MAX_SPEED 2

#define BALL_START_X BL_SCREEN_WIDTH  / 2
#define BALL_START_Y BL_SCREEN_HEIGHT / 2

static bl_Vec2D _ball_velocity;

static bl_Sprite* p_sprite_ball;

static void _ball_init_callback(bl_Entity* p_entity);
static void _ball_frame_update_callback(bl_Entity* p_entity);
static void _ball_destroy_callback(bl_Entity* p_entity);

static void _ball_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

static const bl_CollisionInfo _ball_collision_info = {
    .collision_boundry_offset = {.x = 8, .y = 8},
    .on_collision_callback = _ball_on_collision_callback,
    .type = COLLIDER_BALL,
};

static bl_EntityCallbackInfo _ball_callback_info = {
    .init_cb = _ball_init_callback,
    .frame_update_cb = _ball_frame_update_callback,
    .destroy_cb = _ball_destroy_callback,
};

static void _ball_init_callback(bl_Entity* p_entity) {
    //_ball_angle = 30;
    //_ball_velocity.y = bl_sin_lut(_ball_angle) * BALL_MAX_SPEED;
    //_ball_velocity.x = bl_cos_lut(_ball_angle) * BALL_MAX_SPEED;

    _ball_velocity.y = BL_SCALE_FACTOR;
    _ball_velocity.x = 0;
    //_ball_velocity.x = BL_SCALE_FACTOR;

    p_entity->visible = bl_true;

    p_entity->pos.x = BALL_START_X * BL_SCALE_FACTOR;
    p_entity->pos.y = BALL_START_Y * BL_SCALE_FACTOR;

    p_entity->p_collision_info = &_ball_collision_info;

    p_sprite_ball = bl_sprite_create(p_entity->pos, BL_IMAGE_SMILE_BALL);
    p_sprite_ball->render(p_sprite_ball);
}

static bl_bool _ball_in_bounds_y(bl_Entity* p_entity, bl_s32 velocity_y) {
    return p_entity->pos.y / BL_SCALE_FACTOR >= 0 &&
        (p_entity->pos.y + (p_entity->p_collision_info->collision_boundry_offset.y * BL_SCALE_FACTOR) + velocity_y) / BL_SCALE_FACTOR <=
        BL_SCREEN_HEIGHT;
}

static bl_bool _ball_in_bounds_x(bl_Entity* p_entity, bl_s32 velocity_x) {
    return p_entity->pos.x / BL_SCALE_FACTOR >= 0 &&
        (p_entity->pos.x + (p_entity->p_collision_info->collision_boundry_offset.x * BL_SCALE_FACTOR) + velocity_x) / BL_SCALE_FACTOR <=
        BL_SCREEN_WIDTH;
}

// TODO: fix the sprites here or wherever
static void _ball_frame_update_callback(bl_Entity* p_entity) {
    if(!_ball_in_bounds_x(p_entity, _ball_velocity.x)) {
        _ball_velocity.x = -_ball_velocity.x;
    }

    if(!_ball_in_bounds_y(p_entity, _ball_velocity.y)) {
        _ball_velocity.y = -_ball_velocity.y;
    }

    p_entity->pos.x += _ball_velocity.x;
    p_entity->pos.y += _ball_velocity.y;

    bl_Vec2D screen_pos = {
        .x = p_entity->pos.x / BL_SCALE_FACTOR,
        .y = p_entity->pos.y / BL_SCALE_FACTOR,
    };

    p_sprite_ball->set_position(p_sprite_ball, screen_pos);
}

static void _ball_destroy_callback(bl_Entity* p_entity) {
    p_entity->pos.x = 0;
    p_entity->pos.y = 0;
}

static void _ball_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
    if(p_entity_me->p_collision_info->type == COLLIDER_BALL &&
        p_entity_other->p_collision_info->type == COLLIDER_PLAYER)  {
        _ball_velocity.y = -_ball_velocity.y - BL_SCALE_FACTOR / 10;

        bl_s32 other_half = p_entity_other->pos.x + ((p_entity_other->p_collision_info->collision_boundry_offset.x * BL_SCALE_FACTOR) / 2);
        bl_s32 diff = p_entity_me->pos.x - other_half;

        _ball_velocity.x += (diff / BL_SCALE_FACTOR) * 750;
        // TODO abs func here bb
        //if(_ball_velocity.x > BALL_MAX_SPEED * BL_SCALE_FACTOR) {_ball_velocity.x = BALL_MAX_SPEED;}
        //if(diff > 0) {
            //_ball_velocity.x += BL_SCALE_FACTOR;
        //} else {
            //_ball_velocity.x -= BL_SCALE_FACTOR;
        //}
    }
}

bl_EntityCallbackInfoPtr get_ball_entity_callbacks(void) {
    return &_ball_callback_info;
}
