#include "bl_platform_interface.h"
#include "bl_gba.h"
#include "bl_sprite.h"
#include "bl_image.h"


void bl_platform_frame_update() {
    VBlankIntrWait();
}

void bl_platform_init() {
	IRQ_INIT();
	irq_add(II_VBLANK, NULL);

    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0 | DCNT_OBJ | DCNT_OBJ_1D;
}

OBJ_ATTR _obj_buffer[128] = {0};
static u32 _obj_offset = 0;

void bl_sprite_init(void) {
    oam_init(_obj_buffer, 128);
}

static void _register_object_graphic_attribute(bl_ObjectGraphicAttribute* p_attr) {
    static u32 index_tracker = 0;

    p_attr->palette_bank_index = index_tracker++;
    p_attr->tile_index = index_tracker * 64;
    p_attr->registered = true;
}

static void _load_sprite(bl_Sprite* sprite);

void bl_sprite_load(bl_SpritePtr p_sprite, bl_Vec2D position) {
    bl_SpriteInfoPlatformPtr p_platform_info = p_sprite->p_platform_info;
    bl_ObjectGraphicAttribute* p_graphic_attr = &p_sprite->p_platform_info->graphic_attr;
    if(!p_graphic_attr->registered) {
        _register_object_graphic_attribute(p_graphic_attr);
    }
    _load_sprite(p_sprite);
    bl_sprite_move(p_sprite, position);
}

void bl_sprite_move(bl_SpritePtr p_sprite, bl_Vec2D position) {
    obj_set_pos(p_sprite->p_platform_info->attribute, position.x, position.y);
}

void bl_sprite_run(void) {
    oam_copy(oam_mem, _obj_buffer, 128);
}

void bl_sprite_system_platform_init(void) {

}


static bl_GBAImageData _gba_images[BL_IMAGE_TYPES_MAX] = {
    #ifdef BL_MAPPED_IMAGE_LIST
    #define X(id, name)  {                                \
                .graphic_attr = {                         \
                    .tile_index = 0,                      \
                    .palette_bank_index = 0,              \
                    .registered = 0,                      \
                },                                        \
                .tiles_len = name##TilesLen,              \
                .tiles = name##Tiles,                     \
                .palette_len = name##PalLen,              \
                .palette = name##Pal,                     \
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
                .palette_len = name##PalLen,              \
                .palette = name##Pal,                     \
                .map_len = 0,                             \
                .map = BL_NULL,                           \
            },
    BL_SPRITE_IMAGE_LIST
    #undef X
    #else
    #warning "BL_SPRITE_IMAGE_LIST is not defined!"
    #endif
};

static void _gba_bg_image_load(bl_ImageNew* p_image);
static void _gba_bg_image_unload(bl_ImageNew* p_image);
#define MAX_IMAGES 16
typedef struct {
    bl_ImageNew image;
    bl_bool in_use;
} bl_GbaImagePoolEntry;

static bl_GbaImagePoolEntry _gba_image_pool[MAX_IMAGES];
void init_gba_images() {
    for (int i = 0; i < MAX_IMAGES; i++) {
        _gba_image_pool[i].in_use = false;
    }
}

// associate these with the function pointers in bl_ImageNew
bl_ImageNew* bl_gba_image_create(bl_ImageType type) {
    for (int i = 0; i < MAX_IMAGES; i++) {
        if (!_gba_image_pool[i].in_use) {
            _gba_image_pool[i].image.p_platform_data = &_gba_images[type];
            _gba_image_pool[i].image.bg_load = _gba_bg_image_load;
            _gba_image_pool[i].in_use = bl_true;

            return &_gba_image_pool[i].image;
        }
    }
    return BL_NULL;
}

void bl_gba_image_destroy(bl_ImageNew* p_image) {
    for (int i = 0; i < MAX_IMAGES; i++) {
        if (p_image == &_gba_image_pool[i].image) {
            _gba_image_pool[i].in_use = bl_false;
            break;
        }
    }
}

static void _gba_bg_image_load(bl_ImageNew* p_image) {
    bl_GBAImageData* p_data = p_image->p_platform_data;
    memcpy16(pal_bg_mem, p_data->palette, p_data->palette_len / sizeof(u16));
    memcpy32(&tile_mem[0][0], p_data->tiles, p_data->tiles_len / sizeof(u32));
    memcpy32(&se_mem[31][0], p_data->map, p_data->map_len / sizeof(u32));
    REG_BG0CNT = BG_CBB(0) | BG_SBB(31) | BG_4BPP | BG_REG_64x64;
}

static void _gba_bg_image_unload(bl_ImageNew* p_image) {
    (void*) p_image;
}


static void _load_sprite(bl_SpritePtr p_sprite) {
    bl_SpriteInfoPlatformPtr p_pinfo = p_sprite->p_platform_info;
    p_pinfo->attribute = &_obj_buffer[_obj_offset++];

	memcpy32(&tile_mem[4][p_pinfo->graphic_attr.tile_index], p_pinfo->tiles, p_pinfo->tiles_len >> 2);
	memcpy32(&pal_obj_mem[p_pinfo->graphic_attr.palette_bank_index << 4], p_pinfo->palette, p_pinfo->palette_len >> 2);

	obj_set_attr(
		p_pinfo->attribute,
		ATTR0_SQUARE,
		ATTR1_SIZE_32,
		ATTR2_PALBANK(p_pinfo->graphic_attr.palette_bank_index) | p_pinfo->graphic_attr.tile_index
    );
}
