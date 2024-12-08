#include "bl_platform_interface.h"
#include "bl_gba.h"

#define CBB_0  0
#define SBB_0  24

#include "aesthetic.h"

static void _init_map(void) {
    memcpy16(pal_bg_mem, aestheticPal, aestheticPalLen / sizeof(u16));
    memcpy32(&tile_mem[0][0], aestheticTiles, aestheticTilesLen / sizeof(u32));
    memcpy32(&se_mem[SBB_0][0], aestheticMap, aestheticMapLen / sizeof(u32));
    REG_BG0CNT = BG_CBB(CBB_0) | BG_SBB(SBB_0) | BG_4BPP | BG_REG_64x64;
}

void bl_platform_frame_update() {
    VBlankIntrWait();
}



void bl_platform_init() {
	IRQ_INIT();
	irq_add(II_VBLANK, NULL);

    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0;

    _init_map();
}
