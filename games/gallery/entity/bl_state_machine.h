#ifndef BL_STATE_MACHINE_H_
#define BL_STATE_MACHINE_H_

#include "bl_common.h"

BL_STRUCT bl_StateMachineCallbacks {
    bl_GeneralCallback on_entry;
    bl_GeneralCallback on_exit;
} bl_StateMachineCallbacks;

BL_STRUCT bl_StateMachine {
    bl_StateMachineCallbacks* p_cb;
    bl_u32 current_state;
} bl_StateMachine;

#define BL_MAKE_STATE_MACHINE_STATIC(name, size)                       \
    static bl_StateMachineCallbacks name##_cb [ size ];              \
    static bl_StateMachine name##_state_machine = { .p_cb = name##_cb, .current_state = 0 };

void bl_state_machine_set_cb(bl_StateMachine state_machine,
                             bl_StateMachineCallbacks cb,
                             bl_u32 state);

void bl_statemachine_set_state(bl_StateMachine state_machine, bl_u32 new_state);

#endif // BL_STATE_MACHINE_H_
