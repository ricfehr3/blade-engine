#include "bl_event.h"

#define NULL (void*)0

#define BL_MAX_EVENT_HANDLERS 8   // maximum number of handlers per event type
#define BL_MAX_EVENTS         64

bl_EventHandler _handlers[BL_EVENT_TYPE_MAX][BL_MAX_EVENT_HANDLERS];

static bl_Event* pop_event(void);

bl_Event _event_queue[BL_MAX_EVENTS];
bl_s32 _event_queue_head = 0;
bl_s32 _event_queue_tail = 0;

void register_event_handler(bl_EventType event_type, bl_EventHandler handler) {
    for(bl_s32 i = 0; i < BL_MAX_EVENT_HANDLERS; i++) {
        if(_handlers[event_type][i] == NULL) {
            _handlers[event_type][i] = handler;
            return;
        }
    }
}

void dispatch_events(void) {
    bl_Event* p_event;
    while((p_event = pop_event()) != NULL) {
        for(int i = 0; i < BL_MAX_EVENT_HANDLERS; i++) {
            if(_handlers[p_event->type][i] != NULL) {
                _handlers[p_event->type][i](p_event);
            }
        }
    }
}

void push_event(bl_Event* p_event) {
    _event_queue[_event_queue_tail] = *p_event;
    _event_queue_tail = (_event_queue_tail + 1) % BL_MAX_EVENTS;
}

static bl_Event* pop_event(void) {
    if(_event_queue_head == _event_queue_tail) {
        return NULL; // no more events
    }

    bl_Event* event = &_event_queue[_event_queue_head];
    _event_queue_head = (_event_queue_head + 1) % BL_MAX_EVENTS;

    return event;
}
