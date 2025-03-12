#include "bl_text.h"

#ifdef BL_PLATFORM_GBA
#include "bl_gba.h"
#else
#error "Sorry, only GBA rn"
#endif

void bl_text_init(void) {
#ifdef BL_PLATFORM_GBA
    return bl_gba_text_init();
#endif
}
