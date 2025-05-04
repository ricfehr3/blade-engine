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

void bl_gba_text_init(void) {
    // TODO: make this work with new bg 0- 4 image thing youve got going on, maybe just reserve one bg for text or use obj?
    REG_DISPCNT |= DCNT_BG2;

	tte_init_chr4c(2, 			// BG 1
		BG_CBB(2)|BG_SBB(29),	// Charblock 1; screenblock 30
		0xF000,				// Screen-entry offset
		bytes2word(1,2,0,0),	// Color attributes.
		CLR_YELLOW,    	    // Yellow text
		&verdana9Font,			// Verdana 9 font
		NULL					// Use default chr4 renderer
		);

	tte_init_con();
}
