#ifndef _BL_GBA_VIDEO_CONSTS_H_
#define _BL_GBA_VIDEO_CONSTS_H_

#define BL_GBA_VIDEO_CBB_0                 0
#define BL_GBA_VIDEO_CBB_1                 1
#define BL_GBA_VIDEO_CBB_2                 2
#define BL_GBA_VIDEO_CBB_3                 3
#define BL_GBA_VIDEO_CBB_BASE              BL_GBA_VIDEO_CBB_0
#define BL_GBA_VIDEO_SBB_0                 31
#define BL_GBA_VIDEO_SBB_1                 30
#define BL_GBA_VIDEO_SBB_2                 29
#define BL_GBA_VIDEO_SBB_3                 28
#define BL_GBA_VIDEO_SBB_BASE              BL_GBA_VIDEO_SBB_3
#define BL_GBA_VIDEO_SBB_TOTAL_USAGE       4096
#define BL_GBA_VIDEO_CBB_SIZE_BYTES        16384

#define BL_GBA_VIDEO_FRAME_BLANKS          12
#define BL_GBA_VIDEO_FILL_FRAMES           2
#define BL_GBA_VIDEO_TILES_PER_FRAME_BLANK BL_GBA_VIDEO_TILES_PER_CBB/BL_GBA_VIDEO_FILL_FRAMES

#define BL_GBA_VIDEO_TILES_PER_ROW         32 // Two tiles offscreen
#define BL_GBA_VIDEO_TILES_VERT_NUM        20
#define BL_GBA_VIDEO_TILES_PER_SCREEN      640
#define BL_GBA_VIDEO_TILES_PER_CBB         512
#define BL_GBA_VIDEO_SE_INDICES_PER_ROW    30

#define NIBBLE_28(val) ((val << 28) & 0xf0000000)
#define NIBBLE_24(val) ((val << 24) & 0x0f000000)
#define NIBBLE_20(val) ((val << 20) & 0x00f00000)
#define NIBBLE_16(val) ((val << 16) & 0x000f0000)
#define NIBBLE_12(val) ((val << 12) & 0x0000f000)
#define NIBBLE_08(val) ((val <<  8) & 0x00000f00)
#define NIBBLE_04(val) ((val <<  4) & 0x000000f0)
#define NIBBLE_00(val) (val         & 0x0000000f)

#endif // _BL_GBA_VIDEO_CONST_H_
