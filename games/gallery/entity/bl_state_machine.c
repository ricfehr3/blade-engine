#include "bl_state_machine.h"

void bl_state_machine_set_cb(bl_StateMachine state_machine,
                                        bl_StateMachineCallbacks cb,
                                        bl_u32 state) {
    state_machine.p_cb[state] = cb;
}

void bl_statemachine_set_state(bl_StateMachine state_machine, bl_u32 new_state) {
    if(state_machine.current_state == new_state) return;

    state_machine.p_cb[state_machine.current_state].on_exit(BL_NULL);
    state_machine.current_state = new_state;
    state_machine.p_cb[state_machine.current_state].on_entry(BL_NULL);
}
