#ifndef _GALLERY_H_
#define _GALLERY_H_

#include "bl_common.h"

#include "play_button_image.h"
#include "options_button_image.h"
#include "question_button_image.h"

#include "bird4bpp.h"
#include "bird8bpp.h"
#include "hotdog4bpp.h"
#include "hotdog8bpp.h"

BL_STRUCT GalleryImagePair {
    bl_u32 hi_res;
    bl_u32 low_res;
} GalleryImagePair;

#define BL_SPRITE_IMAGE_LIST                   \
    X(PLAY_BUTTON, play_button_image)          \
    X(OPTIONS_BUTTON, options_button_image)    \
    X(QUESTION_BUTTON, question_button_image)  \

#define BL_MAPPED_IMAGE_LIST                   \
    X(BIRD4BPP, bird4bpp, 4)                   \
    X(BIRD8BPP, bird8bpp, 8)                   \
    X(HOTDOG4BPP, hotdog4bpp, 4)               \
    X(HOTDOG8BPP, hotdog8bpp, 8)               \

#endif // _GALLERY_H_
