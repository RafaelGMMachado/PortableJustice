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

extern void FUN_0038a7c8(V3 *last, V3 *val, s32 cmp);

static inline V3 *copy_backward(V3 *first, V3 *last, V3 *res)
{
    s32 n;
    for (n = last - first; n > 0; n--)
        *--res = *--last;
    return res;
}
/* std::__insertion_sort (STL da SGI). */
void FUN_0038a888(V3 *first, V3 *last, s32 cmp)
{
    V3 *i;
    if (first == last)
        return;
    for (i = first + 1; i != last; i++) {
        V3 v = *i;
        V3 *f = first;
        if (less(&v, f)) {
            copy_backward(f, i, i + 1);
            *f = v;
        } else {
            FUN_0038a7c8(i, &v, 0);
        }
    }
}
