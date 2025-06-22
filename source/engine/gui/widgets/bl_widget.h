#ifndef _BL_WIDGET_H_
#define _BL_WIDGET_H_

#define BL_MAX_GUI_WIDGETS 32

// TODO: Why do I need this to give a full type to bl_ImageType?
#include "bl_entity.h"
#include "bl_common.h"
#include "bl_image.h"
#include "bl_math.h"
#include "bl_sprite.h"

typedef enum {
    BL_GUI_WIDGET_TYPE_BUTTON,
    BL_GUI_WIDGET_TYPE_MAX,
} bl_GuiWidgetType;

BL_STRUCT bl_GuiWidgetAnimationInfo {
    bl_Vec2D origin;
    bl_fixed sine_angle;
    bl_u32 distance_px;
    bl_u32 speed;
    bl_bool has_animation;
} bl_GuiWidgetAnimationInfo;

BL_STRUCT bl_GuiWidgetSpriteInfo {
    /** Optional Sprite*/
    bl_Sprite* p_sprite;
    /** Only valid if there is a sprite */
    //bl_ImageType image_type; // TODO, don't need this. It decouples the actual image pointer in the sprite pointer from this info.
    /** Flag cuz has sprite */
    //bl_bool has_sprite;
} bl_GuiWidgetSpriteInfo;

BL_STRUCT bl_GuiWidget {
    /** Widget Position on Screen */
    bl_Vec2D pos;

    bl_GuiWidgetSpriteInfo sprite_info;

    /** Optional Text*/
    bl_char* p_text;

    bl_FunctionPointer update;
    bl_FunctionPointer select;

    bl_GuiWidgetAnimationInfo animation_info;
} bl_GuiWidget;

BL_STRUCT bl_GuiWidgetInitInfo {
    bl_Vec2D pos;
    bl_bool has_sprite;
    bl_ImageType image_type;
    bl_char* p_text;
    bl_FunctionPointer on_update;
    bl_FunctionPointer on_select;
    bl_GuiWidgetAnimationInfo animation_info;
} bl_GuiWidgetInitInfo;

bl_GuiWidget* bl_widget_get(bl_GuiWidgetInitInfo info);

void bl_widgets_init(void);
void bl_widgets_update(void);
void bl_widgets_destroy(void);
void bl_widgets_hide(bl_bool hide);

#endif /* _BL_WIDGET_H_ */
