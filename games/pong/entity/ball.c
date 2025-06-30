/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include "bl_collider.h"
#include "bl_common.h"
#include "bl_entity.h"
#include "bl_level.h"
#include "bl_math.h"
#include "bl_pool.h"
#include "bl_random.h"

#include "bl_event.h"
#include "bl_sprite.h"

#include "pong.h"
#include "ball.h"


/******************************************************************************
 *                                  MACROS                                    *
 ******************************************************************************/

#define BALL_MAX_SPEED_X 4
#define BALL_MAX_SPEED_Y 3

#define BALL_START_X BL_INT_TO_FIXED(BL_SCREEN_WIDTH  / 2)
#define BALL_START_Y BL_INT_TO_FIXED(BL_SCREEN_HEIGHT / 2)

/******************************************************************************
 *                                  ENUMS                                     *
 ******************************************************************************/


/******************************************************************************
 *                                 STRUCTS                                    *
 ******************************************************************************/

BL_STRUCT _BallInfo {
    bl_Vec2D vel;
    bl_Collider* p_collider;
    bl_Sprite* p_sprite;
} _BallInfo;

/******************************************************************************
 *                     STATIC FUNCTIONS DECLARATIONS                          *
 ******************************************************************************/

static inline bl_fixed _get_paddle_halfway_point(bl_Collider* p_collider_me, bl_Collider* p_collider_other);

static void _restart_level(void);
static void _push_move_event(bl_Entity* p_entity);
static void _push_noise_event(void);

static bl_bool _ball_in_bounds_y(bl_Entity* p_entity);
static bl_bool _ball_in_bounds_x(bl_Entity* p_entity);

static void _ball_on_collision_callback(bl_Collider* p_collider_me, bl_Collider* p_collider_other);

static void _ball_init_callback(bl_Entity* p_entity);
static void _ball_frame_update_callback(bl_Entity* p_entity);
static void _ball_destroy_callback(bl_Entity* p_entity);

static void _ball_on_collision_callback(bl_Collider* p_collider_me, bl_Collider* p_collider_other);

/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/

BL_DEFINE_POOL_TYPE(_ball, _BallInfo, 4);


/******************************************************************************
 *                    STATIC FUNCTIONS IMPLEMENTATIONS                        *
 ******************************************************************************/

static inline bl_fixed _get_paddle_halfway_point(bl_Collider* p_collider_me, bl_Collider* p_collider_other) {
    return p_collider_other->p_entity->pos.x + (p_collider_other->info.box.offset.x / 2);
}

static void _restart_level(void) {
    static bl_u32 level = 0;
    bl_register_level_change_event(level);
}

static void _push_move_event(bl_Entity* p_entity) {
    bl_Event event_move_enemy = {
        .param1.vec2d = p_entity->pos,
        .type = BL_EVENT_TYPE_MOVE_ENEMY,
    };

    bl_push_event(event_move_enemy);
}

static void _push_noise_event(void) {
    bl_Event event = {
        .type = BL_EVENT_TYPE_PLAY_NOISE,
    };

    bl_push_event(event);
}

// TODO, combine logic with other ball in bounds function, or better yet, make the walls colliders
// and assign callbacks
static bl_bool _ball_in_bounds_y(bl_Entity* p_entity) {
    _BallInfo* p_ball = (_BallInfo*)p_entity->p_ctx;

    return BL_FIXED_TO_INT(p_entity->pos.y) >= 0 &&
        BL_FIXED_TO_INT(p_entity->pos.y + p_ball->p_collider->info.box.offset.y + p_ball->vel.y) <=
        BL_SCREEN_HEIGHT;
}

static bl_bool _ball_in_bounds_x(bl_Entity* p_entity) {
    _BallInfo* p_ball = (_BallInfo*)p_entity->p_ctx;

    return BL_FIXED_TO_INT(p_entity->pos.x) >= 0 &&
        BL_FIXED_TO_INT(p_entity->pos.x + p_ball->p_collider->info.box.offset.x + p_ball->vel.x) <=
        BL_SCREEN_WIDTH;
}

