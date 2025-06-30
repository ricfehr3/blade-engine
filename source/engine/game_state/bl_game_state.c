#include "bl_event.h"
#include "bl_game_state.h"

#include "bl_game_state_still_image.h"
#include "bl_game_state_playing.h"

/////┌─────────────────────────────────────────────────────┐/////
/////│                                                     │/////
/////│                Static Variables                     │/////
/////│                                                     │/////
/////└─────────────────────────────────────────────────────┘/////

static const bl_GameState _game_states[BL_GAME_STATE_MAX] = {
    [BL_GAME_STATE_INIT] = {
        .on_enter_cb = BL_NULL,
        .on_update_cb = BL_NULL,
        .on_exit_cb = BL_NULL,
    },
    [BL_GAME_STATE_STILL_IMAGE] = {
        .on_enter_cb = bl_game_state_still_image_entry_cb,
        .on_update_cb = bl_game_state_still_image_update_cb,
        .on_exit_cb = bl_game_state_still_image_exit_cb,
    },
    [BL_GAME_STATE_MENU] = {
        .on_enter_cb = BL_NULL,
        .on_update_cb = BL_NULL,
        .on_exit_cb = BL_NULL,
    },
    [BL_GAME_STATE_VIDEO] = {
        .on_enter_cb = BL_NULL,
        .on_update_cb = BL_NULL,
        .on_exit_cb = BL_NULL,
    },
    [BL_GAME_STATE_FADE_TRANSITION] = {
        .on_enter_cb = BL_NULL,
        .on_update_cb = BL_NULL,
        .on_exit_cb = BL_NULL,
    },
    [BL_GAME_STATE_GAMEOVER] = {
        .on_enter_cb = BL_NULL,
        .on_update_cb = BL_NULL,
        .on_exit_cb = BL_NULL,
    },
    [BL_GAME_STATE_PLAYING] = {
        .on_enter_cb = bl_game_state_playing_entry_cb,
        .on_update_cb = bl_game_state_playing_update_cb,
        .on_exit_cb = bl_game_state_playing_exit_cb,
    },
};

static bl_GameStateType _current_state = BL_GAME_STATE_INIT;

/////┌─────────────────────────────────────────────────────┐/////
/////│                                                     │/////
/////│            Static Function Declarations             │/////
/////│                                                     │/////
/////└─────────────────────────────────────────────────────┘/////

static inline void _check_and_run_state_callback(bl_StateCallback cb, void* context);
static void _change_state_event_handler(const bl_Event* p_event);
static void _change_state(bl_GameStateType new_state, void* context);


/////┌─────────────────────────────────────────────────────┐/////
/////│                                                     │/////
/////│                Header Implementations               │/////
/////│                                                     │/////
/////└─────────────────────────────────────────────────────┘/////

// Register event for state changes
void bl_game_states_init(void) {
    bl_register_event_handler(BL_EVENT_TYPE_CHANGE_GAME_STATE, _change_state_event_handler);
}

// Run update callback of current state (if it exitst :) )
void bl_run_state_update(void) {
    _check_and_run_state_callback(_game_states[_current_state].on_update_cb, BL_NULL);
}

void bl_register_game_state_change_event(bl_GameStateType new_state, void* context) {
    bl_Event change_state_event;
    change_state_event.type = BL_EVENT_TYPE_CHANGE_GAME_STATE;
    change_state_event.param1.integer = new_state;
    change_state_event.param2.pointer = context;

    bl_push_event(change_state_event);
}

bl_GameStateType bl_get_current_game_state(void) {
    return _current_state;
}

/////┌─────────────────────────────────────────────────────┐/////
/////│                                                     │/////
/////│            Static Function Implementations          │/////
/////│                                                     │/////
/////└─────────────────────────────────────────────────────┘/////

// Check if callback is NULL then run accordingly
static inline void _check_and_run_state_callback(bl_StateCallback cb, void* context) {
    if(cb) {cb(context);}
}

// Handler for EVENT_TYPE_CHANGE_GAME_STATE
static void _change_state_event_handler(const bl_Event* p_event) {
    bl_GameStateType new_state = p_event->param1.integer;
    void* context = p_event->param2.pointer;
    _change_state(new_state, context);
}

// Change the state, run exit and entry callbacks
static void _change_state(bl_GameStateType new_state, void* context) {
    _check_and_run_state_callback(_game_states[_current_state].on_exit_cb, BL_NULL);
    _current_state = new_state;
    _check_and_run_state_callback(_game_states[_current_state].on_enter_cb, context);
}
