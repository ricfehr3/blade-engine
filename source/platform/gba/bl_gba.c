#include "bl_platform_interface.h"
#include "bl_gba.h"

void bl_platform_frame_update() {
    VBlankIntrWait();
}

void bl_platform_init() {

}
