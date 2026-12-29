#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

static inline s32 less(V3 *a, V3 *b)
{
    s32 r;
    if (__builtin_fabsf(a->x - b->x) < 0.01f)
        r = a->y < b->y;
    else
        r = a->x < b->x;
    return r;
}

extern void FUN_00389ff8(V3 *first, s32 hole, s32 len, V3 *value, s32 cmp);
extern void FUN_0038a138(V3 *first, V3 *last, s32 cmp, V3 *t, s32 *d);
extern void FUN_0038a1e0(V3 *first, V3 *last, s32 cmp);

/* std::partial_sort (STL da SGI): mantém em [first, middle) os menores e ordena o heap. */
void FUN_0038a2b8(V3 *first, V3 *middle, V3 *last, V3 *tag, s32 cmp)
{
    V3 *i;
    FUN_0038a138(first, middle, 0, 0, 0);
    for (i = middle; i < last; i++) {
        if (less(i, first)) {
            V3 v = *i;
            *i = *first;
            FUN_00389ff8(first, 0, middle - first, &v, 0);
        }
    }
    FUN_0038a1e0(first, middle, 0);
}
