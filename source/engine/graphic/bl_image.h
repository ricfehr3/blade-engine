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
 * @brief Platform specific info, to be described later in platform
 * definition file
 */
typedef struct bl_ImageInfoPlatform bl_ImageInfoPlatform;

/**
 * @brief Pretty pointer type to @ref bl_ImageInfoPlatform
 */
typedef struct bl_ImageInfoPlatform* bl_ImageInfoPlatformPtr;

/**
 * @brief Blade image info.
 */
typedef struct bl_ImageInfo {

    bl_Vec2D size; /** Size in pixels of image */
    bl_ImageInfoPlatformPtr p_platform_info; /** Pointer to platform specific scruct with info for images */
} bl_ImageInfo;

/**
 * @brief Pretty pointer type to @ref bl_ImageInfo
 */
typedef bl_ImageInfo* bl_ImageInfoPtr;

/**
 * @brief Load an image
 * @param[in] p_info: pointer to image info
 */
void bl_image_load(bl_ImageInfoPtr p_info);

/**
 * @brief Load an image, platform specific. Not implemented by default.
 * Must be implemented in the platform layer.
 * @param[in] p_info: pointer to image info
 */
void bl_platform_image_load(bl_ImageInfoPlatformPtr p_info);

#endif // _BL_IMAGE_H_
