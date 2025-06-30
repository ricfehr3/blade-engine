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

typedef enum {
    TRANSITION_STATE_FADE_IN,
    TRANSITION_STATE_FADE_OUT,
    TRANSITION_STATE_MAX,
} TransitionState;

typedef enum {
    GALLERY_DIR_FORWARD,
    GALLERY_DIR_BACKWARD,
} GalleryDir;


BL_STRUCT _GalleryInfo {
    bl_u32 wait_frames;
    bl_u32 image_count;
    bl_u32 image_count_max;

    bl_FrameTimer* p_transition_timer;
    bl_FrameTimer* p_wait_timer;

    bl_Image* p_image_current;
    bl_u32 itr;

    bl_u32* images;

    bl_bool autoplay;

    GalleryDir dir;

    TransitionState current_transition_state;
} _GalleryInfo;

static _GalleryInfo _g_info;

static void _wait_timer_callback(void* p_context) {
    _GalleryInfo* p_info = p_context;
    p_info->dir = GALLERY_DIR_FORWARD;
    bl_frame_timer_restart(p_info->p_transition_timer);
}

static void _gallery_image_init_callback(bl_Entity* p_entity) {
    p_entity->p_ctx = &_g_info;

    _GalleryInfo* p_info = p_entity->p_ctx;

    p_info->image_count = 0;
    p_info->wait_frames = _wait_frames_default;
    p_info->autoplay = bl_false;
    p_info->dir = GALLERY_DIR_FORWARD;
    p_info->current_transition_state = TRANSITION_STATE_FADE_IN;

    //REG_BLDCNT= BLD_ALL | BLD_WHITE;
    REG_BLDCNT= BLD_ALL | BLD_BLACK;

    p_info->dir = GALLERY_DIR_BACKWARD;

    p_info->images = _image_pairs;

    p_info->p_transition_timer = bl_frame_timer_get(1, _transition_timer_callback, p_info);

    p_info->p_image_current = bl_image_create(p_info->images[p_info->itr++]);
    p_info->p_image_current->img_load(p_info->p_image_current);

    p_info->p_wait_timer = bl_frame_timer_get(p_info->wait_frames, _wait_timer_callback, p_info);
}

// fade in/out depending on context "state"
static void _transition_timer_callback(void* p_context) {
    _GalleryInfo* p_info = p_context;

    // TODO should probably make these entity specifc
    static u32 transition_blend = 0;
    static u32 scalar = 32; // gotta be bigger than 16, 0xf

    switch(p_info->current_transition_state) {
        case TRANSITION_STATE_FADE_IN:
            transition_blend++;

            if(transition_blend >= scalar) {
                REG_BLDY = 0xf;

                p_info->p_image_current->img_unload(p_info->p_image_current);

                bl_ImageType next_image;

                if(p_info->dir == GALLERY_DIR_FORWARD) {
                    next_image = (p_info->itr + 1) % IMAGE_PAIR_NUM;
                } else {
                    next_image = p_info->itr == 0 ? IMAGE_PAIR_NUM - 1 : (p_info->itr - 1);
                }

                p_info->p_image_current = bl_image_create(p_info->images[next_image]);
                p_info->p_image_current->img_load(p_info->p_image_current);

                p_info->itr = next_image;
                p_info->current_transition_state = TRANSITION_STATE_FADE_OUT;
            }

            bl_frame_timer_restart(p_info->p_transition_timer);
            break;
        case TRANSITION_STATE_FADE_OUT:
            transition_blend--;

            if(transition_blend <= 0) {
                REG_BLDY = 0x00;
                p_info->current_transition_state = TRANSITION_STATE_FADE_IN;

                bl_frame_timer_restart(p_info->p_wait_timer);

                break;
            }

            bl_frame_timer_restart(p_info->p_transition_timer);
            break;
        default:
            break;
    }

    REG_BLDY = transition_blend / (scalar / 16);
}

static void _gallery_image_selectable(_GalleryInfo* p_info) {
    if(bl_key_tri_horz() == 1) {
        p_info->dir = GALLERY_DIR_FORWARD;
        bl_frame_timer_restart(p_info->p_transition_timer);
    } else if(bl_key_tri_horz() == -1) {
        p_info->dir = GALLERY_DIR_BACKWARD;
        bl_frame_timer_restart(p_info->p_transition_timer);
    }
}

static void _gallery_image_frame_update_callback(bl_Entity* p_entity) {
    _GalleryInfo* p_info = p_entity->p_ctx;

    _gallery_image_selectable(p_entity->p_ctx);
}

static void _gallery_image_frame_exit_callback(bl_Entity* p_entity) {
    _GalleryInfo* p_info = p_entity->p_ctx;

    bl_frame_timer_delete(p_info->p_transition_timer);
    bl_frame_timer_delete(p_info->p_wait_timer);
    p_info->p_image_current->img_unload(p_info->p_image_current);
    p_info->itr = 0;

    REG_BLDY = 0;
}

static bl_EntityVTable _gallery_image_callback_info = {
    .init_cb = _gallery_image_init_callback,
    .frame_update_cb = _gallery_image_frame_update_callback,
    .destroy_cb = _gallery_image_frame_exit_callback,
};

bl_EntityVTable get_selectable_gallery_entity_callbacks(void) {
    return _gallery_image_callback_info;
}
