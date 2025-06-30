/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include "bl_collider.h"
#include "bl_input.h"
#include "bl_math.h"
#include "bl_rigidbody.h"
#include "bl_sprite.h"

#include "pong.h"
#include "player.h"
#include "paddle.h"


/******************************************************************************
 *                                  MACROS                                    *
 ******************************************************************************/

#define PLAYER_START_X BL_INT_TO_FIXED(BL_SCREEN_WIDTH / 2)
#define PLAYER_START_Y BL_INT_TO_FIXED(150)


/******************************************************************************
 *                                  ENUMS                                     *
 ******************************************************************************/


/******************************************************************************
 *                                 STRUCTS                                    *
 ******************************************************************************/

BL_STRUCT _PlayerInfo {
    bl_Sprite* p_sprite;
    bl_RigidBody* p_rigidbody;
    bl_Collider* p_collider;
} _PlayerInfo;


/******************************************************************************
 *                     STATIC FUNCTIONS DECLARATIONS                          *
 ******************************************************************************/

static void _player_init_callback(bl_Entity* p_entity);
static void _player_frame_update_callback(bl_Entity* p_entity);
static void _player_destroy_callback(bl_Entity* p_entity);

static void _player_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);


/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/

static _PlayerInfo _player;
static bl_Collider _player_collider;


/******************************************************************************
 *                    STATIC FUNCTIONS IMPLEMENTATIONS                        *
 ******************************************************************************/

static void _player_init_callback(bl_Entity* p_entity) {
    p_entity->p_ctx = &_player;

    _PlayerInfo* p_player = p_entity->p_ctx;

    p_entity->pos = bl_vec2d_create(PLAYER_START_X, PLAYER_START_Y);
    p_player->p_rigidbody = bl_rigidbody_create(PADDLE_MASS, p_entity);
    p_player->p_collider = bl_collider_create_box(
        paddle_get_collider_info(), BL_NULL, COLLIDER_PLAYER, p_entity);
    p_player->p_sprite = bl_sprite_create(bl_vec2d_zero(), &p_entity->pos, BL_IMAGE_PLAYER_BLOCK);
}

static void _player_frame_update_callback(bl_Entity* p_entity) {
    static const bl_u32 player_speed = 5;
    _PlayerInfo* p_player = p_entity->p_ctx;

    bl_s32 move_x = BL_INT_TO_FIXED(bl_key_tri_horz()*player_speed);

    paddle_apply_move_force(p_player->p_rigidbody, move_x);
}

static void _player_destroy_callback(bl_Entity* p_entity) {
    p_entity->pos.x = 0;
    p_entity->pos.y = 0;
}


/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

bl_EntityVTable get_player_entity_callbacks(void) {
    static bl_EntityVTable player_callback_info = {
        .init_cb = _player_init_callback,
        .frame_update_cb = _player_frame_update_callback,
        .destroy_cb = _player_destroy_callback,
    };

    return player_callback_info;
}
