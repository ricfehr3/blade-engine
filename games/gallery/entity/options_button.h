#ifndef _OPTIONS_BUTTON_H_
#define _OPTIONS_BUTTON_H_

#include "bl_entity.h"

typedef enum {
    OPTIONS_BUTTON_FPTR_BUTTON_INFO,
    OPTIONS_BUTTON_FPTR_SELECT,
    OPTIONS_BUTTON_FPTR_MAX,
} OPTIONS_BUTTON_FPTR;

bl_EntityInfo get_options_button_entity(void);

#endif // _OPTIONS_BUTTON_H_
