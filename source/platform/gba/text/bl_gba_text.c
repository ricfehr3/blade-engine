#include "bl_gba.h"
#include "bl_gba_text.h"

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
