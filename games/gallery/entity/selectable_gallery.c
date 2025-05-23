#include "selectable_gallery.h"
#include "bl_collider.h"
#include "bl_common.h"
#include "bl_event.h"
#include "bl_gba.h"
#include "bl_gba_image.h"
#include "bl_image.h"
#include "bl_input.h"
#include "bl_timer.h"
#include "gallery.h"
#include "tonc_memmap.h"

#include "image_pairs.h"

static void _gallery_image_init_callback(bl_Entity* p_entity);
static void _gallery_image_frame_update_callback(bl_Entity* p_entity);
static void _transition_timer_callback(void* p_context);

static bl_FrameTimer* _p_transition_timer;
static bl_Image* _p_image_current;
//static bl_Image* _p_image_next;
static bl_ImageType _current_image_pair = 0; // TODO: maybe make this it's own "first image" variable

typedef enum {
    TRANSITION_STATE_FADE_IN,
    TRANSITION_STATE_FADE_OUT,
    TRANSITION_STATE_MAX,
} TransitionState;

static TransitionState _current_transition_state = TRANSITION_STATE_FADE_IN;

static void _gallery_image_init_callback(bl_Entity* p_entity) {
    REG_BLDCNT= BLD_ALL | BLD_WHITE;

    _p_transition_timer = bl_frame_timer_get(1, _transition_timer_callback, BL_NULL);

    _p_image_current = bl_image_create(_image_pairs[_current_image_pair].hi_res);
    _p_image_current->img_load(_p_image_current);
}

// fade in/out depending on context "state"
static void _transition_timer_callback(void* p_context) {
    static u32 transition_blend = 0;
    static u32 scalar = 32; // gotta be bigger than 16, 0xf

    switch(_current_transition_state) {
        case TRANSITION_STATE_FADE_IN:
            transition_blend++;

            if(transition_blend >= scalar) {
                REG_BLDY = 0x0f;

                _p_image_current->img_unload(_p_image_current);

                _current_image_pair = (_current_image_pair + 1) % IMAGE_PAIR_NUM;

                _p_image_current = bl_image_create(_image_pairs[_current_image_pair].hi_res);
                _p_image_current->img_load(_p_image_current);

                _current_transition_state = TRANSITION_STATE_FADE_OUT;
            }

            bl_frame_timer_restart(_p_transition_timer);
            break;
        case TRANSITION_STATE_FADE_OUT:
            transition_blend--;

            if(transition_blend <= 0) {
                REG_BLDY = 0x00;
                _current_transition_state = TRANSITION_STATE_FADE_IN;
                break;
            }

            bl_frame_timer_restart(_p_transition_timer);
            break;
        default:
            break;
    }

    REG_BLDY = transition_blend / (scalar / 16);
}

static void _gallery_image_frame_update_callback(bl_Entity* p_entity) {
    //if(bl_key_hit(0)) { // key A
    if(bl_key_tri_horz() == 1) {
        bl_frame_timer_restart(_p_transition_timer);
    }
}

static void _gallery_image_frame_exit_callback(bl_Entity* p_entity) {
    bl_frame_timer_delete(_p_transition_timer);
}

static bl_EntityCallbackInfo _gallery_image_callback_info = {
    .init_cb = _gallery_image_init_callback,
    .frame_update_cb = _gallery_image_frame_update_callback,
    .destroy_cb = _gallery_image_frame_exit_callback,
};

bl_EntityCallbackInfo get_selectable_gallery_entity_callbacks(void) {
    return _gallery_image_callback_info;
}
