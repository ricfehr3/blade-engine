#include "gallery_image.h"
#include "bl_collider.h"
#include "bl_common.h"
#include "bl_event.h"
#include "bl_gba.h"
#include "bl_gba_image.h"
#include "bl_image.h"
#include "bl_timer.h"
#include "gallery.h"
#include "tonc_memmap.h"

static void _gallery_image_init_callback(bl_Entity* p_entity);
static void _gallery_image_frame_update_callback(bl_Entity* p_entity);
static void _general_image_frame_exit_callback(bl_Entity* p_entity);
static void _presentation_timer_callback(void* p_context);
static void _transition_timer_callback(void* p_context);
static void _display_next_picture(void);

static bl_FrameTimer* _p_presentation_timer;
static bl_FrameTimer* _p_transition_timer;
static bl_Image* _p_image_current;
static bl_Image* _p_image_next;
static bl_ImageType _current_image_pair = 0; // TODO: maybe make this it's own "first image" variable

// make a generic state machine
// have X macro of states passed into macro that makes this with
// the functions to handle the stuff too. Then register callbacks of
// the state transition. I guess you could choose to register multiple
// or just one per? Also have it make events to trigger transitions


typedef enum {
    GALLERY_STATE_PRESENTING,
    GALLERY_STATE_TRANSITIONING,
    GALLERY_STATE_MAX,
} GalleryState;

static GalleryState _current_gallery_state = GALLERY_STATE_PRESENTING;

BL_STRUCT StateMachineCallbacks {
    bl_GeneralCallback on_entry;
    bl_GeneralCallback on_exit;
} StateMachineCallbacks;

#define IMAGE_PAIR_NUM 2
static GalleryImagePair _image_pairs[IMAGE_PAIR_NUM] = { // TODO: get this number from somewhere sensible
    {
        .hi_res = BL_IMAGE_HOTDOG8BPP,
        .low_res = BL_IMAGE_HOTDOG4BPP
    },
    {
        .hi_res = BL_IMAGE_BIRD8BPP,
        .low_res = BL_IMAGE_BIRD4BPP
    },
};

static void _on_enter_presenting(void* context) {
    //bl_image_destroy(_p_image_current);
    REG_BG0HOFS = 0;

    _p_image_current = bl_image_create(_image_pairs[_current_image_pair].hi_res);
    _p_image_current->img_load(_p_image_current);

    bl_frame_timer_restart(_p_presentation_timer);
}

static void _on_exit_presenting(void* context) {
    bl_image_destroy(_p_image_current);
    bl_frame_timer_stop(_p_presentation_timer);
}

static void _on_enter_transitioning(void* context) {
    _p_image_current = bl_image_create(_image_pairs[_current_image_pair].low_res);
    _p_image_current->img_load(_p_image_current);

    _p_image_next = bl_image_create(_image_pairs[(_current_image_pair + 1) % IMAGE_PAIR_NUM].low_res);
    _p_image_next->img_load(_p_image_next);


    bl_frame_timer_restart(_p_transition_timer);
    // display 4bpp version of current one
    // load 4bpp version of next one too but don't display it
    // control moving screen to left
    //     start a function that has a timer that moves the screen at iterated chunks
    // load chunks in ahead of time
    // unload the low resolution ones then enter presenting state to show high res
    // update current picture num and shit
}

static void _on_exit_transitioning(void* context) {
    bl_frame_timer_stop(_p_transition_timer);
    bl_image_destroy(_p_image_current);
    bl_image_destroy(_p_image_next);
}

static const StateMachineCallbacks GalleryPresentingCbs = {
    .on_entry = _on_enter_presenting,
    .on_exit = _on_exit_presenting,
};

static const StateMachineCallbacks GalleryTransitioningCbs = {
    .on_entry = _on_enter_transitioning,
    .on_exit =_on_exit_transitioning,
};

static const StateMachineCallbacks GalleryStateMachine[GALLERY_STATE_MAX] = {
    GalleryPresentingCbs,
    GalleryTransitioningCbs,
};

static void _set_gallery_state_event_handler(const bl_Event* p_event) {
    GalleryState next_state = p_event->param1.integer;

    if(next_state == _current_gallery_state) return;

    GalleryStateMachine[_current_gallery_state].on_exit(BL_NULL);
    GalleryStateMachine[next_state].on_entry(BL_NULL);
    _current_gallery_state = next_state;
}

static void _gallery_image_init_callback(bl_Entity* p_entity) {
    _p_presentation_timer = bl_frame_timer_get(180, _presentation_timer_callback, BL_NULL);
    _p_transition_timer = bl_frame_timer_get(1, _transition_timer_callback, BL_NULL);

    bl_register_event_handler(BL_EVENT_TYPE_SET_GALLERY_STATE, _set_gallery_state_event_handler);

    _current_gallery_state = GALLERY_STATE_PRESENTING;
    GalleryStateMachine[_current_gallery_state].on_entry(BL_NULL);
}

static void _presentation_timer_callback(void* p_context) {
    bl_Event change_state_event = {
        .type = BL_EVENT_TYPE_SET_GALLERY_STATE,
        .param1.integer = GALLERY_STATE_TRANSITIONING,
    };
    bl_push_event(change_state_event);
    //bl_frame_timer_restart(_p_transition_timer);
}

static void _transition_timer_callback(void* p_context) {
    static u32 h_offset = 0;
    //h_offset = (h_offset + 1) % BL_SCREEN_WIDTH;
    h_offset++;
    h_offset++;
    h_offset++;
    h_offset++;

    if(h_offset > 260) {
        h_offset = 0;

        _current_image_pair = (_current_image_pair + 1) % IMAGE_PAIR_NUM;

        bl_Event change_state_event = {
            .type = BL_EVENT_TYPE_SET_GALLERY_STATE,
            .param1.integer = GALLERY_STATE_PRESENTING,
        };
        bl_push_event(change_state_event);

        return;
    };

    // TODO: MAKE THIS GENERIC NOT GBA SPECIFIC
    REG_BG0HOFS = h_offset;

    bl_frame_timer_restart(_p_transition_timer);
}

static void _display_next_picture(void) {
    static bl_u32 current_picture = 0;
    const bl_u32 num_pictures = 4;

    static bl_u32 image_map[4] = {
        BL_IMAGE_BIRD8BPP,
        BL_IMAGE_BIRD4BPP,
        BL_IMAGE_HOTDOG4BPP,
        BL_IMAGE_HOTDOG8BPP,
    };

    current_picture = (current_picture + 1) % num_pictures;

    bl_image_destroy(_p_image_current);

    _p_image_current = bl_image_create(image_map[current_picture]);

    _p_image_current->img_load(_p_image_current);
}

static void _gallery_image_frame_update_callback(bl_Entity* p_entity) {
    switch (_current_gallery_state) {
        case GALLERY_STATE_PRESENTING:
            break;
        case GALLERY_STATE_TRANSITIONING:
            break;
        default:
            break;
    }
}

static void _gallery_image_frame_exit_callback(bl_Entity* p_entity) {
    bl_frame_timer_delete(_p_presentation_timer);
    bl_frame_timer_delete(_p_transition_timer);
}

static bl_EntityCallbackInfo _gallery_image_callback_info = {
    .init_cb = _gallery_image_init_callback,
    .frame_update_cb = _gallery_image_frame_update_callback,
    .destroy_cb = _gallery_image_frame_exit_callback,
};

bl_EntityCallbackInfo get_gallery_image_entity_callbacks(void) {
    return _gallery_image_callback_info;
}
