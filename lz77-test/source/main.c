#include <tonc.h>
#include "frame0.h"  // From Grit

int main()
{
    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0;

    // Set up BG0
    REG_BG0CNT = BG_CBB(0) | BG_SBB(31) | BG_8BPP | BG_REG_32x32;
    //REG_BG0CNT = BG_CBB(0) | BG_SBB(31) | BG_8BPP | BG_REG_64x64;

    // Copy palette (this will NOT be compressed!)
    memcpy16(pal_bg_mem, frame0Pal, frame0PalLen / 2);
    memcpy16(se_mem[31], frame0Map, frame0MapLen / 2);

    // Decompress to VRAM
    LZ77UnCompVram(frame0Tiles, tile_mem[0]);

    while (1)
        VBlankIntrWait();
}
