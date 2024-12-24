/**
 * @file bl_sprite.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief Blade game engine sprite file
 */

#ifndef _BL_SPRITE_H_
#define _BL_SPRITE_H_

typedef enum {
    #ifdef BL_SPRITE_LIST
    #define X(name, x) BL_SPRITE_##name ,
    BL_SPRITE_LIST
    #undef X
    #else
    #warning "BL_SPRITE_LIST is not defined!"
    #endif
    BL_SPRITE_EMPTY,
    BL_SPRITE_TYPES_MAX,
} bl_SpriteType;

typedef struct bl_Sprite bl_Sprite;

void bl_sprite_init(void);
void bl_sprite_load(bl_SpriteType type);
bl_Sprite* bl_sprite_get(bl_SpriteType type);
void bl_sprite_run(void);

#endif // _BL_SPRITE_H_
