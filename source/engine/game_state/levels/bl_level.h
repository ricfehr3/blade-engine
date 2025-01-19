#ifndef _BL_LEVEL_H_
#define _BL_LEVEL_H_

#include "bl_common.h"

typedef bl_GeneralCallback bl_LevelCallback;
typedef bl_u32 bl_level;

/**
 * @brief Level Callbacks.
 */
BL_STRUCT {
    /** Function called upon transitioning into state */
    bl_LevelCallback on_enter_cb;
    /** Function called every frame update */
    bl_LevelCallback on_update_cb;
    /** Function called upon exiting a state */
    bl_LevelCallback on_exit_cb;
} bl_LevelCallbacksInfo;

// need to register in order of levels
void bl_register_level_callback(const bl_LevelCallbacksInfo callbacks);
bl_level bl_level_get(void);
void bl_register_level_change_event(bl_level level);

bl_u32 bl_level_num_registered(void);

void bl_level_init(void);
void bl_level_frame(void);

#endif // _BL_LEVEL_H_
