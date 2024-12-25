/**
 * @file bl_queue.h
 * @author Big Boi
 * @date 17 Dec 2024
 * @brief File containing a generic queue with associated function and helper macros.
 *
 */

#ifndef _BL_QUEUE_H_
#define _BL_QUEUE_H_

#include "bl_common.h"
#include "bl_memory.h"

/**
 * @struct bl_Queue
 * @brief A generic queue
 */
typedef struct bl_Queue {
    void* p_entries;  /** Allocated array of subtype, e.g. int myarr[32]. */
    bl_s32 head;      /** Index location of the queue's head */
    bl_s32 tail;      /** Index location of the queue's tail */
    bl_u32 size;      /** Size of individual element in bytes. **Must be on 4 byte boundry** */
    bl_u32 len;       /** @param[in] bl_s32 len: length of p_entries array */
} bl_Queue;

/**
 * @brief Check if a queue is full
 * @param[in] bl_Queue* p_queue: pointer to a non-NULL bl_Queue
 * @returns True if full, false otherwise.
 */
bl_bool bl_queue_is_full(bl_Queue* p_queue);

/**
 * @brief Check if a queue is empty
 * @param[in] bl_Queue* p_queue: pointer to a non-NULL bl_Queue
 * @returns True if empty, false otherwise.
 */
bl_bool bl_queue_is_empty(bl_Queue* p_queue);

/**
 * @brief Peek into the next value in a queue
 * @param[in] bl_Queue* p_queue: pointer to a non-NULL bl_Queue
 * @param[in] void* p_entry: pointer to a non-NULL value of type initialized with queue
 * @returns True queue has data to peek at, False otherwise.
 */
bl_bool bl_peek(bl_Queue* p_queue, void* p_entry);

/**
 * @brief Dequeue from the queue fifo. This is not intended to be used by clients directly.
 *        Rather this should be called from the BL_DEQUEUE macro. Note that the pointer
 *        returned by this function is not intended to be used directly and should be copied
 *        or used immediately. It points to the internal array and the data could be overridden
 *        at any point.
 * @param[in] bl_Queue* p_queue: pointer to a non-NULL bl_Queue
 * @returns NULL if there is no data to dequeue, otherwise return a pointer to the dequeue'd data
 */
void* _bl_dequeue_generic(bl_Queue* p_queue);

/**
 * @brief Enqueue an item into the fifo. This is not intended to be used by the client directly.
 *        Rather this should be called from the BL_ENQUEUE macro.
 * @param[in] bl_Queue* p_queue: pointer to a non-NULL bl_Queue
 * @param[in] void* p_entry: pointer to a non-NULL value of type initialized with queue
 */
void _bl_enqueue_generic(bl_Queue* p_queue, void* p_entry);

/**
 * @def BL_MAKE_STATIC_QUEUE(name, type, length)
 * @brief Convenience macro to create a static queue with an associated static array
 * @param[in] name: variable name
 * @param[in] type: type the queue will hold (int, char, struct something...)
 * @param[in] length: length of queue
 */
#define BL_MAKE_STATIC_QUEUE(name, type, length)            \
    static type arr[length] = {};                           \
    static BL_MAKE_QUEUE(name, type, length, arr)

/**
 * @def BL_MAKE_QUEUE(name, type, length, array)
 * @brief Convenience macro to make a default generic queue.
 * @param[in] void* p_entries: Allocated array of subtype, e.g. int myarr[32].
 * @param[in] bl_s32 size: Size of individual element in bytes. **Must be on 4 byte boundry**
 * @param[in] bl_s32 length: length of p_entries array
 */
#define BL_MAKE_QUEUE(name, type, length, array)            \
    bl_Queue name = {                                       \
        .p_entries = (void*)array,                          \
        .head = 0,                                          \
        .tail = 0,                                          \
        .size = sizeof(type),                               \
        .len = length,                                      \
    };                                                      \

/**
 * @def BL_ENQUEUE(p_queue, p_entry)
 * @brief Convenience macro to enqueue an item into a queue. This internally only calls
 *        _bl_enqueue_generic(...) but is provided as a macro to match styles with the
 *        much more useful "BL_DEQUEUE" macro
 * @param[in] p_queue: Pointer to a non-NULL bl_Queue.
 * @param[in] p_entry: Pointer to a non-NULL pointer of the queue internal array type
 *                     to value to enqueue.
 */
#define BL_ENQUEUE(p_queue, p_entry)                        \
    _bl_enqueue_generic(p_queue, (void*)p_entry);

/**
 * @def BL_DEQUEUE(p_queue, type)
 * @brief Convenience macro to make a default generic queue.
 * @param[in] void* p_entries: Allocated array of subtype, e.g. int myarr[32].
 * @param[in] bl_s32 size: Size of individual element in bytes. **Must be on 4 byte boundry**
 * @param[in] bl_s32 length: length of p_entries array
 */
#define BL_DEQUEUE(p_queue, p_entry, type)                  \
({                                                          \
    type* _p_entry = (type*)_bl_dequeue_generic(p_queue);   \
    bl_bool _result;                                        \
    if(_p_entry) {                                          \
        *p_entry = *_p_entry;                               \
        _result =  bl_true;                                 \
    } else {                                                \
        *p_entry = (type){0};                               \
        _result =  bl_false;                                \
    }                                                       \
    _result;                                                \
})

#endif // _BL_QUEUE_H_
