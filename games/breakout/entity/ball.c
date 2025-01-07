#include "breakout.h"
#include "ball.h"

#include "bl_collision.h"
#include "bl_event.h"
#include "bl_game_state.h"
#include "bl_input.h"
#include "bl_gba.h"
#include "bl_sin_cos_lookup.h"
#include "bl_sprite.h"

#define BALL_MAX_SPEED_X 2
#define BALL_MAX_SPEED_Y 3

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
    _ball_velocity.y = BL_SCALE_FACTOR;
    _ball_velocity.x = 0;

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

static void _ball_frame_update_callback(bl_Entity* p_entity) {
    if(!_ball_in_bounds_x(p_entity, _ball_velocity.x)) {
        _ball_velocity.x = -_ball_velocity.x;
    }

    if(!_ball_in_bounds_y(p_entity, _ball_velocity.y)) {
        bl_Event event_increase_score = {
            .param1.integer = 1,
            .type = BL_EVENT_TYPE_INCREASE_SCORE,
        };

        if(p_entity->pos.y > BL_SCREEN_HEIGHT / 2) {
            event_increase_score.param2.boolean = false;
        } else {
            event_increase_score.param2.boolean = true;
        }

        bl_push_event(event_increase_score);

        static bl_u32 level = 0;
        bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&level);
    }

    p_entity->pos.x += _ball_velocity.x;
    p_entity->pos.y += _ball_velocity.y;

    bl_Vec2D screen_pos = {
        .x = p_entity->pos.x / BL_SCALE_FACTOR,
        .y = p_entity->pos.y / BL_SCALE_FACTOR,
    };

    p_sprite_ball->set_position(p_sprite_ball, screen_pos);

    bl_Event event_move_enemy = {
        .param1.vec2d = p_entity->pos,
        .type = BL_EVENT_TYPE_MOVE_ENEMY,
    };

    bl_push_event(event_move_enemy);
}

static void _ball_destroy_callback(bl_Entity* p_entity) {
    p_entity->pos.x = 0;
    p_entity->pos.y = 0;
    bl_sprite_destroy(p_sprite_ball);
}

static void _ball_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
    if(p_entity_me->p_collision_info->type == COLLIDER_BALL &&
        (p_entity_other->p_collision_info->type == COLLIDER_PLAYER ||
        p_entity_other->p_collision_info->type == COLLIDER_ENEMY))  {
        _ball_velocity.y = -_ball_velocity.y - BL_SCALE_FACTOR / 10;

        bl_s32 other_half = p_entity_other->pos.x + ((p_entity_other->p_collision_info->collision_boundry_offset.x * BL_SCALE_FACTOR) / 2);
        bl_s32 diff = p_entity_me->pos.x - other_half;

        _ball_velocity.x += (diff / BL_SCALE_FACTOR) * 750;

        if(bl_abs(_ball_velocity.x) > BALL_MAX_SPEED_X * BL_SCALE_FACTOR) {
            _ball_velocity.x = bl_sign(_ball_velocity.x) * BALL_MAX_SPEED_X;
        } if(diff > 0) {
            _ball_velocity.x += BL_SCALE_FACTOR;
        } else {
            _ball_velocity.x -= BL_SCALE_FACTOR;
        }

        bl_Event event = {
            .type = BL_EVENT_TYPE_PLAY_NOISE,
        };
        bl_push_event(event);
    }
}

bl_EntityCallbackInfoPtr get_ball_entity_callbacks(void) {
    return &_ball_callback_info;
}
