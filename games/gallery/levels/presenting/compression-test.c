//#include "compression-test.h"

#include "bl_common.h"
#include "bl_video.h"

typedef enum {
    P_FRAME,
    I_FRAME,
} bl_VideoFrameHeaderType;

BL_STRUCT bl_VideoIFrameData {
    struct {
        bl_u16 index;
        bl_u16 value;
    } _map_change;

    const bl_u16 tile_count;
    const bl_u16* tile_indices;
    const bl_u8* tile_data[32];

    const bl_u16 map_count;
    const struct _map_change* map;
} bl_VideoIFrameData;

BL_STRUCT bl_VideoPFrameData {
    const bl_u16 map_count;
    const struct _changes* map;

    const bl_u32* tiles;
} bl_VideoPFrameData;

typedef union {
    bl_VideoIFrameData i_frame;
    bl_VideoPFrameData p_frame;
} bl_VideoFrameData;

BL_STRUCT bl_VideoFrameHeader {
    bl_u16 size;
    bl_VideoFrameHeaderType type;
    bl_VideoFrameData data;
} bl_VideoFrameHeader;
