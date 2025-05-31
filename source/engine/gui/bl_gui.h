#ifndef _BL_GUI_H_
#define _BL_GUI_H_

#include "bl_common.h"
#include "bl_entity.h"
#include "bl_widget.h"

BL_MAKE_TYPED_FAT_POINTER(bl_GuiWidget);

BL_STRUCT bl_Gui {
    bl_GuiWidgetFatPtr p_widgets;
} bl_Gui;

bl_EntityInfo bl_gui_get_entity_info(void);
void bl_gui_hide(bl_bool hide);

#endif // _BL_GUI_H_
