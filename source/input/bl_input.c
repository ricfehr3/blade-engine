#include "bl_common.h"
#include "bl_input.h"

void bl_poll_input() {
#ifdef BL_INPUT_POLL_OVERRIDE
    BL_INPUT_POLL_OVERRIDE;
#else
    #warning "BL_INPUT_POLL_OVERRIDE is not defined! No input will be processed."
#endif
}
