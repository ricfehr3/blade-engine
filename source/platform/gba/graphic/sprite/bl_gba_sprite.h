#ifndef _BL_GBA_SPRITE_H_
#define _BL_GBA_SPRITE_H_

#include "bl_image.h"
#include "bl_math.h"
#include "bl_sprite.h"

#define MAX_SPRITES 8

void bl_gba_sprite_init(void);
void bl_gba_sprite_update(void);
bl_Sprite* bl_gba_sprite_create(bl_Vec2D offset, bl_Vec2D* p_pos, bl_ImageType image_type);
void bl_gba_sprite_destroy(bl_Sprite* p_sprite);
void bl_gba_sprite_flip(bl_Sprite* p_sprite);
void bl_gba_sprite_change_image(bl_Sprite* p_sprite, bl_ImageType image_type);

#endif // _BL_GBA_SPRITE_H_
