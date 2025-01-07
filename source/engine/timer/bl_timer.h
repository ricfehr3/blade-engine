#ifndef _BL_TIMER_H_
#define _BL_TIMER_H_

#include "bl_common.h"

// Callback type for timer events
typedef void (*bl_TimerCallback)(void* p_context);

typedef struct {
    bl_u32 interval_frames;     // Timer interval in frames 1/60 s
    bl_TimerCallback callback;  // Function to call when timer expires
    void* p_context;            // Context to pass to the callback
    bl_bool is_running;         // Indicates if the timer is running
} bl_FrameTimer;

// Initialize a timer
// NULL if full, otherwise pointer
bl_FrameTimer* bl_frame_timer_get(
    bl_u32 interval_frames,
    bl_TimerCallback callback,
    void* p_context);

void bl_frame_timer_delete(bl_FrameTimer* p_timer);

// Start the timer
void bl_frame_timer_start(bl_FrameTimer* p_timer);

// Stop the timer
void bl_frame_timer_stop(bl_FrameTimer* p_timer);

void bl_frame_timers_init(void);

void bl_frame_timers_update(void);

#endif /* _BL_TIMER_H_ */
