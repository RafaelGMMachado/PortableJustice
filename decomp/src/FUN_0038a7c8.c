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

void FUN_0038a7c8(V3 *last, V3 *pv) {
    V3 val;
    V3 *vp;
    V3 *next;

    val = *pv;
    vp = &val;
    next = last - 1;
    while (less(vp, next)) {
        *last = *next;
        last = next;
        next = last - 1;
    }
    *last = *vp;
}
