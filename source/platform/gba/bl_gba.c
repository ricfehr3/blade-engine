#include "bl_platform_interface.h"
#include "bl_gba.h"
#include "bl_sprite.h"
#include "bl_image.h"

//#include BL_ENTITIES_FILE

#include "aesthetic.h"

void bl_platform_frame_update() {
    VBlankIntrWait();
}

void bl_platform_init() {
	IRQ_INIT();
	irq_add(II_VBLANK, NULL);

    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0 | DCNT_OBJ | DCNT_OBJ_1D;
}

void bl_platform_image_load(bl_ImageInfoPlatformPtr p_info) {
    memcpy16(pal_bg_mem, p_info->p_palette, p_info->palette_len / sizeof(u16));
    memcpy32(&tile_mem[p_info->cbb][0], p_info->p_tiles, p_info->tiles_len / sizeof(u32));
    memcpy32(&se_mem[p_info->sbb][0], p_info->p_map, p_info->map_len / sizeof(u32));
    *(vu16*)p_info->bg_reg = BG_CBB(p_info->cbb) | BG_SBB(p_info->sbb) | p_info->bpp | p_info->bg_size;
}


OBJ_ATTR _obj_buffer[128] = {0};
static u32 _obj_offset = 0;

void bl_sprite_init(void) {
    oam_init(_obj_buffer, 128);
}


bl_Sprite _sprites[BL_SPRITE_TYPES_MAX] = {
    #ifdef BL_SPRITE_LIST
    #define X(x, name)  { \
                .graphic_attr = { \
                    .tile_index = 0, \
                    .palette_bank_index = 0, \
                    .registered = 0},        \
                .attribute = BL_NULL, \
                .data = { \
                    .tiles_len = name##TilesLen, \
                    .tiles = name##Tiles, \
                    .palette_len = name##PalLen, \
                    .palette = name##Pal \
                } \
            } ,
    BL_SPRITE_LIST
    #undef X
    #else
    #warning "BL_SPRITE_LIST is not defined!"
    #endif
};

static void _register_object_graphic_attribute(bl_ObjectGraphicAttribute* p_attr) {
    static u32 index_tracker = 0;

    p_attr->palette_bank_index = index_tracker++;
    p_attr->tile_index = index_tracker * 64;
    p_attr->registered = true;
}

static void _load_sprite(bl_Sprite* sprite);

void bl_sprite_load(bl_SpriteType type) {
    bl_ObjectGraphicAttribute* p_attr = &_sprites[type].graphic_attr;
    if(!p_attr->registered) {
        _register_object_graphic_attribute(p_attr);
    }
    _load_sprite(&_sprites[type]);
}

bl_Sprite* bl_sprite_get(bl_SpriteType type) {
    return &_sprites[type];
}

void bl_sprite_run(void) {
    oam_copy(oam_mem, _obj_buffer, 128);
}

static void _load_sprite(bl_Sprite* sprite) {
    sprite->attribute = &_obj_buffer[_obj_offset++];

	memcpy32(&tile_mem[4][sprite->graphic_attr.tile_index], sprite->data.tiles, sprite->data.tiles_len >> 2);
	memcpy32(&pal_obj_mem[sprite->graphic_attr.palette_bank_index << 4], sprite->data.palette, sprite->data.palette_len >> 2);

	obj_set_attr(
		sprite->attribute,
		ATTR0_SQUARE,
		ATTR1_SIZE_32,
		ATTR2_PALBANK(sprite->graphic_attr.palette_bank_index) | sprite->graphic_attr.tile_index
    );
}
