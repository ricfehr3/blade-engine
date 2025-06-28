#ifndef _SELECTABLE_GALLERY_H_
#define _SELECTABLE_GALLERY_H_

#include "bl_entity.h"
#include "bl_image.h"

BL_STRUCT {
    enum {
        GALLERY_FORWARD,
        GALLERY_BACKWARD,
    } direction;
} GalleryState;

bl_EntityVTable get_selectable_gallery_entity_callbacks(void);

void set_selectable_gallery_autoplay(bl_bool autoplay);
bl_bool get_selectable_gallery_auto(void);

void set_selectable_gallery_autoplay_wait_frames(bl_u32 frames);
bl_u32 get_selectable_gallery_autoplay_wait_frames(void);

void set_selectable_gallery_autoplay_wait_frames(bl_u32 frames);
bl_u32 get_selectable_gallery_autoplay_wait_frames(void);

#endif // _GALLERY_IMAGE_H_
