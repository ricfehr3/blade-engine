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
	irq_enable(II_VBLANK);

    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0 | DCNT_OBJ | DCNT_OBJ_1D;
}

