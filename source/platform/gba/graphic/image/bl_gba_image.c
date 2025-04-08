#include "bl_gba_image.h"
#include "bl_gba.h"

static void _gba_palette_load(bl_Image* p_image, void* p_palette);
static void _gba_image_load(bl_Image* p_image);
static void _gba_image_unload(bl_Image* p_image);

static bl_GbaImageData _gba_images[BL_IMAGE_TYPES_MAX] = {
    #ifdef BL_MAPPED_IMAGE_LIST
    #define X(id, name)  {                                \
                .graphic_attr = {                         \
                    .tile_index = 0,                      \
                    .palette_bank_index = 0,              \
                    .registered = 0,                      \
                },                                        \
                .tiles_len = name##TilesLen,              \
                .tiles = name##Tiles,                     \
                .palette_data = {                         \
                    .palette = name##Pal,                 \
                    .palette_len = name##PalLen,          \
                },                                        \
                .map_len = name##MapLen,                  \
                .map = name##Map,                         \
            },
    BL_MAPPED_IMAGE_LIST
    #undef X
    #else
    #warning "BL_MAPPED_IMAGE_LIST is not defined!"
    #endif
    #ifdef BL_SPRITE_IMAGE_LIST
    #define X(id, name)  {                                \
                .graphic_attr = {                         \
                    .tile_index = 0,                      \
                    .palette_bank_index = 0,              \
                    .registered = 0,                      \
                },                                        \
                .tiles_len = name##TilesLen,              \
                .tiles = name##Tiles,                     \
                .palette_data = {                         \
                    .palette = name##Pal,                 \
                    .palette_len = name##PalLen,          \
                },                                        \
                .map_len = 0,                             \
                .map = BL_NULL,                           \
            },
    BL_SPRITE_IMAGE_LIST
    #undef X
    #else
    #warning "BL_SPRITE_IMAGE_LIST is not defined!"
    #endif
};

typedef struct {
    bl_Image image;
    bl_bool in_use;
} bl_GbaImagePoolEntry;

static bl_GbaImagePoolEntry _gba_image_pool[MAX_IMAGES];

void bl_gba_init_images(void) {
    for (int i = 0; i < MAX_IMAGES; i++) {
        _gba_image_pool[i].in_use = bl_false;
    }
}

// associate these with the function pointers in bl_Image
bl_Image* bl_gba_image_create(bl_ImageType type) {
    for (int j = 0; j < MAX_IMAGES; j++) {
        if (_gba_image_pool[j].in_use && _gba_image_pool[j].image.p_platform_data == &_gba_images[type]) {
            return &_gba_image_pool[j].image;
        }
    }

    for (int i = 0; i < MAX_IMAGES; i++) {
        if (!_gba_image_pool[i].in_use) {
            _gba_image_pool[i].image.p_platform_data = &_gba_images[type];
            _gba_image_pool[i].image.img_pal_load = _gba_palette_load;
            _gba_image_pool[i].image.img_load = _gba_image_load;
            _gba_image_pool[i].image.img_unload = _gba_image_unload;
            _gba_image_pool[i].in_use = bl_true;

            return &_gba_image_pool[i].image;
        }
    }

    return BL_NULL;
}

void bl_gba_image_destroy(bl_Image* p_image) {
    for (int i = 0; i < MAX_IMAGES; i++) {
        if (p_image == &_gba_image_pool[i].image) {
            _gba_image_pool[i].in_use = bl_false;
            break;
        }
    }
}

static void _gba_palette_load(bl_Image* p_image, void* p_palette) {
    bl_GbaImageData* p_image_data = p_image->p_platform_data;
    bl_GbaPaletteData* p_pal_data = &p_image_data->palette_data;
    p_image_data->palette_data = *p_pal_data;
    memcpy16(pal_bg_bank, p_pal_data->palette, p_pal_data->palette_len / sizeof(u16));
}

static void _gba_image_load(bl_Image* p_image) {
    bl_GbaImageData* p_data = p_image->p_platform_data;
    p_image->img_pal_load(p_image, &p_data->palette_data);
    memcpy32(&tile_mem[0][0], p_data->tiles, p_data->tiles_len / sizeof(u32));
    memcpy32(&se_mem[31][0], p_data->map, p_data->map_len / sizeof(u32));
    REG_BG0CNT = BG_CBB(0) | BG_SBB(31) | BG_4BPP | BG_REG_64x64 | BG_PRIO(3);
}

// No real way to unload it since it's all static. Instead just destroy it.
static void _gba_image_unload(bl_Image* p_image) {
    bl_gba_image_destroy(p_image);
}
