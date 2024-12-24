#include "bl_image.h"

void bl_image_load(bl_ImageInfoPtr p_info) {
    bl_platform_image_load(p_info->p_platform_info);
}
