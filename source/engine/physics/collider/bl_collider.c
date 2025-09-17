#include "bl_common.h"

#include "bl_collider.h"
#include "bl_entity.h"
#include "bl_math.h"
#include "bl_pool.h"

static bl_bool _is_collision(bl_Collider* A, bl_Collider* B);

#define BL_MAX_COLLIDERS 16

BL_DEFINE_POOL_TYPE(_gba_collider, bl_Sprite, BL_MAX_COLLIDERS);

void bl_collider_init(void) {
    bl_pool_init(&_gba_collider_pool, BL_MAX_COLLIDERS);
}

void bl_collider_update(bl_Entity* p_entities, bl_u32 len) {
    bl_PoolIterator a_itr = bl_pool_iterator_init(&_gba_collider_pool);
    void* p_a_entry;

    while ((p_a_entry = bl_pool_iterator_next(&a_itr))) {
        bl_Collider* p_a_collider = (bl_Collider*)p_a_entry;
        void* p_b_entry;

        bl_PoolIterator b_itr = bl_pool_iterator_init(&_gba_collider_pool);
        while ((p_b_entry = bl_pool_iterator_prev(&b_itr))) {
            if(p_b_entry == p_a_entry) break;

            bl_Collider* p_b_collider = (bl_Collider*)p_b_entry;
            if(_is_collision(p_a_collider, p_b_collider)) {
                if(p_a_collider->on_collision_callback) {
                    p_a_collider->on_collision_callback(p_a_collider, p_b_collider);
                }
                if(p_b_collider->on_collision_callback) {
                    p_b_collider->on_collision_callback(p_b_collider, p_a_collider);
                }
            }
        }
    }
}

bl_Collider* bl_collider_create_box(bl_CollisionBoxInfo info,
                                    bl_OnCollisionCallback collision_callback,
                                    bl_u32 type,
                                    bl_Entity* p_entity) {
    bl_Collider* p_collider = (bl_Collider*)bl_pool_get_free_entry(&_gba_collider_pool);

    p_collider->info.box = info;
    p_collider->shape = BL_COLLISION_SHAPE_BOX;
    p_collider->type = type;
    p_collider->on_collision_callback = collision_callback;
    p_collider->p_entity = p_entity;

    return p_collider;
}

bl_Collider* bl_collider_create_circle(bl_CollisionCircleInfo info,
                                       bl_OnCollisionCallback collision_callback,
                                       bl_u32 type,
                                       bl_Entity* p_entity) {
    bl_Collider* p_collider = (bl_Collider*)bl_pool_get_free_entry(&_gba_collider_pool);

    p_collider->info.circle = info;
    p_collider->shape = BL_COLLISION_SHAPE_CIRCLE;
    p_collider->type = type;
    p_collider->on_collision_callback = collision_callback;
    p_collider->p_entity = p_entity;

    return p_collider;
}

void bl_collider_destroy(bl_Collider* p_collider) {
    bl_pool_release_entry(&_gba_collider_pool, p_collider);
}

static bl_bool _is_collision(bl_Collider* A, bl_Collider* B) {
    return
        A->p_entity->pos.x + A->info.box.offset.x >= B->p_entity->pos.x &&
        A->p_entity->pos.x <= B->p_entity->pos.x + B->info.box.offset.x &&
        A->p_entity->pos.y + A->info.box.offset.y >= B->p_entity->pos.y &&
        A->p_entity->pos.y <= B->p_entity->pos.y + B->info.box.offset.y;
}
