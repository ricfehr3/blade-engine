#include "bl_collision.h"
#include "bl_entity.h"
#include "bl_sin_cos_lookup.h"

static bl_bool _is_collision(bl_Entity* A, bl_Entity* B);

void bl_collision_init(void) {

}

void bl_collision_frame(bl_Entity* p_entities, bl_u32 len) {
    for(int i = 0; i < len; i++) {
        for(int j = 0; j < len; j++) {
            if(!p_entities[i].p_collision_info ||
               !p_entities[j].p_collision_info ||
               i == j) {
                continue;
            }
            // FIXME: this sucks!!!
            // first off it will detect the collision twice in this double loop
            // right now it will call it once per the i'th entity, passing itself
            // to the callback first. That's why I only call the first handler
            // since it will just run the second eventually. This could be way better.
            if(_is_collision(&p_entities[i], &p_entities[j])) {
                if(p_entities[i].p_collision_info->on_collision_callback) {
                    p_entities[i].p_collision_info->on_collision_callback(&p_entities[i], &p_entities[j]);
                }
            }
        }
    }
}

static bl_bool _is_collision(bl_Entity* A, bl_Entity* B) {
    return
        A->pos.x + A->p_collision_info->collision_boundry_offset.x * BL_SCALE_FACTOR >= B->pos.x &&
        A->pos.x <= B->pos.x + B->p_collision_info->collision_boundry_offset.x * BL_SCALE_FACTOR &&
        A->pos.y + A->p_collision_info->collision_boundry_offset.y * BL_SCALE_FACTOR >= B->pos.y &&
        A->pos.y <= B->pos.y + B->p_collision_info->collision_boundry_offset.y * BL_SCALE_FACTOR;
}
