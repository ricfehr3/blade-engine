/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include "bl_collider.h"
#include "bl_event.h"
#include "bl_math.h"
#include "bl_sprite.h"

#include "pong.h"
#include "enemy.h"
#include "paddle.h"


/******************************************************************************
 *                                  MACROS                                    *
 ******************************************************************************/

#define ENEMY_START_X BL_INT_TO_FIXED(BL_SCREEN_WIDTH / 2)
#define ENEMY_START_Y BL_INT_TO_FIXED(5)

/******************************************************************************
 *                                  ENUMS                                     *
 ******************************************************************************/


/******************************************************************************
 *                                 STRUCTS                                    *
 ******************************************************************************/

BL_STRUCT _EnemyInfo {
    bl_Sprite* p_sprite;
    bl_RigidBody* p_rigidbody;
    bl_Collider* p_collider;
} _EnemyInfo;


/******************************************************************************
 *                     STATIC FUNCTIONS DECLARATIONS                          *
 ******************************************************************************/

static void _move_enemy_event_handler(const bl_Event* p_event);
static bl_fixed _enemy_get_force(bl_Entity* p_entity);

static void _enemy_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

static void _enemy_init_callback(bl_Entity* p_entity);
static void _enemy_frame_update_callback(bl_Entity* p_entity);
static void _enemy_destroy_callback(bl_Entity* p_entity);


/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/

static bl_Vec2D _next_sprite_pos;
static bl_RigidBody _enemy_rigidbody;

static bl_Collider _enemy_collider;

static _EnemyInfo _enemy;


/******************************************************************************
 *                    STATIC FUNCTIONS IMPLEMENTATIONS                        *
 ******************************************************************************/

static void _move_enemy_event_handler(const bl_Event* p_event) {
    _next_sprite_pos = p_event->param1.vec2d;
}

static bl_fixed _enemy_get_force(bl_Entity* p_entity) {
    static bl_s32 prev_pos = ENEMY_START_X;

    static const bl_fixed max_speed = BL_INT_TO_FIXED(7);

    static const bl_fixed kp = BL_INT_TO_FIXED(1);
    static const bl_fixed kd = BL_INT_TO_FIXED(2);

    bl_fixed deriv = p_entity->pos.x - prev_pos;
    bl_fixed prop = _next_sprite_pos.x - p_entity->pos.x;
    bl_fixed tmp = bl_fixed_mul(prop, kp) - bl_fixed_mul(deriv, kd);
    if(bl_abs(tmp) > max_speed) tmp = max_speed * bl_sign(tmp);

    prev_pos = p_entity->pos.x;

    return tmp;
}

static void _enemy_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
}

static void _enemy_init_callback(bl_Entity* p_entity) {
    p_entity->p_ctx = &_enemy;

    _EnemyInfo* p_enemy = p_entity->p_ctx;

    p_entity->pos = bl_vec2d_create(ENEMY_START_X, ENEMY_START_Y);

    p_enemy->p_rigidbody = bl_rigidbody_create(PADDLE_MASS, p_entity);

    _next_sprite_pos = p_entity->pos;

    p_enemy->p_collider = bl_collider_create_box(
        paddle_get_collider_info(), BL_NULL, COLLIDER_ENEMY, p_entity);

    p_enemy->p_sprite = bl_sprite_create(bl_vec2d_zero(), &p_entity->pos, BL_IMAGE_PLAYER_BLOCK);

    bl_register_event_handler(BL_EVENT_TYPE_MOVE_ENEMY, _move_enemy_event_handler);
}

static void _enemy_frame_update_callback(bl_Entity* p_entity) {
    _EnemyInfo* p_enemy = p_entity->p_ctx;
    paddle_apply_move_force(p_enemy->p_rigidbody, _enemy_get_force(p_entity));
}

static void _enemy_destroy_callback(bl_Entity* p_entity) {
}


/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

bl_EntityVTable get_enemy_entity_callbacks(void) {
    static const bl_EntityVTable enemy_callback_info = {
        .init_cb = _enemy_init_callback,
        .frame_update_cb = _enemy_frame_update_callback,
        .destroy_cb = _enemy_destroy_callback,
    };

    return enemy_callback_info;
}
