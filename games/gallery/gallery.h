#ifndef _GALLERY_H_
#define _GALLERY_H_

#include "bl_common.h"
#include "image_assets.h"

#include "play_button_image.h"
#include "options_button_image.h"
#include "question_button_image.h"

#include "bl_level.h"

//#include "play_button_image.h"
//#include "options_button_image.h"
//#include "question_button_image.h"

// take a list of images into the convert script, then use a shell script
// to put this all in a file to be included here that has the BL_MAPPED_IMAGE_LIST

/*
#include "bird4bpp.h"
#include "bird8bpp.h"
#include "hotdog4bpp.h"
#include "hotdog8bpp.h"
#include "linux4bpp.h"
#include "linux8bpp.h"
#include "bliss4bpp.h"
#include "bliss8bpp.h"
#include "gmconstruct4bpp.h"
#include "gmconstruct8bpp.h"
*/

/*
BL_STRUCT GalleryImagePair {
    bl_u32 hi_res;
    bl_u32 low_res;
} GalleryImagePair;
*/

#define BL_SPRITE_IMAGE_LIST                   \
    X(PLAY_BUTTON, play_button_image)          \
    X(OPTIONS_BUTTON, options_button_image)    \
    X(QUESTION_BUTTON, question_button_image)  \

/*
#define BL_MAPPED_IMAGE_LIST                   \
    X(BIRD4BPP, bird4bpp, 4)                   \
    X(BIRD8BPP, bird8bpp, 8)                   \
    X(HOTDOG4BPP, hotdog4bpp, 4)               \
    X(HOTDOG8BPP, hotdog8bpp, 8)               \
    X(LINUX4BPP, linux4bpp, 4)                 \
    X(LINUX8BPP, linux8bpp, 8)                 \
    X(BLISS4BPP, bliss4bpp, 4)                 \
    X(BLISS8BPP, bliss8bpp, 8)                 \
    X(GMCONSTRUCT4BPP, gmconstruct4bpp, 4)     \
    X(GMCONSTRUCT8BPP, gmconstruct8bpp, 8)     \
*/

BL_STRUCT galleryGamestate {
    bl_level pres;
    bl_level intro;
    bl_level menu;
} galleryGamestate;

galleryGamestate* getGameState(void);

#endif // _GALLERY_H_
