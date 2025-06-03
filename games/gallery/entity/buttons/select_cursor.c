#include "select_cursor.h"
#include "bl_common.h"
#include "bl_gba_image.h"
#include "bl_math.h"
#include "bl_sprite.h"
#include "button_generic.h"
#include "gallery.h"

#define SELECT_CURSOR_X BL_INT_TO_FIXED(45)
#define SELECT_CURSOR_Y BL_INT_TO_FIXED(15)

static GenericButtonInfo _select_cursor_info;
static const bl_fixed _select_cursor_speed = BL_FIXED_SCALE_FACTOR * 2;
static const bl_u32 _select_cursor_distance_px = 5;

static void _select_cursor_init_callback(bl_Entity* p_entity);
static void _select_cursor_frame_update_callback(bl_Entity* p_entity);
static void _select_cursor_destroy_callback(bl_Entity* p_entity);

static void _select_cursor_init_callback(bl_Entity* p_entity) {
    bl_Vec2D button_origin = bl_vec2d_create(SELECT_CURSOR_X, SELECT_CURSOR_Y);
    bl_ImageType cursor_image;
    switch(getGameState()->cursor) {
        case GALLERY_CURSOR_FINGER:
            cursor_image = BL_IMAGE_SELECT_CURSOR;
            break;
        case GALLERY_CURSOR_FROG:
            cursor_image = BL_IMAGE_SELECT_CURSOR_2;
            break;
        case GALLERY_CURSOR_FOOT:
            cursor_image = BL_IMAGE_SELECT_CURSOR_3;
            break;
        default:
            break;
    }

    _select_cursor_info = button_generic_init(p_entity,
                                              button_origin,
                                              cursor_image,
                                              _select_cursor_speed,
                                              _select_cursor_distance_px);
}

static void _select_cursor_frame_update_callback(bl_Entity* p_entity) {
    button_generic_frame_update(&_select_cursor_info);
}

static void _select_cursor_destroy_callback(bl_Entity* p_entity) {
    button_generic_destroy(_select_cursor_info);
}

static void _select_cursor_copy_info(void* p_context) {
    GenericButtonInfo* p_info = (GenericButtonInfo*)p_context;
    _select_cursor_info.origin = p_info->origin;
    _select_cursor_info.move_info = p_info->move_info;
}

static void _select_cursor_flip_sprite(void* p_context) {
    bl_bool flip = *(bl_bool*)p_context;
    if(flip ^ _select_cursor_info.p_sprite->h_flip) {
        bl_sprite_flip(_select_cursor_info.p_sprite);
    }
}

bl_FunctionPointer p_fnct[SELECT_CURSOR_FPTR_MAX] = {
    _select_cursor_copy_info,
    _select_cursor_flip_sprite,
};

static bl_EntityInfo _select_cursor_callback_info = {
    .init_cb = _select_cursor_init_callback,
    .frame_update_cb = _select_cursor_frame_update_callback,
    .destroy_cb = _select_cursor_destroy_callback,
    .p_functions = p_fnct,
};

bl_EntityInfo get_select_cursor_entity(void) {
    return _select_cursor_callback_info;
}

