// Sine and Cosine Lookup Table
// Table Size: 360
// Scale Factor: 10000

#ifndef _BL_SIN_COS_LOOKUP_H_
#define _BL_SIN_COS_LOOKUP_H_

#define BL_TABLE_SIZE 360

#include "bl_common.h"
// Sine Lookup Table
bl_fixed bl_sin_lut(bl_u32 degrees);
bl_fixed bl_cos_lut(bl_u32 degrees);
#endif // _BL_SIN_COS_LOOKUP_H_
