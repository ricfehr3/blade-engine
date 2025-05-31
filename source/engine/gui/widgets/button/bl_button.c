#include "bl_button.h"

static void _update(void* p_ctx);
static void _update(void* p_ctx) {

}

bl_GuiWidget* bl_button_get(
    bl_Vec2D pos,
    bl_ImageType sprite_image_type,
    bl_char* p_text,
    bl_FunctionPointer on_select) {
    return bl_widget_get(
        pos,
        bl_true,
        sprite_image_type,
        p_text,
        _update,
        on_select);
}
