#ifndef _BL_GAME_STATES_H_
#define _BL_GAME_STATES_H_

#include "bl_common.h"

typedef enum {
    BL_GAME_STATE_INIT,
    BL_GAME_STATE_STILL_IMAGE,
    BL_GAME_STATE_MENU,
    BL_GAME_STATE_CUTSCENE,
    BL_GAME_STATE_FADE_TRANSITION,
    BL_GAME_STATE_GAMEOVER,
    BL_GAME_STATE_PLAYING,
    BL_GAME_STATE_MAX,
} bl_GameStateType;

// used for all state handlers
typedef void (*bl_StateCallback)(void* context);

BL_STRUCT {
    bl_StateCallback on_enter_cb;
    bl_StateCallback on_update_cb;
    bl_StateCallback on_exit_cb;
} bl_GameState;

void bl_init_game_states(void);
void bl_run_state_update(void);
void bl_register_game_state_change_event(bl_GameStateType new_state, void* context);
bl_GameStateType bl_get_current_game_state(void);

#endif // _BL_GAME_STATES_H_
