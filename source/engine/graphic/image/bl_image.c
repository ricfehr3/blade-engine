#include "bl_image.h"

#ifdef BL_PLATFORM_GBA
#include "bl_gba.h"
#else
#error "Sorry, only GBA rn"
#endif

void bl_image_init(void) {
#ifdef BL_PLATFORM_GBA
    return bl_gba_init_images();
#endif
}

bl_Image* bl_image_create(bl_ImageType identifier) {
#ifdef BL_PLATFORM_GBA
    return bl_gba_image_create(identifier);
#endif
}

void bl_image_destroy(bl_Image *p_image) {
#ifdef BL_PLATFORM_GBA
    return bl_gba_image_destroy(p_image);
#endif
}
