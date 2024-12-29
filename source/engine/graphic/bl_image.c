#include "bl_image.h"

#ifdef BL_PLATFORM_GBA
#include "bl_gba.h"
#else
#error "Sorry, only GBA rn"
#endif

bl_ImageNew* bl_image_create(bl_ImageType identifier) {
#ifdef BL_PLATFORM_GBA
    return bl_gba_image_create(identifier);
#else
#error "Sorry, only GBA rn"
#endif
}

void bl_image_destroy(bl_ImageNew *p_image) {

}
