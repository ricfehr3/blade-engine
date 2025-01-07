#include "breakout.h"
#include "enemy.h"

#include "bl_event.h"

#include "bl_sin_cos_lookup.h"
#include "bl_collision.h"
#include "bl_sprite.h"
#include "bl_gba.h"

#include "player_block.h"

#define ENEMY_START_X BL_SCREEN_WIDTH / 2 * BL_SCALE_FACTOR
#define ENEMY_START_Y 5 * BL_SCALE_FACTOR

static bl_Sprite* p_sprite_demon;
static bl_Vec2D _next_sprite_pos;

static void _enemy_init_callback(bl_Entity* p_entity);
static void _enemy_frame_update_callback(bl_Entity* p_entity);
static void _enemy_destroy_callback(bl_Entity* p_entity);

static void _enemy_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

static void _move_enemy_event_handler(const bl_Event* p_event) {
    _next_sprite_pos = p_event->param1.vec2d;
}

static const bl_CollisionInfo _enemy_collision_info = {
    .collision_boundry_offset = {.x = 32, .y = 7},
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

    p_entity->pos.x = ENEMY_START_X;
    p_entity->pos.y = ENEMY_START_Y;
    _next_sprite_pos = p_entity->pos;

    p_entity->p_collision_info = &_enemy_collision_info;

    p_sprite_demon = bl_sprite_create(p_entity->pos, BL_IMAGE_PLAYER_BLOCK);
    p_sprite_demon->render(p_sprite_demon);

    bl_register_event_handler(BL_EVENT_TYPE_MOVE_ENEMY, _move_enemy_event_handler);
}

static void _enemy_frame_update_callback(bl_Entity* p_entity) {
    static const bl_s32 max_speed = 2 * BL_SCALE_FACTOR;
    bl_s32 tmp = _next_sprite_pos.x - (8 * BL_SCALE_FACTOR) - p_entity->pos.x;
    if(bl_abs(tmp) > max_speed) tmp = max_speed * bl_sign(tmp);

    p_entity->pos.x += tmp;

    bl_Vec2D screen_pos = {
        .x = p_entity->pos.x / BL_SCALE_FACTOR,
        .y = p_entity->pos.y / BL_SCALE_FACTOR,
    };

    p_sprite_demon->set_position(p_sprite_demon, screen_pos);
}

static void _enemy_destroy_callback(bl_Entity* p_entity) {
    bl_sprite_destroy(p_sprite_demon);
}

static void _enemy_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
}

bl_EntityCallbackInfoPtr get_enemy_entity_callbacks(void) {
    return &_enemy_callback_info;
}
