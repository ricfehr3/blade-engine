#ifndef _BL_EVENT_H_
#define _BL_EVENT_H_

#include "bl_common.h"

/**
 *  Events are tagged with an `bl_EventType` and contain a  `bl_EventParameter`. The
 *  `bl_EventType` is associated with callbacks that register themselves to be
 *  dispatched on an `bl_EventType` match. The `bl_EventParameter` is a union with
 *  default types as well as custom types.
 *
 *  The events can be customized through a set of macros:
 *
 *
 *      BL_CUSTOM_EVENTS_INCLUDE_FILE ->
 *          The headerfile that contains custom event definitions.
 *          Passed into the compiler
 *
 *          example:
 *             gcc -DBL_CUSTOM_EVENTS_INCLUDE_FILE=\"my_events.h\" ...
 *
 *
 *     BL_CUSTOM_EVENTS ->
 *          Defined in BL_CUSTOM_EVENTS_INCLUDE_FILE, contins custom event types.
 *          The name passed will be prefixed with EVENT_TYPE_ and will available
 *          in the `bl_EventType` enum. It uses an X macro to track multiple entries.
 *
 *          example:
 *              #define BL_CUSTOM_EVENTS \
 *                  X(LAVA_INCREASE) \
 *                  X(LEVEL_END) \
 *                  X(ENEMY_TRIGGER)
 *
 *
 *     BL_CUSTOM_EVENT_PARAMETERS ->
 *          Defined in BL_CUSTOM_EVENTS_INCLUDE_FILE, contins custom types to be
 *          included in the `bl_EventParameter` union. It directly puts it in the
 *          union adding a semicolon and newline. Follow example on syntax:
 *
 *          example:
 *              #define BL_CUSTOM_EVENT_PARAMETERS \
 *                  X(MyCoolStruct cool_struct) \
 *                  X(EnemyHitContext hit_context) \
 *                  X(enum SomeCoolType cool_type)
 */

#ifdef BL_CUSTOM_EVENTS_INCLUDE_FILE
#include BL_CUSTOM_EVENTS_INCLUDE_FILE
#endif

// tmp
typedef struct {} bl_Vec2D;

typedef enum {
    BL_EVENT_TYPE_CHANGE_GAME_STATE,
    BL_EVENT_TYPE_APPLY_FORCE,
    #define BL_CUSTOM_EVENT_TYPE_START BL_EVENT_TYPE_APPLY_FORCE
    #ifdef BL_CUSTOM_EVENTS
    #define X(name) BL_EVENT_TYPE_##name,
        BL_CUSTOM_EVENTS
    #undef X
    #endif
    BL_EVENT_TYPE_MAX,
} bl_EventType;

typedef union {
    bl_u32 integer;
    bl_Vec2D vec2d;
    void* ptr;
    #ifdef BL_CUSTOM_EVENT_PARAMETERS
    #define X(name) name;
        BL_CUSTOM_EVENT_PARAMETERS
    #undef X
    #endif
} bl_EventParameter;

typedef struct __attribute__((aligned(BL_ALIGNMENT_SIZE))) {
    bl_EventParameter param;
    bl_EventType type;
} bl_Event;

typedef void (*bl_EventHandler)(bl_Event* event);

void bl_register_event_handler(bl_EventType event_type, bl_EventHandler handler);
void bl_dispatch_events(void);
void bl_push_event(bl_Event* event);

#endif // _BL_EVENT_H_
