/**
 * @file bl_game_state.h
 * @author Big Boi
 * @date 21 Dec 2024
 * @brief File containing blade game states and functions
 */

#ifndef _BL_GAME_STATES_H_
#define _BL_GAME_STATES_H_

#include "bl_common.h"

/**
 * @enum bl_GameStateType
 * @brief Represent all possible game states
 *
 * This enum shows all default game states. They are used
 * to define state determined game logic like controls. Each
 * state is expected to have an entry, update, and exit function
 * for state transitions.
 */
typedef enum {
    /** Initial game state. It is the default state at startup and is used to reset the game*/
    BL_GAME_STATE_INIT,
    /** Display a still image on the screen. Useful for cutscenes */
    BL_GAME_STATE_STILL_IMAGE,
    /** Display and navigate menus. Start/Pause/Options/ whatev...   */
    BL_GAME_STATE_MENU,
    /** Play a video. Useful for cutscenes or intro screens */
    BL_GAME_STATE_VIDEO,
    /** State for fading to and from white/black. */
    BL_GAME_STATE_FADE_TRANSITION,
    /** It's over :( */
    BL_GAME_STATE_GAMEOVER,
    /** Default play state, game running */
    BL_GAME_STATE_PLAYING,
    /** Max state value, used for statically defining sizes like arrays. */
    BL_GAME_STATE_MAX,
} bl_GameStateType;

/** @brief Callback function type for game states */
typedef void (*bl_StateCallback)(void* context);

/**
 * @brief Game state callbacks
 */
BL_STRUCT {
    /** Function called upon transitioning into state */
    bl_StateCallback on_enter_cb;
    /** Function called every frame update */
    bl_StateCallback on_update_cb;
    /** Function called upon exiting a state */
    bl_StateCallback on_exit_cb;
} bl_GameState;

/**
 * @brief Initialize Game States
 */
void bl_init_game_states(void);

/**
 * @brief Run single frame update for current game state
 */
void bl_run_state_update(void);

/**
 * @brief Register an event to switch game states.
 *
 * @param[in] new_state: State to switch to
 * @param[in] context: A pointer for generic data handled by the state
 *                     callbacks. This is passed to bl_StateCallback[s].
 *                     Currently the pointer must be valid through the
 *                     lifetime of the state. I may change that based
 *                     on how useful that actually is, or how simple it
 *                     is to implement. (It's a lot easier to pass a
 *                     pointer to the event than it would for variable
 *                     struct types. I don't really want to pass a size
 *                     for a memcpy, but that could be fine, idk.
 */
void bl_register_game_state_change_event(bl_GameStateType new_state, void* context);

/**
 * @brief Get current gamestate
 * @returns game state of bl_GameStateType
 */
bl_GameStateType bl_get_current_game_state(void);

#endif // _BL_GAME_STATES_H_
