#include "bl_widget.h"
#include "bl_sprite.h"

typedef struct {
    bl_GuiWidget widget;
    bl_bool in_use;
} bl_GuiWidgetEntry;

bl_GuiWidgetEntry _widgets[BL_MAX_GUI_WIDGETS] = {0};

static void bl_init_widget(bl_GuiWidget* p_widget);
static void bl_update_widget(bl_GuiWidget* p_widget);
static void bl_destroy_widget(bl_GuiWidget* p_widget);

bl_GuiWidget* bl_widget_get(
    bl_Vec2D pos,
    bl_bool has_sprite,
    bl_ImageType image_type,
    bl_char* p_text,
    bl_FunctionPointer on_update,
    bl_FunctionPointer on_select) {
    for(bl_u32 i = 0; i < BL_MAX_GUI_WIDGETS; i++) {
        if(!_widgets[i].in_use) {
            bl_GuiWidget* p_widget = &_widgets[i].widget;
            p_widget->pos = pos;
            p_widget->sprite_info.has_sprite = has_sprite;
            p_widget->sprite_info.image_type = image_type;
            p_widget->sprite_info.p_sprite = BL_NULL;
            p_widget->p_text = p_text;
            p_widget->update = on_update;
            p_widget->select = on_select;
            _widgets[i].in_use = bl_true;
            return p_widget;
        }
    }

    return BL_NULL;
}

static void bl_init_widget(bl_GuiWidget* p_widget) {
    if(p_widget->sprite_info.has_sprite) {
        p_widget->sprite_info.p_sprite =
            bl_sprite_create(
                p_widget->pos,
                p_widget->sprite_info.image_type);

        p_widget->sprite_info.p_sprite->render(p_widget->sprite_info.p_sprite);
    }
}

static void bl_update_widget(bl_GuiWidget* p_widget) {
    if(p_widget->sprite_info.has_sprite) {
        p_widget->sprite_info.p_sprite->set_position(p_widget->sprite_info.p_sprite, p_widget->pos);
        p_widget->update(BL_NULL);
    }
}

static void bl_destroy_widget(bl_GuiWidget* p_widget) {
    p_widget->sprite_info.p_sprite = BL_NULL;
    p_widget->update = BL_NULL;
    p_widget->select = BL_NULL;
    p_widget->p_text = BL_NULL;
    p_widget->sprite_info.has_sprite = bl_false;
    p_widget->sprite_info.image_type = 0;

    bl_sprite_destroy(p_widget->sprite_info.p_sprite);
}

void bl_widgets_init(void) {
    for(bl_u32 i = 0; i < BL_MAX_GUI_WIDGETS; i++) {
        if(_widgets[i].in_use) {
            bl_GuiWidget* p_widget = &_widgets[i].widget;
            bl_init_widget(p_widget);
        }
    }
}

void bl_widgets_update(void) {
    for(bl_u32 i = 0; i < BL_MAX_GUI_WIDGETS; i++) {
        if(_widgets[i].in_use) {
            bl_GuiWidget* p_widget = &_widgets[i].widget;
            bl_update_widget(p_widget);
        }
    }
}

void bl_widgets_destroy(void) {
    for(bl_u32 i = 0; i < BL_MAX_GUI_WIDGETS; i++) {
        if(_widgets[i].in_use) {
            bl_GuiWidget* p_widget = &_widgets[i].widget;
            bl_destroy_widget(p_widget);
            _widgets[i].in_use = bl_false;
        }
    }
}

void bl_widgets_hide(bl_bool hide) {
    for(bl_u32 i = 0; i < BL_MAX_GUI_WIDGETS; i++) {
        if(_widgets[i].in_use) {
            bl_GuiWidget* p_widget = &_widgets[i].widget;
            p_widget->sprite_info.p_sprite->hidden = hide;
        }
    }
}
