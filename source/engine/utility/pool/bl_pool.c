#include "bl_pool.h"
#include "bl_common.h"

#define POOL_BITS_PER_WORD 32
#define POOL_WORD_T bl_u32

static inline void pool_set(bl_PoolBitmap *bm, bl_u32 idx);
static inline void pool_clear(bl_PoolBitmap *bm, bl_u32 idx);
static inline POOL_WORD_T pool_lowbits_mask(unsigned bits);
static inline int pool_ctz(POOL_WORD_T x);
static inline int pool_clz(POOL_WORD_T x);

static inline void pool_set(bl_PoolBitmap *bm, bl_u32 idx) {
    bl_u32 i = idx / POOL_BITS_PER_WORD, b = idx % POOL_BITS_PER_WORD;
    bm->w[i] |= ((POOL_WORD_T)1 << b);
}
static inline void pool_clear(bl_PoolBitmap *bm, bl_u32 idx) {
    bl_u32 i = idx / POOL_BITS_PER_WORD, b = idx % POOL_BITS_PER_WORD;
    bm->w[i] &= ~((POOL_WORD_T)1 << b);
}

static inline POOL_WORD_T pool_lowbits_mask(unsigned bits) {
    if (bits >= POOL_BITS_PER_WORD) return ~(POOL_WORD_T)0;
    return ((POOL_WORD_T)1 << bits) - 1;
}

static inline int pool_ctz(POOL_WORD_T x) {
    return __builtin_ctz(x);
}

static inline int pool_clz(POOL_WORD_T x) {
    return __builtin_clz(x);
}

void bl_pool_init(bl_Pool* p_pool, bl_u32 nentries) {
    p_pool->bm.nbits = POOL_BITS_PER_WORD;
    //p_pool->bm.nwords = nentries/POOL_BITS_PER_WORD;
    p_pool->bm.nwords = (nentries / POOL_BITS_PER_WORD) + 1;
    // set w here? going to assume its set for now

    for (bl_u32 i = 0; i < p_pool->bm.nwords; i++) p_pool->bm.w[i] = 0;
}

void* bl_pool_get_entry_ctx(bl_Pool* p_pool, void* p_entry) {
    bl_u32 offset = (bl_u32)p_entry - (bl_u32)p_pool->p_data;
    bl_u32 index = offset / p_pool->element_size;

    return (bl_char*)p_pool->p_ctx_data + index * p_pool->ctx_element_size;
}

void* bl_pool_get_free_entry(bl_Pool* p_pool) {
    for (bl_u32 i = 0; i < p_pool->bm.nwords; i++) {
        POOL_WORD_T inv = ~p_pool->bm.w[i];

        if (i == p_pool->bm.nwords - 1 && (p_pool->bm.nbits % POOL_BITS_PER_WORD)) {
            unsigned used = (unsigned)(p_pool->bm.nbits % POOL_BITS_PER_WORD);
            inv &= pool_lowbits_mask(used);
        }

        // guard so we don't cal `ctz` with 0, since __builtin_ctz(0) is undefined
        if (inv) {
            int bit = pool_ctz(inv);
            p_pool->bm.w[i] |= ((POOL_WORD_T)1 << bit);
            int idx = i * POOL_BITS_PER_WORD + bit;
            return (bl_char*)p_pool->p_data + idx * p_pool->element_size;
        }
    }

    return BL_NULL;
}

void bl_pool_release_entry(bl_Pool* p_pool, void* p_entry) {
    bl_u32 offset = (bl_u32)p_entry - (bl_u32)p_pool->p_data;
    bl_u32 index = offset / p_pool->element_size;
    pool_clear(&p_pool->bm, index);
}

bl_PoolIterator bl_pool_iterator_init(bl_Pool* p_pool) {
    bl_PoolIterator it = {
        .p_pool = p_pool,
        .wi = 0,
        .remain = 0,
    };

    if (p_pool->bm.nwords == 0) return it;

    bl_u32 avail = p_pool->bm.w[0];
    if (p_pool->bm.nwords == 1 && (p_pool->bm.nbits % 32)) {
        avail &= pool_lowbits_mask((unsigned)(p_pool->bm.nbits % 32));
    }
    it.remain = avail;

    return it;
}

static inline bl_u32 bl_word_avail(const bl_PoolBitmap *bm, bl_u32 wi) {
    bl_u32 avail = ~bm->w[wi];
    if (wi == bm->nwords - 1 && (bm->nbits % 32)) {
        avail &= pool_lowbits_mask((unsigned)(bm->nbits % 32)); // mask padding
    }
    return avail;
}

// iterate to next used index
static inline int bl_pool_iter_next_idx(bl_PoolIterator *it) {
    const bl_PoolBitmap *bm = &it->p_pool->bm;

    while (it->wi < bm->nwords) {
        if (it->remain) {
            bl_u32 bit = pool_ctz(it->remain);
            it->remain &= (it->remain - 1);
            bl_u32 idx = it->wi * 32 + bit;
            if (idx < bm->nbits) return (bl_u32)idx;
            continue;
        }
        // advance to next word
        ++it->wi;
        if (it->wi < bm->nwords) it->remain = bl_word_avail(bm, it->wi);
    }
    return -1;
}

// get next pointer for iterator
void *bl_pool_iterator_next(bl_PoolIterator *it) {
    bl_s32 idx = bl_pool_iter_next_idx(it);
    if (idx < 0) return BL_NULL;
    return (char*)it->p_pool->p_data + idx * it->p_pool->element_size;
}

static inline int bl_pool_iter_prev_idx(bl_PoolIterator *it) {
    const bl_PoolBitmap *bm = &it->p_pool->bm;

    while (1) {
        if (it->wi >= bm->nwords) return -1;

        if (it->remain) {
            int bit = 31 - pool_clz(it->remain);
            it->remain &= ~((bl_u32)1u << bit);

            bl_u32 idx = it->wi * 32 + (bl_u32)bit;
            if (idx < bm->nbits) return (int)idx;
            continue;
        }

        // no more words
        if (it->wi == 0) break;
        --it->wi;
        it->remain = bl_word_avail(bm, it->wi);
    }
    return -1;
}

void *bl_pool_iterator_prev(bl_PoolIterator *it) {
    int idx = bl_pool_iter_prev_idx(it);
    if (idx < 0) return BL_NULL;
    return (char*)it->p_pool->p_data + (bl_u32)idx * it->p_pool->element_size;
}

