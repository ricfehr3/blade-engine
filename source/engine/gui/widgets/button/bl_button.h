#ifndef _BL_BUTTON_H_
#define _BL_BUTTON_H_

#include "bl_common.h"
#include "bl_gba_image.h"
#include "bl_image.h"
#include "bl_math.h"
#include "bl_widget.h"

bl_GuiWidget* bl_button_get(
    bl_Vec2D pos,
    bl_ImageType sprite_image_type,
    bl_char* p_text,
    bl_FunctionPointer on_select);

#endif // _BL_BUTTON_H_
