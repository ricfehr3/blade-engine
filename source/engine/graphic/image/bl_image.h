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

/**
 * Enumeration of enums to image types. This enum is meant to be overrided per game.
 * The offset of the enum determines the image and the platform layer will handle the
 * actual data
 */
typedef enum bl_ImageType bl_ImageType;
typedef struct bl_Image bl_Image;

/**
 * @brief Blade Image Type. Provides an interface for images with an opaque pointer
 * for platform specific data
 */
BL_STRUCT bl_Image {
    /** Pointer to platform specific data (opaque for developers) */
    void* p_platform_data;

    /** Function pointer for swapping palettes. Overridden at platform level*/
    void (*img_pal_load)(bl_Image *p_image, void* p_palette, bl_u32 offset);
    /** Function pointer for loading an image. Overridden at platform level*/
    void (*img_load)(bl_Image *p_image);
    /** Function pointer for unloading an image. Overridden at platform level*/
    void (*img_unload)(bl_Image *p_image);

    /** Render Priority*/
    bl_u32 prio;
} bl_Image;

/**
 * @brief Initialize blade images
 */
void bl_image_init(void);

/**
 * @brief Create an image and get a pointer to the implementation
 * @param[in] identifier: Identifier of image in the game specific implementation of @ref bl_ImageType
 * @return: A valid pointer if memory is available. BL_NULL otherwise.
 */
bl_Image* bl_image_create(bl_ImageType identifier);

/**
 * @brief Destroy an image, fucking demolish it.
 * @param[in] p_image: Valid pointer to the image to be destroyed.
 */
void bl_image_destroy(bl_Image *p_image);

#endif // _BL_IMAGE_H_
