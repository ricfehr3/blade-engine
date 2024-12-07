#include "event.h"

#define NULL (void*)0

#define MAX_HANDLERS 8 // maximum number of handlers per event type
#define MAX_EVENTS   64

EventHandler _handlers[EVENT_TYPE_MAX][MAX_HANDLERS];

static Event* pop_event(void);

Event _event_queue[MAX_EVENTS];
int _event_queue_head = 0;
int _event_queue_tail = 0;

void register_event_handler(EventType event_type, EventHandler handler) {
    for(int i = 0; i < MAX_HANDLERS; i++) {
        if(_handlers[event_type][i] == NULL) {
            _handlers[event_type][i] = handler;
            return;
        }
    }
}

void dispatch_events(void) {
    Event* p_event;
    while((p_event = pop_event()) != NULL) {
        for(int i = 0; i < MAX_HANDLERS; i++) {
            if(_handlers[p_event->type][i] != NULL) {
                _handlers[p_event->type][i](p_event);
            }
        }
    }
}

void push_event(Event* p_event) {
    _event_queue[_event_queue_tail] = *p_event;
    _event_queue_tail = (_event_queue_tail + 1) % MAX_EVENTS;
}

static Event* pop_event(void) {
    if(_event_queue_head == _event_queue_tail) {
        return NULL; // no more events
    }

    Event* event = &_event_queue[_event_queue_head];
    _event_queue_head = (_event_queue_head + 1) % MAX_EVENTS;

    return event;
}
