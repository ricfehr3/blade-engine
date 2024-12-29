/**
 * @file bl_image.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief File containing definitions and interfaces for working with images
 * in the blade engine
 */

#ifndef _BL_IMAGE_H_
#define _BL_IMAGE_H_

#include "bl_common.h"
#include "bl_math.h"

typedef enum bl_ImageType bl_ImageType;

typedef struct bl_Image bl_ImageNew;

typedef struct bl_Image {
    void* p_platform_data; // Pointer to platform specific data (opaque for developers)

    void (*bg_load)(bl_ImageNew *p_image);
    void (*bg_unload)(bl_ImageNew *p_image);
} bl_ImageNew;

bl_ImageNew* bl_image_create(bl_ImageType identifier);
void bl_image_destroy(bl_ImageNew *p_image);

#endif // _BL_IMAGE_H_
