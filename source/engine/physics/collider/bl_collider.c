#include "bl_collider.h"
#include "bl_entity.h"
#include "bl_sin_cos_lookup.h"

static bl_bool _is_collision(bl_Entity* A, bl_Entity* B);

void bl_collision_init(void) {

}

void bl_collider_update(bl_Entity* p_entities, bl_u32 len) {
    for(int i = 0; i < len; i++) {
        if(!p_entities[i].p_collider) continue;
        for(int j = len; j >= i + 1; j--) {
            if(!p_entities[j].p_collider) continue;
            if(_is_collision(&p_entities[i], &p_entities[j])) {
                if(p_entities[i].p_collider->on_collision_callback) {
                    p_entities[i].p_collider->on_collision_callback(&p_entities[i], &p_entities[j]);
                }
                if(p_entities[j].p_collider->on_collision_callback) {
                    p_entities[j].p_collider->on_collision_callback(&p_entities[j], &p_entities[i]);
                }
            }
        }
    }
}

static bl_bool _is_collision(bl_Entity* A, bl_Entity* B) {
    return
        A->pos.x + A->p_collider->info.box.offset.x >= B->pos.x &&
        A->pos.x <= B->pos.x + B->p_collider->info.box.offset.x &&
        A->pos.y + A->p_collider->info.box.offset.y >= B->pos.y &&
        A->pos.y <= B->pos.y + B->p_collider->info.box.offset.y;
}
