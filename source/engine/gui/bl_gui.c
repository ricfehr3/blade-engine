#include "bl_gui.h"
#include "bl_common.h"
#include "bl_widget.h"

bl_Gui _gui;

static void _init(bl_Entity* p_entity) {
    bl_widgets_init();
}

static void _update(bl_Entity* p_entity) {
    bl_widgets_update();
}

static void _destroy(bl_Entity* p_entity) {
    bl_widgets_destroy();
}

static bl_EntityInfo _gui_callback_info = {
    .init_cb = _init,
    .frame_update_cb = _update,
    .destroy_cb = _destroy,
};

bl_EntityInfo bl_gui_get_entity_info() {
    return _gui_callback_info;
}

void bl_gui_hide(bl_bool hide) {
    bl_widgets_hide(hide);
}
