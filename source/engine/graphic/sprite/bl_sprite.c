#include "bl_sprite.h"
#include "bl_gba_image.h"

#ifdef BL_PLATFORM_GBA
#include "bl_gba_sprite.h"
#else
#error "Sorry, only GBA rn"
#endif

void bl_sprite_init(void) {
#ifdef BL_PLATFORM_GBA
    bl_gba_sprite_init();
#endif
}

bl_Sprite* bl_sprite_create(bl_Vec2D offset, bl_Vec2D* p_pos, bl_ImageType image_type) {
#ifdef BL_PLATFORM_GBA
    return bl_gba_sprite_create(offset, p_pos, image_type);
#endif
}

void bl_sprite_destroy(bl_Sprite* p_sprite) {
#ifdef BL_PLATFORM_GBA
    bl_gba_sprite_destroy(p_sprite);
#endif
}

void bl_sprite_flip(bl_Sprite* p_sprite) {
#ifdef BL_PLATFORM_GBA
    bl_gba_sprite_flip(p_sprite);
#endif
}

void bl_sprite_change_image(bl_Sprite* p_sprite, bl_ImageType image_type) {
#ifdef BL_PLATFORM_GBA
    bl_gba_sprite_change_image(p_sprite, image_type);
#endif
}

void bl_sprite_run(void) {
#ifdef BL_PLATFORM_GBA
    bl_gba_sprite_update();
#endif
}
