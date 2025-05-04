/**
 * @file bl_timer.h
 * @author Big Boi
 * @date 12 March 2025
 * @brief File containing a frame timer instance for delineating callbacks
 * to run after N amount of game frames
 */

#ifndef _BL_TIMER_H_
#define _BL_TIMER_H_

#include "bl_common.h"

/**
 * @brief Callback type for timer events.
 *
 * @param[in] p_context: Pointer for callback on timer completion
 */
typedef void (*bl_TimerCallback)(void* p_context);

/**
 * @brief Timer with a resolution of the target framerate. For GBA this is
 * 1/60 seconds, matching the 60 FPS framerate with it's vsync timing.
 *
 * The frame timer will subtract the interval_frames until it reaches 0, then
 * call the callback. The timer won't loop and must be reinitialized or have it's
 * interval_frames reset in the callback.
 */
BL_STRUCT {
    /** Timer interval in frames 1/60s */
    bl_u32 interval_frames;
    /** Initial timer interval in frames 1/60s */
    bl_u32 init_interval_frames;
    /** Function to call when timer expires */
    bl_TimerCallback callback;
    /** Context to pass to the callback */
    void* p_context;
    /** Indicator for the timer running */
    bl_bool is_running;
} bl_FrameTimer;

/**
 * @brief Initialize a frame timer. Instances are statically stored, and a simple allocator
 * is used to hand out timers based on an iterator, up to @ref BL_MAX_FRAME_TIMERS
 * @param[in] interval_frames: Number of frames to count until callback is called
 * @param[in] callback: Callback function to run on timer completion
 * @param[in] p_context: Abstract pointer to pass to callback
 * @return Valid pointer to a bl_FrameTimer if successful, otherwise BL_NULL
 */
bl_FrameTimer* bl_frame_timer_get(
    bl_u32 interval_frames,
    bl_TimerCallback callback,
    void* p_context);

/**
 * @brief Delete a frame timer. Originally created from @ref bl_frame_timer_get
 * @param[in] p_timer: Pointer to frame timer to delete
 */
void bl_frame_timer_delete(bl_FrameTimer* p_timer);

/**
 * @brief Start a frame timer.
 * @param[in] p_timer: Pointer to frame timer to start
 */
void bl_frame_timer_start(bl_FrameTimer* p_timer);

/**
 * @brief Restart a frame timer.
 * @param[in] p_timer: Pointer to frame timer to start
 */
void bl_frame_timer_restart(bl_FrameTimer* p_timer);

/**
 * @brief Stop a frame timer.
 * @param[in] p_timer: Pointer to frame timer to stop
 */
void bl_frame_timer_stop(bl_FrameTimer* p_timer);

/**
 * @brief Initialize the frame timers subsystem
 */
void bl_frame_timers_init(void);

/**
 * @brief Update the frame timers subsystem
 */
void bl_frame_timers_update(void);

#endif /* _BL_TIMER_H_ */
