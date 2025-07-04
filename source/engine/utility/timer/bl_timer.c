#include "bl_timer.h"

static void _frame_timer_tick(bl_FrameTimer* p_timer);

#define BL_MAX_FRAME_TIMERS 16

typedef struct {
    bl_FrameTimer timer;
    bl_bool in_use;
} bl_FrameTimerEntry;

static bl_FrameTimerEntry _frame_timers[BL_MAX_FRAME_TIMERS] = {0};

bl_FrameTimer* bl_frame_timer_get(
    bl_u32 interval_frames,
    bl_TimerCallback callback,
    void* p_context) {
    for(bl_u32 i = 0; i < BL_MAX_FRAME_TIMERS; i++) {
        if(!_frame_timers[i].in_use) {
            bl_FrameTimer* p_timer = &_frame_timers[i].timer;
            p_timer->interval_frames = interval_frames;
            p_timer->init_interval_frames = interval_frames;
            p_timer->callback = callback;
            p_timer->p_context = p_context;
            p_timer->is_running = bl_false;
            _frame_timers[i].in_use = bl_true;
            return p_timer;
        }
    }

    return BL_NULL;
}

void bl_frame_timer_delete(bl_FrameTimer* p_timer) {
    for(bl_u32 i = 0; i < BL_MAX_FRAME_TIMERS; i++) {
        if(_frame_timers[i].in_use && &_frame_timers[i].timer == p_timer) {
            bl_frame_timer_stop(&_frame_timers[i].timer);
            _frame_timers[i].in_use = bl_false;
        }
    }
}

void bl_frame_timer_start(bl_FrameTimer* p_timer) {
    p_timer->is_running = bl_true;
}

void bl_frame_timer_restart(bl_FrameTimer* p_timer) {
    p_timer->is_running = bl_true;
    p_timer->interval_frames = p_timer->init_interval_frames;
}

void bl_frame_timer_stop(bl_FrameTimer* p_timer) {
    p_timer->is_running = bl_false;
}

void bl_frame_timers_init(void) {
    for(bl_u32 i = 0; i < BL_MAX_FRAME_TIMERS; i++) {
        _frame_timers[i].in_use = bl_false;
    }
}

void bl_frame_timers_update(void) {
    for(bl_u32 i = 0; i < BL_MAX_FRAME_TIMERS; i++) {
        if(_frame_timers[i].in_use && _frame_timers[i].timer.is_running) _frame_timer_tick(&_frame_timers[i].timer);
    }
}

static void _frame_timer_tick(bl_FrameTimer* p_timer) {
    if(--p_timer->interval_frames <= 0) {
        p_timer->is_running = bl_false;
        p_timer->callback(p_timer->p_context);
    }
}
