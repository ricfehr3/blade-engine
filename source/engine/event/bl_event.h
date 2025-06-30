/**
 * @file bl_event.h
 * @author Big Boi
 * @date 23 Dec 2024
 * @brief File containing blade event information and functions
 *
 */

#ifndef _BL_EVENT_H_
#define _BL_EVENT_H_

#include "bl_common.h"
#include "bl_math.h"

#ifdef BL_CUSTOM_EVENTS_INCLUDE_FILE
#include BL_CUSTOM_EVENTS_INCLUDE_FILE
#endif

/**
 * @def BL_MAX_EVENT_HANDLERS
 * @brief Maximum number of handlers per event type
 */
#define BL_MAX_EVENT_HANDLERS 8

/**
 * @def BL_MAX_QUEUE_EVENTS
 * @brief Maximum number of events that can be queue'd
 */
#define BL_MAX_QUEUE_EVENTS  64

/**
 * @enum bl_EventType
 * @brief Events are tagged with an `bl_EventType` and contain a  `bl_EventParameter`. The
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
 *
 * TODO: Make sub types of events, physics events should be different
 * from game events.
 */
typedef enum {
    /** An event to queue a game state change, see @ref bl_GameStateType */
    BL_EVENT_TYPE_CHANGE_GAME_STATE,
    /** An event to queue a level change.  */
    BL_EVENT_TYPE_CHANGE_LEVEL,
    /** An event to apply a force an entity with physics. */
    BL_EVENT_TYPE_APPLY_FORCE,
    #define BL_CUSTOM_EVENT_TYPE_START BL_EVENT_TYPE_APPLY_FORCE
    #ifdef BL_CUSTOM_EVENTS
    #define X(name) BL_EVENT_TYPE_##name,
        BL_CUSTOM_EVENTS
    #undef X
    #endif
    /** A value to represent a "null" event for testing. */
    BL_EVENT_TYPE_EMPTY,
    /** Max event type value, used for static definitions. */
    BL_EVENT_TYPE_MAX,
} bl_EventType;

/**
 * @union bl_EventParameter
 * @brief Parameters that can be passed as arguments defined here.
 * Default parameters cover most types of information passed; But
 * if you need to pass a custom type or struct, it can be defined
 * in BL_CUSTOM_EVENT_PARAMETERS, see bl_EventType
 */
typedef union {
    /** bool argument. */
    bl_bool boolean;
    /** Unsigned 32-bit integer argument. */
    bl_u32 integer;
    /** bl_Vec2D argument. */
    bl_Vec2D vec2d;
    /** void* pointer argument. */
    void* pointer;
    #ifdef BL_CUSTOM_EVENT_PARAMETERS
    #define X(name) name;
        BL_CUSTOM_EVENT_PARAMETERS
    #undef X
    #endif
} bl_EventParameter;

/**
 * @brief A struct to hold information for an event, with a given
 * type an optional parameters
 */
BL_STRUCT {
    /** bl_EventParameter argument. */
    bl_EventParameter param1;
    /** bl_EventParameter argument. */
    bl_EventParameter param2;
    /** Type of event. */
    bl_EventType type;
} bl_Event;

/**
 * @brief Function pointer type for event callbacks
 */
typedef void (*bl_EventHandler)(const bl_Event* p_event);

/**
 * @brief Initialize or Reset event system
 */
void bl_events_init(void);

/**
 * @brief Register an event and it's callback into the event system
 * @param[in] event_type: Type of  bl_EventType that will dispatch the
 * callback function.
 * @param[in] handler: bl_EventHandler to be called on event dispatch
 * @returns true if registered successfully, false otherwise
 */
bl_bool bl_register_event_handler(bl_EventType event_type, bl_EventHandler handler);

/**
 * @brief Process event queue completely. Called per update frame.
 */
void bl_dispatch_events(void);

/**
 * @brief Push an event into the queue
 * @param[in] event: bl_Event to be queued. Note that it is copied here
 * then memcpy'd in BL_ENQUEUE. I prefer the type safety, but copies can
 * be minimalized here if it becomes a problem.
 * @returns bl_false if queue is full, bl_true otherwise
 */
bl_bool bl_push_event(bl_Event event);

#endif // _BL_EVENT_H_
