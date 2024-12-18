/**
 * @file bl_queue.h
 * @author Big Boi
 * @date 17 Dec 2024
 * @brief File containing a generic queue.
 */

#ifndef _BL_QUEUE_H_
#define _BL_QUEUE_H_

#include "bl_common.h"
#include "bl_memory.h"

typedef struct BLQueue {
    void* p_entries;
    bl_s32 head;
    bl_s32 tail;
    bl_u32 size; // in 4 byte increments
    bl_u32 len;
} BLQueue;

/**
 * @brief Initialize a default generic queue.
 * @param[in] void* p_entries: Allocated array of subtype, e.g. int myarr[32].
 * @param[in] bl_s32 size: Size of individual element in bytes. **Must be on 4 byte boundry**
 * @param[in] bl_s32 len: length of p_entries array
 */
BLQueue bl_make_queue(void* p_entries, bl_s32 size, bl_s32 len);

BLQueue bl_default_s32_queue(void* p_entries, bl_s32 len);
bl_bool bl_queue_is_full(BLQueue* p_queue);
bl_bool bl_queue_is_empty(BLQueue* p_queue);
void bl_enqueue(BLQueue* p_queue, void* p_entry);
bl_bool bl_peek(BLQueue* p_queue, void* p_entry);

void* _bl_dequeue_ptr(BLQueue* p_queue);

#define bl_dequeue(queue, type) ({               \
    void* _entry = _bl_dequeue_ptr(queue);       \
    _entry ? (*(type*)_entry) : (type){0};       \
})


#endif // _BL_QUEUE_H_
