/**
 * @file bl_sprite.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief Blade game engine sprite file
 */

#ifndef _BL_SPRITE_H_
#define _BL_SPRITE_H_

#include "bl_math.h"
#include "bl_image.h"

// for just the sprite
// TODO: document this
typedef struct bl_SpriteInfoPlatform bl_SpriteInfoPlatform;
typedef bl_SpriteInfoPlatform* bl_SpriteInfoPlatformPtr;

typedef struct bl_Sprite bl_Sprite;

typedef struct bl_Sprite {
    bl_Vec2D pos;
    bl_s32 width, height;
    bl_Image* p_image;

    void* p_platform_data; // Opaque pointer to platform specific data.

    void (*render)(bl_Sprite* p_sprite);
    void (*update)(bl_Sprite* p_sprite);
    void (*set_position)(bl_Sprite* p_sprite, bl_Vec2D pos);
} bl_Sprite;

bl_Sprite* bl_sprite_create(bl_Vec2D pos, bl_ImageType image_type);
void bl_sprite_destroy(bl_Sprite* p_sprite);

typedef bl_Sprite* bl_SpritePtr;


void bl_sprite_init(void);
void bl_sprite_run(void);

#endif // _BL_SPRITE_H_
