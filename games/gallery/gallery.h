#ifndef _GALLERY_H_
#define _GALLERY_H_

#include "bl_common.h"
#include "image_assets.h"

#include "play_button_image.h"
#include "options_button_image.h"
#include "question_button_image.h"
#include "select_cursor_image.h"
#include "select_cursor_image_2.h"
#include "select_cursor_image_3.h"
#include "presentation_instructions.h"
#include "theme_icon.h"
#include "sound_on.h"
#include "sound_off.h"
#include "cursor_option_icon.h"
#include "theme_a_icon.h"
#include "theme_b_icon.h"
#include "theme_c_icon.h"

#include "bl_level.h"

#define BL_SPRITE_IMAGE_LIST                                         \
    X(PLAY_BUTTON, play_button_image)                                \
    X(OPTIONS_BUTTON, options_button_image)                          \
    X(QUESTION_BUTTON, question_button_image)                        \
    X(SELECT_CURSOR, select_cursor_image)                            \
    X(SELECT_CURSOR_2, select_cursor_image_2)                        \
    X(SELECT_CURSOR_3, select_cursor_image_3)                        \
    X(PRESENTATION_INSTRUCTIONS, presentation_instructions)          \
    X(SOUND_ON, sound_on)                                            \
    X(SOUND_OFF, sound_off)                                          \
    X(CURSOR_OPTION_ICON, cursor_option_icon)                        \
    X(THEME_A_ICON, theme_a_icon)                                    \
    X(THEME_B_ICON, theme_b_icon)                                    \
    X(THEME_C_ICON, theme_c_icon)                                    \

typedef enum {
    GALLERY_CURSOR_FINGER,
    GALLERY_CURSOR_FROG,
    GALLERY_CURSOR_FOOT,
    GALLERY_CURSOR_MAX,
} galleryCursor;

typedef enum {
    GALLERY_THEME_A,
    GALLERY_THEME_B,
    //GALLERY_THEME_C,
    GALLERY_THEME_MAX,
} galleryTheme;

BL_STRUCT galleryGamestate {
    bl_level pres;
    bl_level intro;
    bl_level menu;
    bl_level about;
    bl_level options;
    bl_bool sound;
    galleryCursor cursor;
    galleryTheme theme;
} galleryGamestate;

galleryGamestate* getGameState(void);

#endif // _GALLERY_H_
