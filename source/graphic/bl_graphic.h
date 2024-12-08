#ifndef _BL_GRAPHIC_H_
#define _BL_GRAPHIC_H_

#include "bl_common.h"
#include "bl_math.h"

BL_STRUCT {
#ifdef BL_CUSTOM_SPRITE_ATTRIBUTES
    BL_CUSTOM_SPRITE_ATTRIBUTES
#else
    #warning "BL_CUSTOM_SPRITE_ATTRIBUTES is not defined! If you don't know what this means you are probably doing something wrong."
#endif
} bl_SpriteAttributes;

#endif // _BL_GRAPHIC_H_
