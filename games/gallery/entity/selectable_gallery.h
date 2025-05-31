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

// MAKE A BL CANVAS THAT IS A BL GUI
// The gui can have widgets on them
// These are separate from the entity in that unique way.
// If possible a menu should appear as a default entity.
bl_EntityInfo get_selectable_gallery_entity_callbacks(void);

#endif // _GALLERY_IMAGE_H_
