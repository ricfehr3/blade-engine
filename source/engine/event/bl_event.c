#include "bl_event.h"
#include "bl_queue.h"

#define BL_MAX_EVENT_HANDLERS 8   // maximum number of handlers per event type
#define BL_MAX_EVENTS         64

bl_EventHandler _handlers[BL_EVENT_TYPE_MAX][BL_MAX_EVENT_HANDLERS];

static bl_Event* _pop_event(void);

static bl_Event _event_queue_array[BL_MAX_EVENTS] = {0};
static BLQueue _event_queue = {
    .p_entries = _event_queue_array,
    .head = 0,
    .tail = 0,
    .size = sizeof(bl_Event),
    .len = BL_MAX_EVENTS,
};

void bl_register_event_handler(bl_EventType event_type, bl_EventHandler handler) {
    for(bl_s32 i = 0; i < BL_MAX_EVENT_HANDLERS; i++) {
        if(_handlers[event_type][i] == BL_NULL) {
            _handlers[event_type][i] = handler;
            return;
        }
    }
}

void bl_dispatch_events(void) {
    bl_Event* p_event = BL_NULL;
    do {
        p_event = _pop_event();
        if(!p_event) break;

        for(int i = 0; i < BL_MAX_EVENT_HANDLERS; i++) {
            if(_handlers[p_event->type][i] != BL_NULL) {
                _handlers[p_event->type][i](p_event);
            }
        }
    } while(p_event != BL_NULL);
}

void bl_push_event(bl_Event* p_event) {
    bl_enqueue(&_event_queue, (void*)p_event);
}

static bl_Event* _pop_event(void) {
    bl_Event* p_event = BL_NULL;
    bl_dequeue(&_event_queue, (void**)&p_event);

    return p_event;
}
