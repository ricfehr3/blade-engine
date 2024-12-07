#ifndef _EVENT_H_
#define _EVENT_H_

/**
 *  Events are tagged with an `EventType` and contain a  `EventParameter`. The
 *  `EventType` is associated with callbacks that register themselves to be
 *  dispatched on an `EventType` match. The `EventParameter` is a union with
 *  default types as well as custom types.
 *
 *  The events can be customized through a set of macros:
 *
 *      CUSTOM_EVENTS_INCLUDE_FILE ->
 *          The headerfile that contains custom event definitions.
 *          Passed into the compiler
 *
 *          example:
 *             gcc -DCUSTOM_EVENTS_INCLUDE_FILE=\"my_events.h\" ...
 *
 *
 *     CUSTOM_EVENTS ->
 *          Defined in CUSTOM_EVENTS_INCLUDE_FILE, contins custom event types.
 *          The name passed will be prefixed with EVENT_TYPE_ and will available
 *          in the `EventType` enum. It uses an X macro to track multiple entries.
 *
 *          example:
 *              #define CUSTOM_EVENTS \
 *                  X(LAVA_INCREASE) \
 *                  X(LEVEL_END) \
 *                  X(ENEMY_TRIGGER)
 *
 *
 *     CUSTOM_EVENT_PARAMETERS ->
 *          Defined in CUSTOM_EVENTS_INCLUDE_FILE, contins custom types to be
 *          included in the `EventParameter` union. It directly puts it in the
 *          union adding a semicolon and newline. Follow example on syntax:
 *
 *          example:
 *              #define CUSTOM_EVENT_PARAMETERS \
 *                  X(MyCoolStruct cool_struct) \
 *                  X(EnemyHitContext hit_context) \
 *                  X(enum SomeCoolType cool_type)
 */

#ifdef CUSTOM_EVENTS_INCLUDE_FILE
#include CUSTOM_EVENTS_INCLUDE_FILE
#endif

// tmp
typedef struct {} Vec2D;

typedef enum {
    EVENT_TYPE_CHANGE_GAME_STATE,
    EVENT_TYPE_APPLY_FORCE,
    #define CUSTOM_EVENT_TYPE START EVENT_TYPE_APPLY_FORCE
    #ifdef CUSTOM_EVENTS
    #define X(name) EVENT_TYPE_##name,
        CUSTOM_EVENTS
    #undef X
    #endif
    EVENT_TYPE_MAX,
} EventType;

typedef union {
    int integer;
    Vec2D vec2d;
    void* ptr;
    #ifdef CUSTOM_EVENT_PARAMETERS
    #define X(name) name;
        CUSTOM_EVENT_PARAMETERS
    #undef X
    #endif
} EventParameter;

typedef struct {
    EventParameter param;
    EventType type;
} Event;

typedef void (*EventHandler)(Event* event);

void register_event_handler(EventType event_type, EventHandler handler);
void dispatch_events(void);
void push_event(Event* event);

#endif // _EVENT_H_
