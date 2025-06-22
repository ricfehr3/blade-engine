#include "bl_widget.h"
#include "bl_sprite.h"
#include "bl_sin_cos_lookup.h"

typedef struct {
    bl_GuiWidget widget;
    bl_bool in_use;
} bl_GuiWidgetEntry;

bl_GuiWidgetEntry _widgets[BL_MAX_GUI_WIDGETS] = {0};

static void bl_init_widget(bl_GuiWidget* p_widget);
static void bl_update_widget(bl_GuiWidget* p_widget);
static void bl_destroy_widget(bl_GuiWidget* p_widget);

bl_GuiWidget* bl_widget_get(bl_GuiWidgetInitInfo info) {
    for(bl_u32 i = 0; i < BL_MAX_GUI_WIDGETS; i++) {
        if(!_widgets[i].in_use) {
            bl_GuiWidget* p_widget = &_widgets[i].widget;
            p_widget->pos = info.pos;
            if(info.has_sprite) {
                p_widget->sprite_info.p_sprite = bl_sprite_create(p_widget->pos, info.image_type);
            }
            p_widget->p_text = info.p_text;
            p_widget->update = info.on_update;
            p_widget->select = info.on_select;
            p_widget->animation_info = info.animation_info;
            _widgets[i].in_use = bl_true;
            return p_widget;
        }
    }

    return BL_NULL;
}

static void bl_init_widget(bl_GuiWidget* p_widget) {
    /*
    if(p_widget->sprite_info.has_sprite) {
        p_widget->sprite_info.p_sprite =
            bl_sprite_create(
                p_widget->pos,
                p_widget->sprite_info.image_type);

        p_widget->sprite_info.p_sprite->render(p_widget->sprite_info.p_sprite);
    }
    */
    if(p_widget->sprite_info.p_sprite) {
        p_widget->sprite_info.p_sprite->render(p_widget->sprite_info.p_sprite);
    }
}

static inline bl_fixed _calculate_y_offset(bl_GuiWidgetAnimationInfo* p_animation_info) {
    return
        bl_sin_lut(BL_FIXED_TO_INT(p_animation_info->speed * p_animation_info->sine_angle++))
            * p_animation_info->distance_px;
}

static void bl_update_widget(bl_GuiWidget* p_widget) {
    if(p_widget->animation_info.has_animation)  {
        //p_widget->animation_info
        bl_fixed offset_y = _calculate_y_offset(&p_widget->animation_info);
        p_widget->pos.x = BL_INT_TO_FIXED(p_widget->animation_info.origin.x);
        p_widget->pos.y = BL_INT_TO_FIXED(p_widget->animation_info.origin.y) + offset_y;
    }

    if(p_widget->sprite_info.p_sprite) {
        p_widget->sprite_info.p_sprite->set_position(p_widget->sprite_info.p_sprite, bl_vec2d_fixed_to_int(p_widget->pos));
    }


    if(p_widget->update) {
        p_widget->update(BL_NULL);
    }
}

static void bl_destroy_widget(bl_GuiWidget* p_widget) {
    p_widget->update = BL_NULL;
    p_widget->select = BL_NULL;
    p_widget->p_text = BL_NULL;

    bl_sprite_destroy(p_widget->sprite_info.p_sprite);

    p_widget->sprite_info.p_sprite = BL_NULL;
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
