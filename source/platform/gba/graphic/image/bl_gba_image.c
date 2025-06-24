#include "bl_gba_image.h"
#include "bl_gba.h"
#include "tonc_bios.h"
#include "tonc_math.h"
#include "tonc_memdef.h"
#include "tonc_memmap.h"

static void _gba_palette_load(bl_Image* p_image, void* p_palette, bl_u32 offset);
static void _gba_image_load(bl_Image* p_image);
static void _gba_image_unload(bl_Image* p_image);

static bl_GbaImageData _gba_images[BL_IMAGE_TYPES_MAX] = {
    #ifdef BL_MAPPED_IMAGE_LIST
    #define X(id, name, bpp_res)  {                       \
                .type = BL_GBA_IMAGE_TYPE_BG,             \
                .graphic_attr = {                         \
                    .tile_index = 0,                      \
                    .palette_bank_index = 0,              \
                    .registered = bl_false,               \
                },                                        \
                .tiles_len = name##TilesLen,              \
                .tiles = name##Tiles,                     \
                .palette_data = {                         \
                    .palette = name##Pal,                 \
                    .palette_len = name##PalLen,          \
                },                                        \
                .bpp = BL_GBA_IMAGE_##bpp_res##_BPP,      \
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
                .type = BL_GBA_IMAGE_TYPE_OBJ,            \
                .graphic_attr = {                         \
                    .tile_index = 0,                      \
                    .palette_bank_index = 0,              \
                    .registered = bl_false,               \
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
    bl_u32 users;
} bl_GbaImagePoolEntry;

static bl_GbaImagePoolEntry _gba_image_pool[MAX_IMAGES];

void bl_gba_init_images(void) {
    for (int i = 0; i < MAX_IMAGES; i++) {
        _gba_image_pool[i].in_use = bl_false;
        _gba_image_pool[i].users = 0;
    }

    for (int j = 0; j < BL_IMAGE_TYPES_MAX; j++) {
        _gba_images[j].graphic_attr.tile_index = 0;
        _gba_images[j].graphic_attr.palette_bank_index = 0;
        _gba_images[j].graphic_attr.registered = bl_false;
    }

    // Write all memory to zero
    memset32(&tile_mem[0][0], 0, (512 * sizeof(TILE))/4);
    memset16(&se_mem[0][0], 512 * 4 * sizeof(TILE) - sizeof(TILE), 1024 * 4);
    //memset32(&se_mem[0][0], 0, 1024 * 4 * 2);
}

// TODO: You accidentally introduced a pretty major bug when adding high res images
// Basically you forgot that sprites use this too. You set MAX_IMAGES to 4, and then
// tried associating a background to that image number. You then removed some of that
// (mostly increasing MAX_IMAGES without giving a shit, nice one). So now you have an
// arbituary modification of the background, for deletions and creations. You're constantly
// adding backgrounds and deleting them, dumbass!
//
// So, type these images as sprites or backgrounds.
// If it's a background, then do all this BG management shit you oare doing.
// Otherwise if it's a sprite, start the iterator at 4 and keep it moving.
//
// To tell the difference just compare the enum values above
//
// associate these with the function pointers in bl_Image
bl_Image* bl_gba_image_create(bl_ImageType type) {
    for (int j = 0; j < MAX_IMAGES; j++) {
        if (_gba_image_pool[j].in_use && (_gba_image_pool[j].image.p_platform_data == &_gba_images[type])) {
            _gba_image_pool[j].users++;
            return &_gba_image_pool[j].image;
        }
    }

    for (int i = 0; i < MAX_IMAGES; i++) {
        if (!_gba_image_pool[i].in_use) {
            //_gba_images[type].bg = i;
            // TODO: make this 0-3 or match the mode or whatever
            _gba_images[type].bg = 0;
            _gba_image_pool[i].image.p_platform_data = &_gba_images[type];
            _gba_image_pool[i].image.img_pal_load = _gba_palette_load;
            _gba_image_pool[i].image.img_load = _gba_image_load;
            _gba_image_pool[i].image.img_unload = _gba_image_unload;
            _gba_image_pool[i].image.prio = 3;
            _gba_image_pool[i].in_use = bl_true;

            return &_gba_image_pool[i].image;
        }
    }

    return BL_NULL;
}

void bl_gba_image_destroy(bl_Image* p_image) {
    for (int i = 0; i < MAX_IMAGES; i++) {
        //if ((p_image == &_gba_image_pool[i].image) && _gba_image_pool[i].in_use) {
        if (p_image == &_gba_image_pool[i].image) {
            if(_gba_image_pool[i].users > 0) {
                _gba_image_pool[i].users--;
                return;
            }

            bl_GbaImageData* p_data = _gba_image_pool[i].image.p_platform_data;

            p_data->graphic_attr.tile_index = 0;
            p_data->graphic_attr.palette_bank_index = 0;
            p_data->graphic_attr.registered = bl_false;

            _gba_image_pool[i].in_use = bl_false;
            if(p_data->type == BL_GBA_IMAGE_TYPE_BG) {
                switch(p_data->bg) {
                    case BL_GBA_IMAGE_BG_0: {
                        REG_DISPCNT &= ~DCNT_BG0;
                        break;
                    }

                    case BL_GBA_IMAGE_BG_1: {
                        REG_DISPCNT &= ~DCNT_BG1;
                        break;
                    }

                    case BL_GBA_IMAGE_BG_2: {
                        REG_DISPCNT &= ~DCNT_BG2;
                        break;
                    }

                    case BL_GBA_IMAGE_BG_3: {
                        REG_DISPCNT &= ~DCNT_BG3;
                        break;
                    }
                }
                break;
            }
            //break;
            _gba_image_pool[i].image.p_platform_data = BL_NULL;
            return;
        }
    }
}

// TODO: the entire palette is used for 8bpp, so you need a way to make sure you only have
// primary one active... maybe you could have the 16 color version for transitions then the big one for
// the final location
static void _gba_palette_load(bl_Image* p_image, void* p_palette, bl_u32 offset) {
    bl_GbaImageData* p_image_data = p_image->p_platform_data;
    bl_GbaPaletteData* p_pal_data = &p_image_data->palette_data;
    p_image_data->palette_data = *p_pal_data;
    //memcpy16(&pal_bg_mem[16 * offset], p_pal_data->palette, p_pal_data->palette_len / sizeof(u16));
    //memcpy16(&pal_bg_bank[offset], p_pal_data->palette, p_pal_data->palette_len / sizeof(u16));
    memcpy16(&pal_bg_bank[offset][0], p_pal_data->palette, p_pal_data->palette_len / sizeof(u16));
}

static void _gba_image_load(bl_Image* p_image) {
    bl_GbaImageData* p_data = p_image->p_platform_data;

    // TODO: break this out to a struct to be more clear !!!! bl_GbaBackgroundRenderData already made
    if(p_data->type == BL_GBA_IMAGE_TYPE_BG) {
        vu16* bg = &REG_BG0CNT;
        u32 scalar = p_data->bpp == BL_GBA_IMAGE_4_BPP ? 1 : 0;
        u32 cbb = 0 + p_data->bg * scalar;
        u32 sbb = 31 - p_data->bg * scalar;

        u32 bpp = p_data->bpp == BL_GBA_IMAGE_4_BPP ? BG_4BPP : BG_8BPP;

        //memcpy32(&tile_mem[cbb][0], p_data->tiles, p_data->tiles_len / sizeof(u32));
        LZ77UnCompVram(p_data->tiles, &tile_mem[cbb][0]);


        if(bpp == BG_8BPP) {
            memcpy32(&se_mem[sbb][0], p_data->map, p_data->map_len / sizeof(u32));
            p_image->img_pal_load(p_image, &p_data->palette_data, 0);
        } else {
            //for(int i = 0; i < p_data->map_len / 2; i++) {
            SCR_ENTRY *pse= &se_mem[sbb][0];
            for(int i = 0; i < p_data->map_len / 2; i++) {
                *pse++ = p_data->map[i] | SE_PALBANK(p_data->bg);
                //*pse++ = p_data->map[i] | SE_PALBANK(1);
            }
            p_image->img_pal_load(p_image, &p_data->palette_data, p_data->bg);
        }

        switch(p_data->bg) {
            case BL_GBA_IMAGE_BG_0: {
                bg = &REG_BG0CNT;
                REG_DISPCNT |= DCNT_BG0;
                break;
            }

            case BL_GBA_IMAGE_BG_1: {
                bg = &REG_BG1CNT;
                REG_DISPCNT |= DCNT_BG1;
                break;
            }

            case BL_GBA_IMAGE_BG_2: {
                bg = &REG_BG2CNT;
                REG_DISPCNT |= DCNT_BG2;
                break;
            }

            case BL_GBA_IMAGE_BG_3: {
                bg = &REG_BG3CNT;
                REG_DISPCNT |= DCNT_BG3;
                break;
            }
        }

        *bg = BG_CBB(cbb) | BG_SBB(sbb) | bpp | BG_REG_32x32 | BG_PRIO(p_image->prio);
    } else if(p_data->type == BL_GBA_IMAGE_TYPE_OBJ) {
    }
}

// No real way to unload it since it's all static. Instead just destroy it.
static void _gba_image_unload(bl_Image* p_image) {
    bl_gba_image_destroy(p_image);
}
