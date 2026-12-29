#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s64 __attribute__((mode(DI)));
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct Node {
    void *vt;              /* 0x00 */
    s64 id;                /* 0x08 */
    s32 value;             /* 0x10 */
    struct Node *next;     /* 0x14 */
} Node;

typedef struct Pool Pool;
typedef struct { char pad[0x1C]; } Alloc;

typedef struct {
    Node **tbl;            /* 0x00 */
    u32 count;             /* 0x04 */
    s32 used;              /* 0x08 */
    Alloc alloc;           /* 0x0C */
    Pool *pool;            /* 0x28 */
} Hash;

extern char D_003D4878[];
extern u32 lib_fixunssfsi(f32);
extern void *FUN_0017b478(u32, Alloc *);
extern void heap_free(void *);
extern void FUN_0017cb98(Pool *, u32, u32);
extern Pool *MemPool_construct(void *, Alloc *, u32, u32, s32);
extern void FUN_0017cc90(Pool *);
extern void FUN_0038b380(Hash *, Node *, s32 *);
extern void debug_print(s32, char *, ...);

static inline Pool *pool_new(Alloc *a, u32 size, u32 n)
{
    Pool *p = FUN_0017b478(0x48, a);
    if (p)
        p = MemPool_construct(p, a, size, n, 1);
    return p;
}

void FUN_0038c2f8(Hash *self, u32 n, s32 keep)
{
    Node **old = self->tbl;
    s32 old_count = self->count;
    u32 i;
    s32 k;
    Node *node;
    Pool *old_pool;

    self->count = lib_fixunssfsi((f32)n * 0.05f);
    self->tbl = FUN_0017b478(self->count * 4, &self->alloc);
    for (i = 0; i < self->count; i++)
        self->tbl[i] = 0;
    if (keep == 1) {
        if (self->pool)
            FUN_0017cb98(self->pool, 0x18, n);
        else
            self->pool = pool_new(&self->alloc, 0x18, n);
        if (old)
            heap_free(old);
    } else {
        old_pool = self->pool;
        self->pool = pool_new(&self->alloc, 0x18, n);
        if (!self->pool) {
            debug_print(0x800, D_003D4878, n, &self->alloc);
            return;
        }
        for (k = 0; k < old_count; k++) {
            for (node = old[k]; node; node = node->next) {
                if (keep == 0)
                    FUN_0038b380(self, node, &node->value);
            }
        }
        if (old)
            heap_free(old);
        if (old_pool) {
            FUN_0017cc90(old_pool);
            heap_free(old_pool);
        }
    }
}
