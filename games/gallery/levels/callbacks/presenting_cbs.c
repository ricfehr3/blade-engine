#include "presenting_cbs.h"

#include "bl_state_machine.h"

static void _on_entry(void* p_context) {

}

static void _on_exit(void* p_context) {

}

bl_StateMachineCallbacks get_presenting_cbs(void) {
    static bl_StateMachineCallbacks callbacks;
    callbacks.on_entry = _on_entry;
    callbacks.on_exit = _on_exit;
    return callbacks;
}
