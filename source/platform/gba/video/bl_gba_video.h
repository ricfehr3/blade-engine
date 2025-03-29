#ifndef _BL_GBA_VIDEO_H_
#define _BL_GBA_VIDEO_H_

#include "bl_video.h"
#include "bl_gba.h"

#define BL_MAX_VIDEO_DESCRIPTION_STRING_SIZE 128
#define BL_MAX_FILL_QUEUE_ENTRIES 4

#define BUILD_VIDEO_DATA(tiles, tileLen, map, mapLen, offsets, offsetLen, pal, palLen) \
    {                                                                                  \
        .movieTiles =                                                                  \
        {                                                                              \
            .itr = 0,                                                                  \
            .len = tileLen,                                                            \
            .array = (bl_u32*)tiles,                                                   \
        },                                                                             \
        .movieMap =                                                                    \
        {                                                                              \
            .itr = 0,                                                                  \
            .len = mapLen,                                                             \
            .array = (bl_u16*)map,                                                     \
        },                                                                             \
        .seOffsets =                                                                   \
        {                                                                              \
            .itr = 0,                                                                  \
            .len = offsetLen,                                                          \
            .array = (bl_u16*)offsets,                                                 \
        },                                                                             \
        .palette =                                                                     \
        {                                                                              \
            .itr = 0,                                                                  \
            .len = palLen,                                                             \
            .array = (bl_u16*)pal,                                                     \
        },                                                                             \
        .seRowTracker = 0,                                                             \
        .seIndexTracker = 0,                                                           \
    },

#define BUILD_VIDEO_DATA_BY_NAME(name) \
    BUILD_VIDEO_DATA(                  \
        name##Tiles,                   \
        name##Tiles_Len,               \
        name##Map,                     \
        name##Map_Len,                 \
        name##Offsets,                 \
        name##Tiles_Len,               \
        name##Pal,                     \
        name##PalLen                   \
    )

#define BUILD_VIDEO_BY_NAME(name, desc)                                 \
    {                                                                   \
        .videoPlayerData = BUILD_VIDEO_DATA_BY_NAME(name)               \
        .songInfo        = BUILD_SONG_INFO_BY_NAME(name)                \
        .albumGraphic    = BUILD_OBJ_GRAPHIC_DATA_BY_NAME(name##_pic)   \
        .description     = desc                                         \
    },

typedef struct {
	bl_u32 cbb;
	bl_u32 sbb;
	bl_u32 bg;
} bl_GbaBankInfo;

typedef struct {
	bl_u32 writeTracker;
    bl_GbaBankInfo primaryBankInfo;
    bl_GbaBankInfo secondaryBankInfo;
    bl_GbaBankInfo inactiveBankInfo;
} bl_GbaVideoCharBank;

typedef struct {
    bl_u32FatPtr movieTiles;
    bl_u16FatPtr movieMap;
    bl_u16FatPtr seOffsets;
    bl_u16FatPtr palette;
    bl_u32 seRowTracker;
    bl_u32 seIndexTracker;
} bl_GbaVideoData;

typedef struct {
    bl_GbaVideoCharBank videoCharBank;
    bl_GbaVideoData videoData;
} bl_GbaVideoPlayer;

typedef struct {
	bl_GbaVideoPlayer* p_videoPlayer;
	bl_u32 cbb;
	bl_u32 tracker;
} bl_GbaFillQueueEntry;

bl_VideoPlayer* bl_gba_video_player_create(void);
void bl_gba_video_player_destroy(bl_VideoPlayer* p_video_player);

#endif // _BL_GBA_VIDEO_H_
