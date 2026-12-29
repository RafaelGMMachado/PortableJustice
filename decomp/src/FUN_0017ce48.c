/* Devolve ao alocador os blocos do pool que ficaram inteiramente livres. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Link { struct Link *next; } Link;
typedef struct Slab { struct Slab *next; u8 *data; } Slab;
typedef struct { s16 delta; s16 pad; void (*fn)(void *self, void *block); } FreeSlot;
typedef struct { u8 pad00[0x18]; FreeSlot release; } PoolVtbl;
typedef struct {
    Slab *slabs;
    Link *free;
    s32 perSlab;
    s32 itemSize;
    u8 pad10[8];
    s32 slabCount;
    u8 pad1C[0x28];
    PoolVtbl *vtbl;
} Pool;

void lib_memset(void *dst, s32 c, s32 n);
s32 FUN_0017cd00(Pool *pool, Link *item);

static inline s32 inside(u8 *p, Slab *s, s32 size)
{
    return p >= s->data && p < s->data + size;
}

static inline s32 slabIndex(Pool *pool, u8 *p, s32 size)
{
    Slab *s;
    s32 i = 0;

    for (s = pool->slabs; s != 0; s = s->next) {
        if (inside(p, s, size)) {
            break;
        }
        i++;
    }
    return i;
}

void FUN_0017ce48(Pool *pool)
{
    s32 counts[0x400];
    s32 size = pool->itemSize * pool->perSlab;
    Link *item;
    Slab *slab;
    Slab *prev;
    Link *kept;
    s32 n;

    lib_memset(counts, 0, sizeof(counts));
    {
        Link *p;
        for (p = pool->free; p != 0; p = p->next) {
            counts[slabIndex(pool, (u8 *)p, size)]++;
        }
    }
    n = 0;
    prev = 0;
    for (slab = pool->slabs; slab != 0; n++) {
        Slab *next = slab->next;

        if (counts[n] == pool->perSlab) {
            pool->slabCount--;
            if (prev != 0) {
                prev->next = next;
            } else {
                pool->slabs = next;
            }
            *(Slab **)&counts[n] = slab;
        } else {
            counts[n] = 0;
            prev = slab;
        }
        slab = next;
    }
    kept = 0;
    for (item = pool->free; item != 0;) {
        Link *next = item->next;

        if (FUN_0017cd00(pool, item) != 0) {
            item->next = kept;
            kept = item;
        }
        item = next;
    }
    pool->free = kept;
    while (--n >= 0) {
        if (counts[n] != 0) {
            pool->vtbl->release.fn((u8 *)pool + pool->vtbl->release.delta, *(void **)&counts[n]);
        }
    }
}
