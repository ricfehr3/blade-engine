#include "breakout.h"
#include "ball.h"

#include "blade.h"
#include "bl_collider.h"
#include "bl_event.h"
#include "bl_game_state.h"
#include "bl_input.h"
#include "bl_sin_cos_lookup.h"
#include "bl_sprite.h"

#define BALL_MAX_SPEED_X 4
#define BALL_MAX_SPEED_Y 3

#define BALL_START_X BL_SCREEN_WIDTH  / 2
#define BALL_START_Y BL_SCREEN_HEIGHT / 2

static bl_Vec2D _ball_velocity;

static bl_Sprite* p_sprite_ball;

static bl_RigidBody _ball_rigidbody;

static void _ball_init_callback(bl_Entity* p_entity);
static void _ball_frame_update_callback(bl_Entity* p_entity);
static void _ball_destroy_callback(bl_Entity* p_entity);

static void _ball_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

static const bl_CollisionInfo _ball_collider = {
    .info.box.offset = {
        .x = BL_INT_TO_FIXED(8),
        .y = BL_INT_TO_FIXED(8)
    },
    .shape = BL_COLLISION_SHAPE_BOX,
    .on_collision_callback = _ball_on_collision_callback,
    .type = COLLIDER_BALL,
};

static bl_EntityCallbackInfo _ball_callback_info = {
    .init_cb = _ball_init_callback,
    .frame_update_cb = _ball_frame_update_callback,
    .destroy_cb = _ball_destroy_callback,
};

static void _restart_level(void) {
    static bl_u32 level = 0;
    bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&level);
}

static void _ball_init_callback(bl_Entity* p_entity) {
    _ball_velocity.y = BL_INT_TO_FIXED(1);
    _ball_velocity.x = 0;

    p_entity->visible = bl_true;

    _ball_rigidbody = bl_rigidbody_default(p_entity, &_ball_collider);
    p_entity->p_rigidbody = &_ball_rigidbody;

    p_entity->pos.x = BL_INT_TO_FIXED(BALL_START_X);
    p_entity->pos.y = BL_INT_TO_FIXED(BALL_START_Y);

    _ball_rigidbody.mass = 0; // no funny physics!

    p_sprite_ball = bl_sprite_create(p_entity->pos, BL_IMAGE_SMILE_BALL);
    p_sprite_ball->render(p_sprite_ball);
}

static bl_bool _ball_in_bounds_y(bl_Entity* p_entity, bl_fixed velocity_y) {
    return BL_FIXED_TO_INT(p_entity->pos.y) >= 0 &&
        //BL_FIXED_TO_INT(p_entity->pos.y + p_entity->p_rigidbody->p_collider->info.box.offset.y + velocity_y) <=
        BL_FIXED_TO_INT(p_entity->pos.y + _ball_rigidbody.p_collider->info.box.offset.y + velocity_y) <=
        BL_SCREEN_HEIGHT;
}

static bl_bool _ball_in_bounds_x(bl_Entity* p_entity, bl_fixed velocity_x) {
    return BL_FIXED_TO_INT(p_entity->pos.x) >= 0 &&
        BL_FIXED_TO_INT(p_entity->pos.x + p_entity->p_rigidbody->p_collider->info.box.offset.x + velocity_x) <=
        //BL_FIXED_TO_INT(p_entity->pos.x + _ball_rigidbody.p_collider->info.box.offset.x + velocity_x) <=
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

        //_ball_velocity.y = -_ball_velocity.y;

        bl_push_event(event_increase_score);

        _restart_level();
    }

    p_entity->pos.x += _ball_velocity.x;
    p_entity->pos.y += _ball_velocity.y;

    bl_Vec2D screen_pos = {
        .x = BL_FIXED_TO_INT(p_entity->pos.x),
        .y = BL_FIXED_TO_INT(p_entity->pos.y),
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

static inline bl_fixed _get_paddle_halfway_point(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
    return p_entity_other->pos.x + (p_entity_other->p_rigidbody->p_collider->info.box.offset.x / 2);
}

static void _ball_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
    if(p_entity_me->p_rigidbody->p_collider->type == COLLIDER_BALL &&
        (p_entity_other->p_rigidbody->p_collider->type == COLLIDER_PLAYER ||
        p_entity_other->p_rigidbody->p_collider->type == COLLIDER_ENEMY))  {

        static const bl_fixed y_speed_increase = BL_FIXED_SCALE_FACTOR / 16;

        if(p_entity_me->pos.y >
           p_entity_other->pos.y -
           p_entity_other->p_rigidbody->p_collider->info.box.offset.y &&
           p_entity_other->p_rigidbody->p_collider->type == COLLIDER_PLAYER)  {
            p_entity_me->pos.y =
                p_entity_other->pos.y -
                p_entity_other->p_rigidbody->p_collider->info.box.offset.y - BL_INT_TO_FIXED(1);
        }

        if(p_entity_me->pos.y <
           p_entity_other->pos.y &&
           p_entity_other->p_rigidbody->p_collider->type == COLLIDER_ENEMY)  {
            p_entity_me->pos.y =
                p_entity_other->pos.y +
                p_entity_me->p_rigidbody->p_collider->info.box.offset.y + BL_INT_TO_FIXED(1);
        }

        _ball_velocity.y = -_ball_velocity.y;

        if(bl_abs(_ball_velocity.y) + y_speed_increase > BL_INT_TO_FIXED(8)) {
            _ball_velocity.y = bl_sign(_ball_velocity.y) * BL_INT_TO_FIXED(8);
        } else {
            _ball_velocity.y += bl_sign(_ball_velocity.y) * y_speed_increase;
        }

        bl_s32 distance = p_entity_me->pos.x - _get_paddle_halfway_point(p_entity_me, p_entity_other);
        _ball_velocity.x += distance / 16;

        if(bl_abs(_ball_velocity.x) > BL_INT_TO_FIXED(BALL_MAX_SPEED_X)) {
            _ball_velocity.x = bl_sign(_ball_velocity.x) * BL_INT_TO_FIXED(BALL_MAX_SPEED_X);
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
