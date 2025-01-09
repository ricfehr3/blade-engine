#ifndef _BLADE_H_
#define _BLADE_H_

#include "bl_common.h"

#ifdef BL_PLATFORM_GBA
    #include "bl_gba.h"
#endif

void bl_init(void);
void bl_run(void);

#endif // _BLADE_H_
