#include "player.h"

#include "bl_input.h"
#include "bl_sprite.h"

void player_init_callback(bl_Entity* entity) {
    entity->sprite_type = BL_SPRITE_DEMON;
    entity->visible = true;
    entity->type = BL_ENTITY_PLAYER;
}

// TODO: fix the sprites here or wherever
void player_frame_update_callback(bl_Entity* entity) {
    //entity->screen_pos.x += 1;

    //obj_set_pos(
        //bl_sprite_get(entity->sprite_type)->attribute,
        //0,
        //0);
        //entity->screen_pos.x,
        //entity->screen_pos.y);
}

void player_destroy_callback(bl_Entity* entity) {

}
