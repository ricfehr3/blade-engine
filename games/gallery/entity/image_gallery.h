#ifndef _IMAGE_GALLERY_H_
#define _IMAGE_GALLERY_H_

#include "bl_common.h"
#include "bl_entity.h"
#include "bl_image.h"

bl_EntityVTable get_image_gallery_entity_callbacks(void);

void set_image_gallery_autoplay(bl_Entity* p_entity, bl_bool autoplay);
bl_bool get_image_gallery_auto(bl_Entity* p_entity);

void set_image_gallery_images(bl_Entity* p_entity, bl_u32* p_images, bl_u32 len);
void set_image_gallery_conditional_callback(bl_Entity* p_entity, bl_GeneralCallback p_cb, bl_u32 len);

#endif // _IMAGE_GALLERY_H_
