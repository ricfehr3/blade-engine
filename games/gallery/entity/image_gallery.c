/******************************************************************************
 *                                  HEADERS                                   *
 ******************************************************************************/

#include "bl_collider.h"
#include "bl_common.h"
#include "bl_image.h"
#include "bl_input.h"
#include "bl_timer.h"

#include "image_gallery.h"


/******************************************************************************
 *                                  MACROS                                    *
 ******************************************************************************/


/******************************************************************************
 *                                  ENUMS                                     *
 ******************************************************************************/

typedef enum {
    TRANSITION_STATE_FADE_IN,
    TRANSITION_STATE_FADE_OUT,
    TRANSITION_STATE_MAX,
} TransitionState;

typedef enum {
    GALLERY_DIR_FORWARD,
    GALLERY_DIR_BACKWARD,
} GalleryDir;


/******************************************************************************
 *                                 STRUCTS                                    *
 ******************************************************************************/

BL_STRUCT _GalleryInfo {
    bl_u32 wait_frames;
    bl_u32 image_count;
    bl_u32 image_count_max;

    bl_FrameTimer* p_transition_timer;
    bl_FrameTimer* p_wait_timer;

    bl_Image* p_image_current;
    bl_u32 itr;

    bl_u32* p_images;

    bl_bool autoplay;

    GalleryDir dir;

    TransitionState current_transition_state;

    bl_s32 cb_image_num;
    bl_GeneralCallback cb;

    bl_u32 transition_blend;
    bl_u32 scalar; // gotta be bigger than 16, 0xf
} _GalleryInfo;


/******************************************************************************
 *                     STATIC FUNCTIONS DECLARATIONS                          *
 ******************************************************************************/

static void _wait_timer_callback(void* p_context);
static void _transition_timer_callback(void* p_context);

static void _gallery_image_init_callback(bl_Entity* p_entity);
static void _gallery_image_frame_update_callback(bl_Entity* p_entity);
static void _gallery_image_frame_exit_callback(bl_Entity* p_entity);


/******************************************************************************
 *                             STATIC VARIABLES                               *
 ******************************************************************************/

static const bl_u32 _wait_frames_default = 190;
static _GalleryInfo _g_info;

/******************************************************************************
 *                    STATIC FUNCTIONS IMPLEMENTATIONS                        *
 ******************************************************************************/


static void _wait_timer_callback(void* p_context) {
    _GalleryInfo* p_info = p_context;
    p_info->dir = GALLERY_DIR_FORWARD;
    bl_frame_timer_restart(p_info->p_transition_timer);
}

// fade in/out depending on context "state"
static void _transition_timer_callback(void* p_context) {
    _GalleryInfo* p_info = p_context;

    switch(p_info->current_transition_state) {
        case TRANSITION_STATE_FADE_IN:
            p_info->transition_blend++;

            if(p_info->transition_blend >= p_info->scalar) {
                REG_BLDY = 0xf;

                p_info->p_image_current->img_unload(p_info->p_image_current);

                if(p_info->itr + 1 == p_info->cb_image_num) {
                    p_info->cb(BL_NULL);
                    return;
                }

                bl_ImageType next_image;

                if(p_info->dir == GALLERY_DIR_FORWARD) {
                    next_image = (p_info->itr + 1) % p_info->image_count_max;
                } else {
                    next_image = p_info->itr == 0 ? p_info->image_count_max - 1 : (p_info->itr - 1);
                }

                p_info->p_image_current = bl_image_create(p_info->p_images[next_image]);
                p_info->p_image_current->img_load(p_info->p_image_current);

                p_info->itr = next_image;
                p_info->current_transition_state = TRANSITION_STATE_FADE_OUT;
            }

            bl_frame_timer_restart(p_info->p_transition_timer);
            break;
        case TRANSITION_STATE_FADE_OUT:
            p_info->transition_blend--;

            if(p_info->transition_blend <= 0) {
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

    REG_BLDY = p_info->transition_blend / (p_info->scalar / 16);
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

    p_info->p_transition_timer = bl_frame_timer_get(1, _transition_timer_callback, p_info);

    p_info->p_wait_timer = bl_frame_timer_get(p_info->wait_frames, _wait_timer_callback, p_info);
    p_info->cb_image_num = -1;
    p_info->transition_blend = 0;
    p_info->scalar = 32;
}

static void _gallery_image_image(_GalleryInfo* p_info) {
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

    _gallery_image_image(p_entity->p_ctx);
}

static void _gallery_image_frame_exit_callback(bl_Entity* p_entity) {
    _GalleryInfo* p_info = p_entity->p_ctx;

    bl_frame_timer_delete(p_info->p_transition_timer);
    bl_frame_timer_delete(p_info->p_wait_timer);
    p_info->p_image_current->img_unload(p_info->p_image_current);
    p_info->itr = 0;

    REG_BLDY = 0;
}


/******************************************************************************
 *                   EXPORTED FUNCTIONS IMPLEMENTATIONS                       *
 ******************************************************************************/

bl_EntityVTable get_image_gallery_entity_callbacks(void) {
    static const bl_EntityVTable _gallery_image_callback_info = {
        .init_cb = _gallery_image_init_callback,
        .frame_update_cb = _gallery_image_frame_update_callback,
        .destroy_cb = _gallery_image_frame_exit_callback,
    };

    return _gallery_image_callback_info;
}

void set_image_gallery_autoplay(bl_Entity* p_entity, bl_bool autoplay) {
    _GalleryInfo* p_info = p_entity->p_ctx;
    p_info->autoplay = autoplay;
    bl_frame_timer_restart(p_info->p_wait_timer);
}

bl_bool get_image_gallery_auto(bl_Entity* p_entity) {
    _GalleryInfo* p_info = p_entity->p_ctx;
    return p_info->autoplay;
}

void set_image_gallery_images(bl_Entity* p_entity, bl_u32* p_images, bl_u32 len) {
    _GalleryInfo* p_info = p_entity->p_ctx;
    p_info->p_images = p_images;
    p_info->image_count_max = len;
    p_info->image_count = 0;
    p_info->itr = 0;

    p_info->p_image_current = bl_image_create(p_info->p_images[p_info->itr]);
    p_info->p_image_current->img_load(p_info->p_image_current);

}

void set_image_gallery_conditional_callback(bl_Entity* p_entity, bl_GeneralCallback p_cb, bl_u32 len) {
    _GalleryInfo* p_info = p_entity->p_ctx;

    p_info->cb = p_cb;
    p_info->cb_image_num = len;
}
