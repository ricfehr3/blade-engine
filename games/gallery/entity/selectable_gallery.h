#ifndef _SELECTABLE_GALLERY_H_
#define _SELECTABLE_GALLERY_H_

#include "bl_common.h"
#include "bl_entity.h"
#include "bl_image.h"

bl_EntityVTable get_selectable_gallery_entity_callbacks(void);

void set_selectable_gallery_autoplay(bl_Entity* p_entity, bl_bool autoplay);
bl_bool get_selectable_gallery_auto(bl_Entity* p_entity);

void set_selectable_gallery_images(bl_Entity* p_entity, bl_ImageType* p_images, bl_u32 len);
void set_selectable_gallery_conditional_callback(bl_Entity* p_entity, bl_GeneralCallback p_cb, bl_u32 len);

//void set_selectable_gallery_autoplay_wait_frames(bl_u32 frames);
//bl_u32 get_selectable_gallery_autoplay_wait_frames(void);

//void set_selectable_gallery_autoplay_wait_frames(bl_u32 frames);
//bl_u32 get_selectable_gallery_autoplay_wait_frames(void);

#endif // _GALLERY_IMAGE_H_
