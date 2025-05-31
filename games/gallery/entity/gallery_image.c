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
#include "gallery.h"
#include "bl_game_state.h"

#include "image_pairs.h"

static void _gallery_image_init_callback(bl_Entity* p_entity);
static void _gallery_image_frame_update_callback(bl_Entity* p_entity);
static void _general_image_frame_exit_callback(bl_Entity* p_entity);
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
static bl_ImageType _current_image_pair = BL_IMAGE_INTRO; // TODO: maybe make this it's own "first image" variable

static bl_u32 _dirty_image_count = 0;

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

static void _on_enter_presenting(void* context) {
    //bl_image_destroy(_p_image_current);
    //REG_BG0HOFS = 0;

    _p_image_current = bl_image_create(_current_image_pair);
    _p_image_current->img_load(_p_image_current);

    bl_frame_timer_restart(_p_wait_timer);
}

static void _on_exit_presenting(void* context) {
    //bl_image_destroy(_p_image_current);
    bl_frame_timer_stop(_p_presentation_timer);
}

static void _on_enter_transitioning(void* context) {
    bl_frame_timer_restart(_p_transition_timer);

    return;
}

static void _on_exit_transitioning(void* context) {
    bl_frame_timer_stop(_p_transition_timer);
    //bl_image_destroy(_p_image_next);
}

static const StateMachineCallbacks GalleryPresentingCbs = {
    .on_entry = _on_enter_presenting,
    .on_exit = _on_exit_presenting,
};

static const StateMachineCallbacks GalleryTransitioningCbs = {
    .on_entry = _on_enter_transitioning,
    .on_exit = _on_exit_transitioning,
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

    //REG_BLDCNT= BLD_ALL | BLD_WHITE;
    REG_BLDCNT= BLD_ALL | BLD_BLACK;
    REG_BLDY = 0xF;

    _current_image_pair = BL_IMAGE_INTRO;

    _p_presentation_timer = bl_frame_timer_get(1, _presentation_timer_callback, BL_NULL);
    _p_transition_timer = bl_frame_timer_get(1, _transition_timer_callback, BL_NULL);
    _p_wait_timer = bl_frame_timer_get(1, _wait_timer_callback, BL_NULL);
    _p_display_timer = bl_frame_timer_get(190, _display_timer_callback, BL_NULL);

    bl_register_event_handler(BL_EVENT_TYPE_SET_GALLERY_STATE, _set_gallery_state_event_handler);

    _current_gallery_state = GALLERY_STATE_PRESENTING;
    GalleryStateMachine[_current_gallery_state].on_entry(BL_NULL);
}

static void _presentation_timer_callback(void* p_context) {
    static u32 presentation_blend = 48;
    presentation_blend--;

    if(presentation_blend <= 0) {
        presentation_blend = 48;

        _current_image_pair = _current_image_pair + 1;

        REG_BLDY = 0;

        bl_frame_timer_restart(_p_display_timer);

        return;
    };

    REG_BLDY = presentation_blend / (48 / 16);

    bl_frame_timer_restart(_p_presentation_timer);
}

static void _transition_timer_callback(void* p_context) {
    static u32 transition_blend = 0;
    transition_blend++;

    if(transition_blend > 48) {
        REG_BLDY = 0xf;
        bl_image_destroy(_p_image_current);

        transition_blend = 0;

        //_current_image_pair = (_current_image_pair + 1) % IMAGE_PAIR_NUM;

        bl_Event change_state_event = {
            .type = BL_EVENT_TYPE_SET_GALLERY_STATE,
            .param1.integer = GALLERY_STATE_PRESENTING,
        };
        bl_push_event(change_state_event);

        if(++_dirty_image_count == 2) {
            galleryGamestate* p_gs = getGameState();
            bl_register_game_state_change_event(BL_GAME_STATE_PLAYING, (void*)&p_gs->menu);
            REG_BLDY = 0x0;
            _dirty_image_count = 0;
        }


        return;
    };

    // TODO: MAKE THIS GENERIC NOT GBA SPECIFIC
    //REG_BG0HOFS = h_offset;

    //REG_BLDY = h_offset % 10;
    //REG_BLDY = BLDY_BUILD(h_offset % 10);
    REG_BLDY = transition_blend / (48 / 16);

    bl_frame_timer_restart(_p_transition_timer);
}

static void _wait_timer_callback(void* p_context) {
    bl_frame_timer_restart(_p_presentation_timer);
}

static void _display_timer_callback(void* p_context) {
    bl_Event change_state_event = {
        .type = BL_EVENT_TYPE_SET_GALLERY_STATE,
        .param1.integer = GALLERY_STATE_TRANSITIONING,
    };

    bl_push_event(change_state_event);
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

static bl_EntityInfo _gallery_image_callback_info = {
    .init_cb = _gallery_image_init_callback,
    .frame_update_cb = _gallery_image_frame_update_callback,
    .destroy_cb = _gallery_image_frame_exit_callback,
};

bl_EntityInfo get_gallery_image_entity_callbacks(void) {
    return _gallery_image_callback_info;
}
