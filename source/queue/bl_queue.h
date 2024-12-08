#ifndef _BL_QUEUE_H_
#define _BL_QUEUE_H_

#include "bl_common.h"
#include "bl_memory.h"

typedef struct {
    void* events;
    bl_s32 head;
    bl_s32 tail;
    bl_u32 size; // in 4 byte increments
    bl_u32 len;
} BLQueue;

// TODO: custom memcpy overriden in system
inline void push_queue(BLQueue* queue, void* p_entry) {
    void* dest_ptr = queue->events + (queue->tail + queue->size);
    BL_MEMCPY(dest_ptr, p_entry, queue->size / sizeof(bl_u32));
    queue->tail = (queue->tail + 1) % queue->len;
}

/**
 * @return "true" if data available, "false" if tail == head
 */
inline bl_s32 pop_queue(BLQueue* queue, void* p_entry) {
    if(queue->head == queue->tail) {
        return bl_false;
    }

    void* src_ptr = queue->events + (queue->head + queue->size);
    BL_MEMCPY(p_entry, src_ptr, queue->size / sizeof(bl_u32));
    queue->tail = (queue->tail + 1) % queue->len;

    return bl_true;
}

#endif // _BL_QUEUE_H_
