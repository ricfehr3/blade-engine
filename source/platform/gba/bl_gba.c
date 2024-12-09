#include "bl_platform_interface.h"
#include "bl_gba.h"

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
