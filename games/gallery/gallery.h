#ifndef _GALLERY_H_
#define _GALLERY_H_

#include "play_button_image.h"
#include "options_button_image.h"
#include "question_button_image.h"

#include "bird.h"
#include "hotdog.h"

#define BL_SPRITE_IMAGE_LIST                   \
    X(PLAY_BUTTON, play_button_image)          \
    X(OPTIONS_BUTTON, options_button_image)    \
    X(QUESTION_BUTTON, question_button_image)  \

#define BL_MAPPED_IMAGE_LIST                   \
    X(BIRD, bird, 8)                         \
    X(HOTDOG, hotdog, 8)                       \

#endif // _GALLERY_H_
