#ifndef _BL_POOL_H_
#define _BL_POOL_H_

#include "bl_common.h"

BL_STRUCT bl_Pool {
    bl_u32 active_flags;
    void*  p_data;
    bl_u32 element_size;
    void*  p_ctx_data;
    bl_u32 ctx_element_size;
    bl_u32 max_entries;
} bl_Pool;

BL_STRUCT {
    bl_Pool* p_pool;
    bl_u32 remaining_mask;
} bl_PoolIterator;


void bl_pool_init(bl_Pool* p_pool);

void* bl_pool_get_free_entry(bl_Pool* p_pool);
void* bl_pool_get_entry_ctx(bl_Pool* p_pool, void* p_entry);
void bl_pool_release_entry(bl_Pool* p_pool, void* p_entry);
bl_PoolIterator bl_pool_iterator_init(bl_Pool* p_pool);
void* bl_pool_iterator_next(bl_PoolIterator* it);
void* bl_pool_iterator_prev(bl_PoolIterator* it);

bl_u32 bl_pool_iterator_current_index(bl_PoolIterator* it);

#define BL_DEFINE_POOL_TYPE(name, type, num_entries) \
    static type name##_storage[num_entries];                                \
    static bl_Pool name##_pool = {                                          \
        .active_flags = 0,                                                  \
        .p_data = name##_storage,                                           \
        .element_size = sizeof(type),                                       \
        .p_ctx_data = BL_NULL,                                              \
        .ctx_element_size = 0,                                              \
        .max_entries = num_entries,                                         \
    };

#define BL_DEFINE_POOL_TYPE_WITH_CONTEXT(name, type, ctx_type, num_entries) \
    static type name##_storage[num_entries];                                \
    static ctx_type name##_ctx_storage[num_entries];                        \
    static bl_Pool name##_pool = {                                          \
        .active_flags = 0,                                                  \
        .p_data = name##_storage,                                           \
        .element_size = sizeof(type),                                       \
        .p_ctx_data = name##_ctx_storage,                                   \
        .ctx_element_size = sizeof(ctx_type),                               \
        .max_entries = num_entries,                                         \
    };

#endif // _BL_POOL_H_
