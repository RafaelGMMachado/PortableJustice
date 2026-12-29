typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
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

void FUN_00389ed8(V3 *heap, s32 n, s32 top, V3 *val)
{
    V3 v;
    V3 *vp = &v;
    s32 parent;
    v = *val;
    parent = (n - 1) / 2;
    if (top < n) {
        do {
            if (!less(&heap[parent], vp))
                break;
            heap[n] = heap[parent];
            n = parent;
            parent = (n - 1) / 2;
        } while (top < n);
    }
    heap[n] = *vp;
}
