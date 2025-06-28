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

static const bl_u32 _wait_frames_default = 120;
static bl_u32 _wait_frames;
static bl_u32 _image_count = 0;
static bl_u32 _image_count_max = 0;

static bl_FrameTimer* _p_transition_timer;
static bl_Image* _p_image_current;
//static bl_Image* _p_image_next;
static bl_ImageType _current_image_pair = 0; // TODO: maybe make this it's own "first image" variable
static bl_FrameTimer* _p_wait_timer;

typedef enum {
    TRANSITION_STATE_FADE_IN,
    TRANSITION_STATE_FADE_OUT,
    TRANSITION_STATE_MAX,
} TransitionState;

static TransitionState _current_transition_state = TRANSITION_STATE_FADE_IN;

static GalleryState _g_state;
static bl_bool _autoplay = bl_false;

static void _wait_timer_callback(void* p_context) {
    ((GalleryState*)_p_transition_timer->p_context)->direction = GALLERY_FORWARD;
    bl_frame_timer_restart(_p_transition_timer);
}

static void _gallery_image_init_callback(bl_Entity* p_entity) {
    _image_count = 0;
    _wait_frames = _wait_frames_default;
    _autoplay = bl_false;

    //REG_BLDCNT= BLD_ALL | BLD_WHITE;
    REG_BLDCNT= BLD_ALL | BLD_BLACK;

    _g_state.direction = GALLERY_BACKWARD;

    // passing as a context for fun, idk I could just use the static state but eh, lets try it
    _p_transition_timer = bl_frame_timer_get(1, _transition_timer_callback, &_g_state);

    _p_image_current = bl_image_create(_image_pairs[_current_image_pair].hi_res);
    _p_image_current->img_load(_p_image_current);

    _p_wait_timer = bl_frame_timer_get(_wait_frames, _wait_timer_callback, BL_NULL);
}

// fade in/out depending on context "state"
static void _transition_timer_callback(void* p_context) {
    static u32 transition_blend = 0;
    static u32 scalar = 32; // gotta be bigger than 16, 0xf

    GalleryState* p_state = (GalleryState*)p_context;

    switch(_current_transition_state) {
        case TRANSITION_STATE_FADE_IN:
            transition_blend++;

            if(transition_blend >= scalar) {
                REG_BLDY = 0xf;

                _p_image_current->img_unload(_p_image_current);

                // IDEA: maybe make an iterator that includes a range and it does
                // these checks for > 0 and stuff in it. need it a lot

                bl_ImageType _next_image_pair;

                if(p_state->direction == GALLERY_FORWARD) {
                    _next_image_pair = (_current_image_pair + 1) % IMAGE_PAIR_NUM;
                } else {
                    _next_image_pair = _current_image_pair == 0 ? IMAGE_PAIR_NUM - 1 : (_current_image_pair - 1);
                }

                _current_image_pair = _next_image_pair;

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

                bl_frame_timer_restart(_p_wait_timer);

                break;
            }

            bl_frame_timer_restart(_p_transition_timer);
            break;
        default:
            break;
    }

    REG_BLDY = transition_blend / (scalar / 16);
}

static void _gallery_image_selectable(void) {
    if(bl_key_tri_horz() == 1) {
        ((GalleryState*)_p_transition_timer->p_context)->direction = GALLERY_FORWARD;
        bl_frame_timer_restart(_p_transition_timer);
    } else if(bl_key_tri_horz() == -1) {
        ((GalleryState*)_p_transition_timer->p_context)->direction = GALLERY_BACKWARD;
        bl_frame_timer_restart(_p_transition_timer);
    }
}

static void _gallery_image_frame_update_callback(bl_Entity* p_entity) {
    if(!_autoplay) _gallery_image_selectable();
}

static void _gallery_image_frame_exit_callback(bl_Entity* p_entity) {
    bl_frame_timer_delete(_p_transition_timer);
    bl_frame_timer_delete(_p_wait_timer);
    _p_image_current->img_unload(_p_image_current);
    REG_BLDY = 0;
    _current_image_pair = 0;
}

static bl_EntityVTable _gallery_image_callback_info = {
    .init_cb = _gallery_image_init_callback,
    .frame_update_cb = _gallery_image_frame_update_callback,
    .destroy_cb = _gallery_image_frame_exit_callback,
};

bl_EntityVTable get_selectable_gallery_entity_callbacks(void) {
    return _gallery_image_callback_info;
}

void set_selectable_gallery_autoplay(bl_bool autoplay) {
    _autoplay = autoplay;
    if(autoplay) {
        bl_frame_timer_restart(_p_wait_timer);
    } else {
        bl_frame_timer_stop(_p_wait_timer);
    }
}

bl_bool get_selectable_gallery_auto(void) {
    return _autoplay;
}

void set_selectable_gallery_autoplay_wait_frames(bl_u32 frames) {
    _wait_frames = frames;

    bl_bool was_running = _p_wait_timer->is_running;

    bl_frame_timer_delete(_p_wait_timer);
    _p_wait_timer = bl_frame_timer_get(_wait_frames, _wait_timer_callback, BL_NULL);

    if(was_running) bl_frame_timer_restart(_p_wait_timer);
}

bl_u32 get_selectable_gallery_autoplay_wait_frames(void) {
    return _wait_frames;
}
