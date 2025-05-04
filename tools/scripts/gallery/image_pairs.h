#ifndef IMAGE_PAIR_IMPL_H
#define IMAGE_PAIR_IMPL_H

BL_STRUCT GalleryImagePair {
    bl_u32 hi_res;
    bl_u32 low_res;
} GalleryImagePair;

#define IMAGE_PAIR_NUM 6
static GalleryImagePair _image_pairs[IMAGE_PAIR_NUM] = {
    {
        .hi_res = BL_IMAGE_FILE0_8BPP,
        .low_res = BL_IMAGE_FILE0_4BPP
    },
    {
        .hi_res = BL_IMAGE_FILE1_8BPP,
        .low_res = BL_IMAGE_FILE1_4BPP
    },
    {
        .hi_res = BL_IMAGE_FILE2_8BPP,
        .low_res = BL_IMAGE_FILE2_4BPP
    },
    {
        .hi_res = BL_IMAGE_FILE3_8BPP,
        .low_res = BL_IMAGE_FILE3_4BPP
    },
    {
        .hi_res = BL_IMAGE_FILE4_8BPP,
        .low_res = BL_IMAGE_FILE4_4BPP
    },
    {
        .hi_res = BL_IMAGE_FILE5_8BPP,
        .low_res = BL_IMAGE_FILE5_4BPP
    },
};

#endif // IMAGE_PAIR_IMPL_H
