#include "gallery_image.h"
#include "bl_event.h"
#include "bl_image.h"
#include "bl_timer.h"

static void _gallery_image_init_callback(bl_Entity* p_entity);
static void _gallery_image_frame_update_callback(bl_Entity* p_entity);
static void _timer_callback(void* p_context);
static void _display_next_picture(void);

static bl_FrameTimer* _p_timer;
static bl_Image* _p_image;

static void _gallery_image_init_callback(bl_Entity* p_entity) {
    _p_image = bl_image_create(BL_IMAGE_BIRD);
    _p_image->img_load(_p_image);

    _p_timer = bl_frame_timer_get(60, _timer_callback, NULL);
    bl_frame_timer_start(_p_timer);
}

static void _timer_callback(void* p_context) {
    _display_next_picture();
    bl_frame_timer_restart(_p_timer);
}

static void _display_next_picture(void) {
    static bl_u32 current_picture = 0;
    const bl_u32 max_pictures = 2;
    current_picture = (current_picture + 1) % max_pictures;

    bl_image_destroy(_p_image);

    if(current_picture == 0) {
        _p_image = bl_image_create(BL_IMAGE_BIRD);
    } else if(current_picture == 1) {
        _p_image = bl_image_create(BL_IMAGE_HOTDOG);
    }
    _p_image->img_load(_p_image);
}

static void _gallery_image_frame_update_callback(bl_Entity* p_entity) {

}

static bl_EntityCallbackInfo _gallery_image_callback_info = {
    .init_cb = _gallery_image_init_callback,
    .frame_update_cb = _gallery_image_frame_update_callback,
    .destroy_cb = BL_NULL,
};

bl_EntityCallbackInfo get_gallery_image_entity_callbacks(void) {
    return _gallery_image_callback_info;
}
