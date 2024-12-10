#include "bl_platform_interface.h"
#include "bl_gba.h"
#include "bl_sprite.h"

#include "aesthetic.h"

void bl_platform_frame_update() {
    VBlankIntrWait();
}

void bl_platform_init() {
	IRQ_INIT();
	irq_add(II_VBLANK, NULL);

    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0;
}

void bl_image_load(bl_ImageInfo* p_info) {
    memcpy16(pal_bg_mem, p_info->p_palette, p_info->palette_len / sizeof(u16));
    memcpy32(&tile_mem[p_info->cbb][0], p_info->p_tiles, p_info->tiles_len / sizeof(u32));
    memcpy32(&se_mem[p_info->sbb][0], p_info->p_map, p_info->map_len / sizeof(u32));
    *(vu16*)p_info->bg_reg = BG_CBB(p_info->cbb) | BG_SBB(p_info->sbb) | p_info->bpp | p_info->bg_size;
}


OBJ_ATTR _obj_buffer[128] = {0};

void bl_sprite_init(void) {
    oam_init(_obj_buffer, 128);
}

void bl_sprite_load(bl_SpriteType type) {
    //ObjectGraphicAttribute* p_attr = &_object_graphic_attr[type];
    //if(!p_attr->registered) {
        //_register_object_graphic_attribute(p_attr);
    //}

}

void bl_sprite_run(void) {
    oam_copy(oam_mem, _obj_buffer, 128);
}

static void _init_sprite(bl_SpriteInfo* sprite,
                         OBJ_ATTR* obj_buffer_entry,
                         u32 tile_index,
                         u32 palette_bank_index) {
    sprite->attribute = obj_buffer_entry;
    sprite->tile_index = tile_index;
    sprite->palette_bank_index = palette_bank_index;

	memcpy32(&tile_mem[4][sprite->tile_index], sprite->tiles, sprite->tiles_len >> 2);
	memcpy32(&pal_obj_mem[sprite->palette_bank_index << 4], sprite->palette, sprite->palette_len >> 2);

	obj_set_attr(
		sprite->attribute,
		ATTR0_SQUARE,
		ATTR1_SIZE_32,
		ATTR2_PALBANK(sprite->palette_bank_index) | sprite->tile_index
    );
}