static void _ball_on_collision_callback(bl_Collider* p_collider_me, bl_Collider* p_collider_other) {
    if(p_collider_me->type == COLLIDER_BALL &&
        (p_collider_other->type == COLLIDER_PLAYER ||
        p_collider_other->type == COLLIDER_ENEMY))  {

        static const bl_fixed y_speed_increase = BL_FIXED_SCALE_FACTOR / 16;
        bl_u32 y_me = p_collider_me->p_entity->pos.y;
        bl_u32 y_other = p_collider_other->p_entity->pos.y;
        bl_u32 y_bound = p_collider_other->info.box.offset.y;

        if(y_me > y_other - y_bound &&
           p_collider_other->type == COLLIDER_PLAYER)  {
            y_me = y_other - y_bound - BL_INT_TO_FIXED(1);
        }

        if(y_me < y_other &&
           p_collider_other->type == COLLIDER_ENEMY)  {
            // TODO: see if this can be replaced with y_bound
            y_me = y_other + p_collider_me->info.box.offset.y + BL_INT_TO_FIXED(1);
        }

        _BallInfo* p_ball = (_BallInfo*)p_collider_me->p_entity->p_ctx;

        p_ball->vel.y = -p_ball->vel.y;

        if(bl_abs(p_ball->vel.y) + y_speed_increase > BL_INT_TO_FIXED(8)) {
            p_ball->vel.y = bl_sign(p_ball->vel.y) * BL_INT_TO_FIXED(8);
        } else {
            p_ball->vel.y += bl_sign(p_ball->vel.y) * y_speed_increase;
        }

        bl_s32 distance = p_collider_me->p_entity->pos.x - _get_paddle_halfway_point(p_collider_me, p_collider_other);
        p_ball->vel.x += distance / 16;

        if(bl_abs(p_ball->vel.x) > BL_INT_TO_FIXED(BALL_MAX_SPEED_X)) {
            p_ball->vel.x = bl_sign(p_ball->vel.x) * BL_INT_TO_FIXED(BALL_MAX_SPEED_X);
        }

        _push_noise_event();
    }
}

static void _ball_init_callback(bl_Entity* p_entity) {
    p_entity->p_ctx = bl_pool_get_free_entry(&_ball_pool);

    _BallInfo* p_ball = (_BallInfo*)p_entity->p_ctx;

    p_ball->vel = bl_vec2d_create(bl_random_fixed_get(), BL_INT_TO_FIXED(1));
    p_entity->pos = bl_vec2d_create(BALL_START_X, BALL_START_Y);

    bl_CollisionBoxInfo box = { bl_vec2d_create(BL_INT_TO_FIXED(8), BL_INT_TO_FIXED(8)) };
    p_ball->p_collider = bl_collider_create_box(box, _ball_on_collision_callback, COLLIDER_BALL, p_entity);

    p_ball->p_sprite = bl_sprite_create(bl_vec2d_zero(), &p_entity->pos, BL_IMAGE_SMILE_BALL);
}

static void _ball_frame_update_callback(bl_Entity* p_entity) {
    _BallInfo* p_ball = (_BallInfo*)p_entity->p_ctx;

    if(!_ball_in_bounds_x(p_entity)) {
        p_ball->vel.x = -p_ball->vel.x;
    }

    if(!_ball_in_bounds_y(p_entity)) {
        p_ball->vel.y = -p_ball->vel.y;
    }

    p_entity->pos = bl_vec2d_add(p_entity->pos, p_ball->vel);

    _push_move_event(p_entity);
}

static void _ball_destroy_callback(bl_Entity* p_entity) {
    _BallInfo* p_ball = (_BallInfo*)p_entity->p_ctx;

    bl_sprite_destroy(p_ball->p_sprite);
    bl_collider_destroy(p_ball->p_collider);

    bl_pool_release_entry(&_ball_pool, p_ball);
}


/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

bl_EntityVTable get_ball_entity_callbacks(void) {
    static const bl_EntityVTable ball_callback_info = {
        .init_cb = _ball_init_callback,
        .frame_update_cb = _ball_frame_update_callback,
        .destroy_cb = _ball_destroy_callback,
    };

    return ball_callback_info;
}
