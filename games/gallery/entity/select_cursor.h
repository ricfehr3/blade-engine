#ifndef _SELECT_CURSOR_H_
#define _SELECT_CURSOR_H_

#include "bl_entity.h"
#include "bl_math.h"

typedef enum {
    SELECT_CURSOR_FPTR_COPY_INFO,
    SELECT_CURSOR_FPTR_FLIP_SPRITE,
    SELECT_CURSOR_FPTR_MAX,
} SELECT_CURSOR_FPTR;

bl_EntityInfo get_select_cursor_entity(void);

#endif // _SELECT_CURSOR_H_
