#ifndef _PLAY_BUTTON_H_
#define _PLAY_BUTTON_H_

#include "bl_entity.h"
#include "bl_math.h"

typedef enum {
    PLAY_BUTTON_FPTR_BUTTON_INFO,
    PLAY_BUTTON_FPTR_SELECT,
    PLAY_BUTTON_FPTR_MAX,
} PLAY_BUTTON_FPTR;

bl_EntityInfo get_play_button_entity_info(void);

#endif // _PLAY_BUTTON_H_
