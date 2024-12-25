#include "bl_queue.h"

bl_bool bl_queue_is_full(bl_Queue* p_queue) {
    return
        (p_queue->head > p_queue->tail ?
            p_queue->head - p_queue->tail :
            p_queue->tail - p_queue->head)
        == p_queue->len;
}

bl_bool bl_queue_is_empty(bl_Queue* p_queue) {
    return p_queue->head == p_queue->tail;
}

void _bl_enqueue_generic(bl_Queue* p_queue, void* p_entry) {
    if(bl_queue_is_full(p_queue)) return;
    void* dest_ptr = p_queue->p_entries + (p_queue->tail * p_queue->size);
    //BL_MEMCPY(dest_ptr, p_entry, p_queue->size / sizeof(bl_u32));
    BL_MEMCPY(dest_ptr, p_entry, p_queue->size);
    p_queue->tail = (p_queue->tail + 1) % (p_queue->len + 1);
}

void* _bl_dequeue_generic(bl_Queue* p_queue) {
    if(bl_queue_is_empty(p_queue)) return NULL;
    void* entry = (void*)(p_queue->p_entries + (p_queue->head * p_queue->size));
    p_queue->head = (p_queue->head + 1) % p_queue->len;
    return entry;
}

bl_bool bl_peek(bl_Queue* p_queue, void* p_entry) {
    if(bl_queue_is_empty(p_queue)) {
        return bl_false;
    }

    BL_MEMCPY(p_entry, p_queue->p_entries + (p_queue->head * p_queue->size), p_queue->size);

    return bl_true;
}
