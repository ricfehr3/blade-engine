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

bl_EntityInfo get_selectable_gallery_entity_callbacks(void);

#endif // _GALLERY_IMAGE_H_
