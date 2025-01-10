#include "blade.h"
#include "breakout.h"
#include "player.h"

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

static const bl_CollisionInfo _player_collider = {
    .info.box.offset = {
        .x = BL_INT_TO_FIXED(32),
        .y = BL_INT_TO_FIXED(7)
    },
    .shape = BL_COLLISION_SHAPE_BOX,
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

    _player_rigidbody = bl_rigidbody_default(p_entity);
    p_entity->p_rigidbody = &_player_rigidbody;

    p_entity->pos.x = PLAYER_START_X;
    p_entity->pos.y = PLAYER_START_Y;
    _player_rigidbody.mass = 100;

    p_entity->p_collider = &_player_collider;

    p_sprite_player = bl_sprite_create(p_entity->pos, BL_IMAGE_PLAYER_BLOCK);
    p_sprite_player->render(p_sprite_player);
}

static void _player_frame_update_callback(bl_Entity* p_entity) {
    bl_s32 move_x = BL_INT_TO_FIXED(bl_key_tri_horz()*50);

    bl_s32 x_max = BL_SCREEN_WIDTH + 1 - BL_FIXED_TO_INT(p_entity->p_collider->info.box.offset.x);

    if(p_entity->pos.x < 0) {
        p_entity->pos.x = 0;
        p_entity->p_rigidbody->vel.x = -bl_fixed_div(p_entity->p_rigidbody->vel.x, BL_INT_TO_FIXED(4));
        p_entity->p_rigidbody->accel.x = 0;
    } else if(BL_FIXED_TO_INT(p_entity->pos.x) >= x_max) {
        p_entity->pos.x = BL_INT_TO_FIXED(x_max);
        p_entity->p_rigidbody->vel.x = -bl_fixed_div(p_entity->p_rigidbody->vel.x, BL_INT_TO_FIXED(4));
        p_entity->p_rigidbody->accel.x = 0;
    } else {
        bl_Vec2D force = { .x = 0, .y = 0};
        if(move_x) {
            force.x = move_x;
            if(bl_sign(move_x) != bl_sign(p_entity->p_rigidbody->vel.x)) {
                force.x = bl_fixed_mul(force.x, BL_INT_TO_FIXED(2));
            }
        } else {
            force.x = -p_entity->p_rigidbody->vel.x;
        }
        bl_rigidbody_apply_force(p_entity->p_rigidbody, force);
    }

    bl_Vec2D screen_pos = {
        .x = BL_FIXED_TO_INT(p_entity->pos.x),
        .y = BL_FIXED_TO_INT(p_entity->pos.y),
    };

    p_sprite_player->set_position(p_sprite_player, screen_pos);
}

static void _player_destroy_callback(bl_Entity* p_entity) {
    p_entity->pos.x = 0;
    p_entity->pos.y = 0;

    bl_sprite_destroy(p_sprite_player);
}

static void _player_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
}

bl_EntityCallbackInfoPtr get_player_entity_callbacks(void) {
    return &_player_callback_info;
}
