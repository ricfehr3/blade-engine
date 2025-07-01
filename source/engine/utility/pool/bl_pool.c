#include "bl_pool.h"
#include "bl_common.h"

void bl_pool_init(bl_Pool* p_pool) {
    p_pool->active_flags = 0;
}

void* bl_pool_get_entry_ctx(bl_Pool* p_pool, void* p_entry) {
    bl_u32 offset = (bl_u32)p_entry - (bl_u32)p_pool->p_data;
    bl_u32 index = offset / p_pool->element_size;

    return (bl_char*)p_pool->p_ctx_data + index * p_pool->ctx_element_size;
}

void* bl_pool_get_free_entry(bl_Pool* p_pool) {
    for (bl_u32 i = 0; i < p_pool->max_entries; ++i) {
        if (!(bl_get_bit(p_pool->active_flags, i))) {
            p_pool->active_flags = bl_set_bit(p_pool->active_flags, i);
            return (bl_char*)p_pool->p_data + i * p_pool->element_size;
        }
    }

    return BL_NULL;
}

void bl_pool_release_entry(bl_Pool* p_pool, void* p_entry) {
    bl_u32 offset = (bl_u32)p_entry - (bl_u32)p_pool->p_data;
    bl_u32 index = offset / p_pool->element_size;
    if (index >= 0 && index < p_pool->max_entries) {
        p_pool->active_flags = bl_clear_bit(p_pool->active_flags, index);
    }
}

bl_PoolIterator bl_pool_iterator_init(bl_Pool* p_pool) {
    bl_PoolIterator it = {
        .p_pool = p_pool,
        .remaining_mask = p_pool->active_flags
    };

    return it;
}

void* bl_pool_iterator_next(bl_PoolIterator* it) {
    if (it->remaining_mask == 0) return BL_NULL;

    // count trailing 0's, __builtin_ctz(0) is undefined, so that above check is needed.
    int index = __builtin_ctz(it->remaining_mask);
    it->remaining_mask = bl_clear_bit(it->remaining_mask, index);

    return (char*)it->p_pool->p_data + index * it->p_pool->element_size;
}

void* bl_pool_iterator_prev(bl_PoolIterator* it) {
    if (it->remaining_mask == 0) return BL_NULL;

    int index = 31 - __builtin_clz(it->remaining_mask);  // MSB side
    it->remaining_mask = bl_clear_bit(it->remaining_mask, index);

    return (char*)it->p_pool->p_data + index * it->p_pool->element_size;
}

bl_u32 bl_pool_iterator_current_index(bl_PoolIterator* it) {
    return 31 - __builtin_clz(it->p_pool->active_flags ^ it->remaining_mask);
}
