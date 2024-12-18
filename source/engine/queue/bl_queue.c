#include "bl_queue.h"

BLQueue bl_make_queue(void* p_entries, bl_s32 size, bl_s32 len) {
    BLQueue queue = {
        .p_entries = p_entries,
        .head = 0,
        .tail = 0,
        .size = size,
        .len = len,
    };

    return queue;
}

BLQueue bl_default_s32_queue(void* p_entries, bl_s32 len) {
    return bl_make_queue(p_entries, sizeof(bl_s32), len);
}

bl_bool bl_queue_is_full(BLQueue* p_queue) {
    return
        (p_queue->head > p_queue->tail ?
            p_queue->head - p_queue->tail :
            p_queue->tail - p_queue->head)
        == p_queue->len;
}

bl_bool bl_queue_is_empty(BLQueue* p_queue) {
    return p_queue->head == p_queue->tail;
}

void bl_enqueue(BLQueue* p_queue, void* p_entry) {
    if(bl_queue_is_full(p_queue)) return;
    void* dest_ptr = p_queue->p_entries + (p_queue->tail * p_queue->size);
    BL_MEMCPY(dest_ptr, p_entry, p_queue->size / sizeof(bl_u32));
    p_queue->tail = (p_queue->tail + 1) % (p_queue->len + 1);
}

void* _bl_dequeue_ptr(BLQueue* p_queue) {
    if(bl_queue_is_empty(p_queue)) return NULL;
    void* entry = (void*)(p_queue->p_entries + (p_queue->head * p_queue->size));
    p_queue->head = (p_queue->head + 1) % p_queue->len;
    return entry;
}

bl_bool bl_peek(BLQueue* p_queue, void* p_entry) {
    if(bl_queue_is_empty(p_queue)) {
        return bl_false;
    }

    BL_MEMCPY(p_entry, p_queue->p_entries + (p_queue->head * p_queue->size), p_queue->size);

    return bl_true;
}
