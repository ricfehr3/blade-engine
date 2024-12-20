#include "bl_gba.h"
#include "player.h"

#include "bl_input.h"
#include "bl_sprite.h"

void player_init_callback(bl_Entity* entity) {
    /*
    entity->sprite_type = BL_SPRITE_DEMON;
    entity->visible = bl_true;
    entity->type = BL_ENTITY_PLAYER;

    entity->screen_pos.x = BL_SCREEN_WIDTH / 2;
    entity->screen_pos.y = BL_SCREEN_HEIGHT / 2;
    */
}

// TODO: fix the sprites here or wherever
void player_frame_update_callback(bl_Entity* entity) {
    /*
    entity->screen_pos.x += bl_key_tri_horz();
    entity->screen_pos.y += bl_key_tri_vert();

    obj_set_pos(
        bl_sprite_get(entity->sprite_type)->attribute,
        entity->screen_pos.x,
        entity->screen_pos.y);
    */
}

void player_destroy_callback(bl_Entity* entity) {

}
