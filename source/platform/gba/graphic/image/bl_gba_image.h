#ifndef _BL_GBA_IMAGE_H_
#define _BL_GBA_IMAGE_H_

#include "bl_image.h"
#include "bl_gba.h"
#include "tonc.h"

// THIS IS LIKE SPRITES AND OTHER IMAGES BRO
#define MAX_IMAGES 12

typedef struct {
    u32 tile_index;
    u32 palette_bank_index;
    bool registered;
} bl_ObjectGraphicAttribute;

typedef enum bl_ImageType {
    #ifdef BL_MAPPED_IMAGE_LIST
    #define X(id, name, bpp_res) BL_IMAGE_##id ,
    BL_MAPPED_IMAGE_LIST
    #undef X
    #else
    #warning "BL_MAPPED_IMAGE_LIST is not defined!"
    #endif
    #ifdef BL_SPRITE_IMAGE_LIST
    #define X(id, name) BL_IMAGE_##id ,
    BL_SPRITE_IMAGE_LIST
    #undef X
    #else
    #warning "BL_SPRITE_IMAGE_LIST is not defined!"
    #endif
    BL_IMAGE_EMPTY,
    BL_IMAGE_TYPES_MAX,
} bl_ImageType;

// TODO: figure out a way to separate functionality of sprite images and background images
// but reuse the image like tiles, pal, map and ye
typedef struct {
    u32 sbb;
    u32 cbb;
    u32 bpp;
    vu16* bg_reg;
    u32 bg_size;
} bl_GbaBackgroundRenderData;

BL_STRUCT bl_GbaPaletteData {
    u32 palette_len;
    const u16* palette;
} bl_GbaPaletteData;

typedef enum {
    BL_GBA_IMAGE_4_BPP,
    BL_GBA_IMAGE_8_BPP,
} bl_GbaImageBPP;

typedef enum {
    BL_GBA_IMAGE_BG_0,
    BL_GBA_IMAGE_BG_1,
    BL_GBA_IMAGE_BG_2,
    BL_GBA_IMAGE_BG_3,
} bl_GbaImageBG;

typedef enum {
    BL_GBA_IMAGE_TYPE_BG,
    BL_GBA_IMAGE_TYPE_OBJ,
    BL_GBA_IMAGE_TYPE_MAX,
} bl_GbaImageType;

BL_STRUCT bl_GbaImageData {
    const bl_GbaImageType type;

    u32 tiles_len;
    const unsigned int* tiles;
    u32 map_len;
    const u16* map;
    bl_GbaPaletteData palette_data;
    bl_GbaImageBPP bpp;
    bl_GbaImageBG bg;

    bl_ObjectGraphicAttribute graphic_attr;
    //bl_GBABackgroundRenderData bg_data;
} bl_GbaImageData;

void bl_gba_init_images(void);
bl_Image* bl_gba_image_create(const bl_ImageType type);
void bl_gba_image_destroy(bl_Image* p_image);

#endif // _BL_GBA_IMAGE_H_
