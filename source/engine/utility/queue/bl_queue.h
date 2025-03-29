/**
 * @file bl_queue.h
 * @author Big Boi
 * @date 17 Dec 2024
 * @brief File containing a generic queue with associated function and helper
 * macros.
 *
 */

#ifndef _BL_QUEUE_H_
#define _BL_QUEUE_H_

#include "bl_common.h"
#include "bl_memory.h"

/**
 * @def BL_ENQUEUE(p_queue, entry, type)
 * @brief Convenience macro to enqueue an item into a queue. This internally
 * only calls bl_enqueue_\#\#type(...) but I think it looks better
 * @param[in] p_queue: Pointer to a non-NULL bl_Queue.
 * @param[in] entry: The item to be queued
 * @param[in] type: type, int, float, my_struct, whatev
 * @returns bl_true if successful, bl_false otherwise
 */
#define BL_ENQUEUE(p_queue, entry, type) bl_enqueue_##type(p_queue, entry)

/**
 * @def BL_DEQUEUE(p_queue, p_entry, type)
 * @brief Convenience macro to dequeue from a queue of "type"
 * @param[in] p_queue: Pointer to a non-NULL bl_Queue.
 * @param[in] p_entry: Pointer to non-NULL item of "type", the valued
 * dequeued will go here if successful.
 * @param[in] type: type, int, float, my_struct, whatev
 * @returns bl_true if successful, bl_false otherwise
 */
#define BL_DEQUEUE(p_queue, p_entry, type) bl_dequeue_##type(p_queue, p_entry)

/**
 * @def BL_QUEUE_EMPTY(p_queue, type)
 * @brief Convenience macro to wrap around type specific "is_empty()" function
 * @param[in] p_queue: Pointer to a non-NULL bl_Queue.
 * @param[in] type: type, int, float, my_struct, whatev
 * @returns bl_true if successful, bl_false otherwise
 */
#define BL_QUEUE_EMPTY(p_queue, type) bl_queue_##type_is_empty(p_queue)

/**
 * @def BL_QUEUE_FULL(p_queue, type)
 * @brief Convenience macro to wrap around type specific "is_full()" function
 * @param[in] p_queue: Pointer to a non-NULL bl_Queue.
 * @param[in] type: type, int, float, my_struct, whatev
 * @returns bl_true if successful, bl_false otherwise
 */
#define BL_QUEUE_FULL(p_queue, type) bl_queue_##type_is_full(p_queue)

/**
 * @def BL_QUEUE_PEEK(p_queue, p_entry, type)
 * @brief Convenience macro to wrap around type specific "peek()" function
 * @param[in] p_queue: Pointer to a non-NULL bl_Queue.
 * @param[in] p_entry: Pointer to non-NULL item of "type", the valued
 * @param[in] type: type, int, float, my_struct, whatev
 * @returns bl_true if successful, bl_false otherwise
 */
#define BL_QUEUE_PEEK(p_queue, p_entry, type) bl_queue_##type_peek(p_queue, p_entry)

/**
 * @def BL_DEFINE_TYPED_QUEUE(type)
 * @param[in] type: type, int, float, my_struct, whatev
 * @note Structs MUST be typedef'd. I wanted consistency by keeping the type and
 * name of the queue one. But becuase "struct something" has a space in it, it
 * won't work with these macros.
 */
#define BL_DEFINE_TYPED_QUEUE(type)                                            \
  typedef struct {                                                             \
    type *p_entries; /** Allocated array of subtype, e.g. int myarr[32]. */    \
    bl_s32 head;     /** Index location of the queue's head */                 \
    bl_s32 tail;     /** Index location of the queue's tail */                 \
    bl_u32 len;      /** @param[in] bl_u32 len: length of p_entries array */   \
  } bl_Queue_##type;                                                           \
                                                                               \
  static inline bl_bool bl_queue_##type_is_full(bl_Queue_##type *p_queue) {    \
    return (p_queue->tail + 1) % p_queue->len == p_queue->head;                \
  }                                                                            \
                                                                               \
  static inline bl_bool bl_queue_##type_is_empty(bl_Queue_##type *p_queue) {   \
    return p_queue->head == p_queue->tail;                                     \
  }                                                                            \
                                                                               \
  static inline bl_bool bl_enqueue_##type(bl_Queue_##type *p_queue,            \
                                          type entry) {                        \
    if (bl_queue_##type_is_full(p_queue))                                      \
      return bl_false;                                                         \
    p_queue->p_entries[p_queue->tail] = entry;                                 \
    p_queue->tail = (p_queue->tail + 1) % p_queue->len;                        \
    return bl_true;                                                            \
  }                                                                            \
                                                                               \
  static inline bl_bool bl_dequeue_##type(bl_Queue_##type *p_queue,            \
                                          type *p_entry) {                     \
    if (bl_queue_##type_is_empty(p_queue))                                     \
      return bl_false;                                                         \
    *p_entry = p_queue->p_entries[p_queue->head];                              \
    p_queue->head = (p_queue->head + 1) % p_queue->len;                        \
    return bl_true;                                                            \
  }                                                                            \
                                                                               \
  static inline bl_bool bl_queue_##type_peek(bl_Queue_##type *p_queue,         \
                                       type *p_entry) {                        \
    if (bl_queue_##type_is_empty(p_queue)) {                                   \
      return bl_false;                                                         \
    }                                                                          \
    *p_entry = p_queue->p_entries[p_queue->head];                              \
    return bl_true;                                                            \
  }

/**
 * @def BL_MAKE_TYPED_QUEUE(name, type, length)
 * @param[in] name: name of queue, variable name
 * @param[in] length: number of entries
 * @param[in] type: type, int, float, my_struct, whatev
 */
#define BL_MAKE_TYPED_QUEUE(name, length, type)                                \
  static type _##name##_array[length] = {0};                                   \
  static bl_Queue_##type name = {                                              \
      .p_entries = _##name##_array,                                            \
      .head = 0,                                                               \
      .tail = 0,                                                               \
      .len = length,                                                           \
  };

/**
 * @def BL_QUEUE_TYPE(type)
 * @brief get's the macro type of the macro. Use for
 * passing queues and whatnot.
 * @param[in] type: type, int, float, my_struct, whatev
 */
#define BL_QUEUE_TYPE(type)                                \

/**
 * @def BL_QUEUE_HAS_DATA(queue)
 * @brief Check if data is available for a queue
 * @param[in] A bl_Queue to check if data is available
 */
#define BL_QUEUE_HAS_DATA(queue) queue.tail != queue.head

/**
 * @def BL_QUEUE_RESET(queue)
 * @brief Reset the queue's head/tail to 0.
 * @param[in] A bl_Queue to reset
 */
#define BL_QUEUE_RESET(queue) queue.tail = 0; queue.head = 0;

#define BL_QUEUE_INCREMENT_TAIL(queue) queue.tail = queue.tail + 1 == queue.len ? 0 : queue.tail + 1;

#endif // _BL_QUEUE_H_
