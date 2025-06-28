#include "gallery_intro.h"
#include "bl_collider.h"
#include "bl_common.h"
#include "bl_gba_image.h"
#include "bl_image.h"
#include "bl_timer.h"
#include "gallery.h"
#include "tonc_memmap.h"
#include "gallery.h"
#include "bl_game_state.h"

static void _gallery_intro_init_callback(bl_Entity* p_entity);
static void _gallery_intro_frame_update_callback(bl_Entity* p_entity);
static void _general_intro_frame_exit_callback(bl_Entity* p_entity);

static void _presentation_timer_callback(void* p_context);
static void _transition_timer_callback(void* p_context);
static void _wait_timer_callback(void* p_context);

static void _display_timer_callback(void* p_context);
static void _display_next_picture(void);

static bl_FrameTimer* _p_presentation_timer;
static bl_FrameTimer* _p_transition_timer;
static bl_FrameTimer* _p_wait_timer;
static bl_FrameTimer* _p_display_timer;
static bl_Image* _p_image_current;
static bl_Image* _p_image_next;
static bl_ImageType _current_image = BL_IMAGE_INTRO; // TODO: maybe make this it's own "first image" variable
static const bl_u32 _fade_scalar = 48;

static bl_u32 _dirty_image_count = 0;

static void enter_presenting(void) {
    _p_image_current = bl_image_create(_current_image);
    _p_image_current->img_load(_p_image_current);

    bl_frame_timer_restart(_p_wait_timer);
}

static void _gallery_image_init_callback(bl_Entity* p_entity) {
    REG_BLDCNT= BLD_ALL | BLD_BLACK;
    REG_BLDY = 0xF;

    _current_image = BL_IMAGE_INTRO;

    _p_presentation_timer = bl_frame_timer_get(1, _presentation_timer_callback, BL_NULL);
    _p_transition_timer = bl_frame_timer_get(1, _transition_timer_callback, BL_NULL);
    _p_wait_timer = bl_frame_timer_get(1, _wait_timer_callback, BL_NULL);
    _p_display_timer = bl_frame_timer_get(145, _display_timer_callback, BL_NULL);

    _p_image_current = bl_image_create(_current_image);
    _p_image_current->img_load(_p_image_current);
    bl_frame_timer_restart(_p_presentation_timer);
}

static void _presentation_timer_callback(void* p_context) {
    static u32 presentation_blend = _fade_scalar;
    presentation_blend--;

    if(presentation_blend <= 0) {
        presentation_blend = _fade_scalar;

        _current_image = _current_image + 1;

        REG_BLDY = 0;

        bl_frame_timer_restart(_p_display_timer);

        return;
    };

    REG_BLDY = presentation_blend / (_fade_scalar / 16);

    bl_frame_timer_restart(_p_presentation_timer);
}

static void _transition_timer_callback(void* p_context) {
    static u32 transition_blend = 0;
    transition_blend++;

    if(transition_blend > _fade_scalar) {
        REG_BLDY = 0xf;
        bl_image_destroy(_p_image_current);

        transition_blend = 0;

        bl_frame_timer_stop(_p_transition_timer);
        enter_presenting();

        if(++_dirty_image_count == 2) {
            galleryGamestate* p_gs = getGameState();
            bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->menu);
            REG_BLDY = 0x0;
            _dirty_image_count = 0;
        }

        return;
    };

    // TODO: MAKE THIS GENERIC NOT GBA SPECIFIC
    REG_BLDY = transition_blend / (_fade_scalar / 16);

    bl_frame_timer_restart(_p_transition_timer);
}

static void _wait_timer_callback(void* p_context) {
    bl_frame_timer_restart(_p_presentation_timer);
}

static void _display_timer_callback(void* p_context) {
    bl_frame_timer_stop(_p_presentation_timer);
    bl_frame_timer_restart(_p_transition_timer);
}

static void _gallery_image_frame_update_callback(bl_Entity* p_entity) {}

static void _gallery_image_frame_exit_callback(bl_Entity* p_entity) {
    bl_frame_timer_stop(_p_presentation_timer);
    bl_frame_timer_stop(_p_transition_timer);
    bl_frame_timer_stop(_p_wait_timer);
    bl_frame_timer_stop(_p_display_timer);

    bl_frame_timer_delete(_p_presentation_timer);
    bl_frame_timer_delete(_p_transition_timer);
    bl_frame_timer_delete(_p_wait_timer);
    bl_frame_timer_delete(_p_display_timer);

    _p_image_current->img_unload(_p_image_current);
}

static bl_EntityVTable _gallery_intro_callback_info = {
    .init_cb = _gallery_image_init_callback,
    .frame_update_cb = _gallery_image_frame_update_callback,
    .destroy_cb = _gallery_image_frame_exit_callback,
};

bl_EntityVTable get_gallery_intro_entity_callbacks(void) {
    return _gallery_intro_callback_info;
}
