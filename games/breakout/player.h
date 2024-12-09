#ifndef _PLAYER_H_
#define _PLAYER_H_

#include "bl_entity.h"

void player_init_callback(bl_SpriteEntity* sprite_entity, bl_SpriteAttributes sprite_attributes);
void player_frame_update_callback(bl_SpriteEntity* sprite_entity);
void player_destroy_callback(bl_SpriteEntity* sprite_entity);

#endif // _PLAYER_H_
