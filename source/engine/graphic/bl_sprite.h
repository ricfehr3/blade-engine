/**
 * @file bl_sprite.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief Blade game engine sprite file
 */

#ifndef _BL_SPRITE_H_
#define _BL_SPRITE_H_

#include "bl_math.h"

// for just the sprite
typedef struct bl_SpriteInfoPlatform bl_SpriteInfoPlatform;
typedef bl_SpriteInfoPlatform* bl_SpriteInfoPlatformPtr;

typedef struct {
    bl_SpriteInfoPlatformPtr p_platform_info;
} bl_Sprite;

typedef struct {
    bl_s32 x, y;
    bl_s32 width, height;
    void* platform_data; // Opaque pointer to platform specific data.

    void (*render)(struct bl_SpriteNew* p_sprite);
    void (*update)(struct bl_SpriteNew* p_sprite);
    void (*set_position)(struct bl_SpriteNew* p_sprite, bl_s32 x, bl_s32 y);
} bl_SpriteNew;

bl_SpriteNew* bl_sprite_create(bl_s32 width, bl_s32 height);
void bl_sprite_destroy(bl_SpriteNew* p_sprite);

typedef bl_Sprite* bl_SpritePtr;


void bl_sprite_system_init(void);
void bl_sprite_system_platform_init(void);

void bl_sprite_init(void);
void bl_sprite_load(bl_SpritePtr p_sprite, bl_Vec2D position);
void bl_sprite_move(bl_SpritePtr p_sprite, bl_Vec2D position);
void bl_sprite_run(void);

#endif // _BL_SPRITE_H_
