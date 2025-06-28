#include "bl_collider.h"
#include "bl_common.h"
#include "bl_entity.h"
#include "bl_gba.h"
#include "bl_math.h"
#include "bl_sin_cos_lookup.h"

static bl_bool _is_collision(bl_Collider* A, bl_Collider* B);

#define BL_MAX_COLLIDERS 16

bl_u32 _collider_use_flag = 0;
bl_Collider _colliders[BL_MAX_COLLIDERS] = {0};

static inline bl_s32 get_free_offset(bl_u32 flag) {
    bl_u32 i = 0;

    do {
        if(!bl_get_bit(flag, i)) return i;
    } while(++i < BL_MAX_COLLIDERS);

    return -1;
}

void bl_collision_init(void) {
    _collider_use_flag = 0;
    BL_MEMSET(_colliders, 0, sizeof(bl_Collider) * BL_MAX_COLLIDERS);
}

void bl_collider_update(bl_Entity* p_entities, bl_u32 len) {
    for(bl_u32 i = 0; i < BL_MAX_COLLIDERS; i++) {
        if(!bl_get_bit(_collider_use_flag, i)) continue;
        for(bl_u32 j = BL_MAX_COLLIDERS; j >= i + 1; j--) {
            if(!bl_get_bit(_collider_use_flag, j)) continue;
            if(_is_collision(&_colliders[i], &_colliders[j])) {
                if(_colliders[i].on_collision_callback) {
                    _colliders[i].on_collision_callback(&_colliders[i], &_colliders[j]);
                }
                if(_colliders[j].on_collision_callback) {
                    _colliders[j].on_collision_callback(&_colliders[j], &_colliders[i]);
                }
            }
        }
    }
}

bl_Collider* bl_collider_create_box(bl_CollisionBoxInfo info,
                                    bl_OnCollisionCallback collision_callback,
                                    bl_u32 type,
                                    bl_Entity* p_entity) {
    bl_u32 offset = get_free_offset(_collider_use_flag);
    _collider_use_flag = bl_set_bit(_collider_use_flag, offset);

    bl_Collider* p_collider =  &_colliders[offset];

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
    bl_u32 offset = get_free_offset(_collider_use_flag);
    _collider_use_flag = bl_set_bit(_collider_use_flag, offset);

    bl_Collider* p_collider =  &_colliders[offset];

    p_collider->info.circle = info;
    p_collider->shape = BL_COLLISION_SHAPE_CIRCLE;
    p_collider->type = type;
    p_collider->on_collision_callback = collision_callback;
    p_collider->p_entity = p_entity;

    return p_collider;
}

void bl_collider_destroy(bl_Collider* p_collider) {
    // TODO: This is stinky. You know it is, when you abstract the pool into a data type fix this
    for(bl_u32 i = 0; i < BL_MAX_COLLIDERS; i++) {
        bl_Collider* p_c =  &_colliders[get_free_offset(_collider_use_flag)];
        if(p_c == p_collider) {
            _collider_use_flag = bl_clear_bit(_collider_use_flag, i);
            return;
        }
    }
}

static bl_bool _is_collision(bl_Collider* A, bl_Collider* B) {
    return
        A->p_entity->pos.x + A->info.box.offset.x >= B->p_entity->pos.x &&
        A->p_entity->pos.x <= B->p_entity->pos.x + B->info.box.offset.x &&
        A->p_entity->pos.y + A->info.box.offset.y >= B->p_entity->pos.y &&
        A->p_entity->pos.y <= B->p_entity->pos.y + B->info.box.offset.y;
}
