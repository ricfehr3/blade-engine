#ifndef _QUESTION_BUTTON_H_
#define _QUESTION_BUTTON_H_

#include "bl_entity.h"

typedef enum {
    QUESTION_BUTTON_FPTR_BUTTON_INFO,
    QUESTION_BUTTON_FPTR_SELECT,
    QUESTION_BUTTON_FPTR_MAX,
} QUESTION_BUTTON_FPTR;

bl_EntityInfo get_question_button_entity(void);

#endif // _QUESTION_BUTTON_H_
