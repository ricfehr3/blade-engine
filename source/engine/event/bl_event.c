#include "bl_event.h"
#include "bl_queue.h"

static bl_bool _pop_event(bl_Event* p_event);

BL_DEFINE_TYPED_QUEUE(bl_Event);
BL_MAKE_TYPED_QUEUE(_event_queue, BL_MAX_QUEUE_EVENTS, bl_Event);

static bl_EventHandler _handlers[BL_EVENT_TYPE_MAX][BL_MAX_EVENT_HANDLERS] = {0};

void bl_events_init(void) {
    BL_MEMSET(_handlers, 0, sizeof(_handlers));
}

//TODO add a deregisters
bl_bool bl_register_event_handler(bl_EventType event_type, bl_EventHandler handler) {
    // verify that the handler is not already registered
    for(bl_s32 i = 0; i < BL_MAX_EVENT_HANDLERS; i++) {
        if(_handlers[event_type][i] == handler) {
            return bl_true;
        }
    }

    for(bl_s32 i = 0; i < BL_MAX_EVENT_HANDLERS; i++) {
        if(_handlers[event_type][i] == BL_NULL) {
            _handlers[event_type][i] = handler;
            return bl_true;
        }
    }

    return bl_false;
}

void bl_dispatch_events(void) {
    bl_Event event;
    while(_pop_event(&event)) {
        for(int i = 0; i < BL_MAX_EVENT_HANDLERS; i++) {
            if(_handlers[event.type][i] != BL_NULL) {
                _handlers[event.type][i](&event);
            }
        }
    }
}

bl_bool bl_push_event(bl_Event event) {
    return BL_ENQUEUE(&_event_queue, event, bl_Event);
}

static bl_bool _pop_event(bl_Event* p_event) {
    return BL_DEQUEUE(&_event_queue, p_event, bl_Event);
}
