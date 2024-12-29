#include "bl_platform_interface.h"
#include "bl_gba.h"
#include "bl_sprite.h"
#include "bl_image.h"

static void _gba_sprite_render(bl_SpritePtr p_sprite);
static void _gba_sprite_update(bl_SpritePtr p_sprite);
static void _gba_sprite_set_position(bl_SpritePtr p_sprite, bl_Vec2D position);

void bl_platform_frame_update() {
    VBlankIntrWait();
}

void bl_platform_init() {
	IRQ_INIT();
	irq_add(II_VBLANK, NULL);

    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0 | DCNT_OBJ | DCNT_OBJ_1D;
}

#define MAX_SPRITES 16
typedef struct {
    bl_Sprite sprite;
    bl_bool in_use;
    OBJ_ATTR* attribute;
} bl_GbaSpritePoolEntry;

static bl_GbaSpritePoolEntry _gba_sprite_pool[MAX_SPRITES];

OBJ_ATTR _obj_buffer[128] = {0};
static u32 _obj_offset = 0;

bl_Sprite* bl_gba_sprite_create(bl_Vec2D pos, bl_ImageType image_type) {
    for (int i = 0; i < MAX_SPRITES; i++) {
        if (!_gba_sprite_pool[i].in_use) {
            _gba_sprite_pool[i].sprite.p_platform_data = &_gba_sprite_pool[i].attribute;
            _gba_sprite_pool[i].sprite.p_image = bl_gba_image_create(image_type);
            _gba_sprite_pool[i].sprite.pos = pos;
            _gba_sprite_pool[i].sprite.render = _gba_sprite_render;
            _gba_sprite_pool[i].sprite.update = _gba_sprite_update;
            _gba_sprite_pool[i].sprite.set_position = _gba_sprite_set_position;

            _gba_sprite_pool[i].in_use = bl_true;

            _gba_sprite_pool[i].sprite.set_position(&_gba_sprite_pool[i].sprite, pos);

            return &_gba_sprite_pool[i].sprite;
        }
    }
    return BL_NULL;
}

void bl_gba_sprite_destroy(bl_Sprite* p_sprite) {

}

static void _register_object_graphic_attribute(bl_ObjectGraphicAttribute* p_attr) {
    static u32 index_tracker = 0;

    p_attr->palette_bank_index = index_tracker++;
    p_attr->tile_index = index_tracker * 64;
    p_attr->registered = true;
}

static void _load_sprite(bl_Sprite* sprite);


static void _gba_sprite_render(bl_SpritePtr p_sprite) {
    bl_ObjectGraphicAttribute* p_graphic_attr = &(((bl_GBAImageData*)(p_sprite->p_image->p_platform_data))->graphic_attr);
    if(!p_graphic_attr->registered) {
        _register_object_graphic_attribute(p_graphic_attr);
    }
    _load_sprite(p_sprite);
}

static void _gba_sprite_update(bl_SpritePtr p_sprite) { }

static void _gba_sprite_set_position(bl_SpritePtr p_sprite, bl_Vec2D position) {
    obj_set_pos(*(OBJ_ATTR**)p_sprite->p_platform_data, position.x, position.y);
}

void bl_sprite_run(void) {
    oam_copy(oam_mem, _obj_buffer, 128);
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

static void _gba_bg_image_load(bl_Image* p_image);
static void _gba_bg_image_unload(bl_Image* p_image);
#define MAX_IMAGES 16
typedef struct {
    bl_Image image;
    bl_bool in_use;
} bl_GbaImagePoolEntry;

static bl_GbaImagePoolEntry _gba_image_pool[MAX_IMAGES];
void init_gba_images() {
    for (int i = 0; i < MAX_IMAGES; i++) {
        _gba_image_pool[i].in_use = false;
    }
}

// associate these with the function pointers in bl_Image
bl_Image* bl_gba_image_create(bl_ImageType type) {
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

void bl_gba_image_destroy(bl_Image* p_image) {
    for (int i = 0; i < MAX_IMAGES; i++) {
        if (p_image == &_gba_image_pool[i].image) {
            _gba_image_pool[i].in_use = bl_false;
            break;
        }
    }
}

void bl_gba_sprite_init(void) {
    oam_init(_obj_buffer, 128);
}

static void _gba_bg_image_load(bl_Image* p_image) {
    bl_GBAImageData* p_data = p_image->p_platform_data;
    memcpy16(pal_bg_mem, p_data->palette, p_data->palette_len / sizeof(u16));
    memcpy32(&tile_mem[0][0], p_data->tiles, p_data->tiles_len / sizeof(u32));
    memcpy32(&se_mem[31][0], p_data->map, p_data->map_len / sizeof(u32));
    REG_BG0CNT = BG_CBB(0) | BG_SBB(31) | BG_4BPP | BG_REG_64x64;
}

static void _gba_bg_image_unload(bl_Image* p_image) {
    (void*) p_image;
}


static void _load_sprite(bl_SpritePtr p_sprite) {
    *(OBJ_ATTR**)p_sprite->p_platform_data = &_obj_buffer[_obj_offset++];
    bl_GBAImageData* p_data = p_sprite->p_image->p_platform_data;

	memcpy32(&tile_mem[4][p_data->graphic_attr.tile_index], p_data->tiles, p_data->tiles_len >> 2);
	memcpy32(&pal_obj_mem[p_data->graphic_attr.palette_bank_index << 4], p_data->palette, p_data->palette_len >> 2);

	obj_set_attr(
        *(OBJ_ATTR**)p_sprite->p_platform_data = &_obj_buffer[_obj_offset++],
		ATTR0_SQUARE,
		ATTR1_SIZE_32,
		ATTR2_PALBANK(p_data->graphic_attr.palette_bank_index) | p_data->graphic_attr.tile_index
    );
}
