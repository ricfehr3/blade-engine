#include "bl_platform_interface.h"
#include "bl_gba.h"
#include "bl_sprite.h"
#include "bl_image.h"
#include "demon.h"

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
