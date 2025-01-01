#include "breakout.h"
#include "enemy.h"

#include "bl_collision.h"
#include "bl_sprite.h"
#include "bl_gba.h"

#include "demon.h"

static bl_Sprite* p_sprite_demon;

static void _enemy_init_callback(bl_Entity* p_entity);
static void _enemy_frame_update_callback(bl_Entity* p_entity);
static void _enemy_destroy_callback(bl_Entity* p_entity);

static void _enemy_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other);

static const bl_CollisionInfo _enemy_collision_info = {
    .collision_boundry_offset = {.x = 16, .y = 16},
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

    p_entity->pos.x = BL_SCREEN_WIDTH / 2;
    p_entity->pos.y = BL_SCREEN_HEIGHT / 2;

    p_entity->p_collision_info = &_enemy_collision_info;

    p_sprite_demon = bl_sprite_create(p_entity->pos, BL_IMAGE_DEMON);
    p_sprite_demon->render(p_sprite_demon);
    //bl_sprite_load(&demon_sprite, entity->screen_pos);
}

// TODO: fix the sprites here or wherever
static void _enemy_frame_update_callback(bl_Entity* p_entity) {
    p_sprite_demon->set_position(p_sprite_demon, p_entity->pos);
}

static void _enemy_destroy_callback(bl_Entity* p_entity) {
}

static void _enemy_on_collision_callback(bl_Entity* p_entity_me, bl_Entity* p_entity_other) {
    // do nothing
}

bl_EntityCallbackInfoPtr get_enemy_entity_callbacks(void) {
    return &_enemy_callback_info;
}
