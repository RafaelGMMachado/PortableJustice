#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[9]; V3 pos; } Mtx;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00107ef8(s32, s32, Mtx *);
extern void FUN_00140fb0(Mtx *);
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern void FUN_001430c8(Mtx *, V3 *, s32, f32);

static inline void mtx_zero(Mtx *m) {
    lib_memset(m, 0, sizeof(Mtx));
}

static inline void mtx_make(Mtx *m, s32 h, char *e, s32 idx) {
    if (h != 0) {
        FUN_00107ef8(h, *(s32 *)(e + idx * 0x34), m);
    } else {
        FUN_00140fb0(m);
    }
}

void FUN_0017e048(char *self, BYREF_PARAM(V3, axis), s16 angle, s32 h, f32 scale, s32 idx, Mtx *out) { BYREF_LOCAL(V3, axis)
    Mtx a;
    Mtx b;
    char *e;
    s32 i;

    mtx_zero(&a);
    e = self + *(u16 *)(self + 0x5C) * 16;
    mtx_make(&a, h, e, idx);
    FUN_00141618(out, (Mtx *)(e + idx * 0x34 + 4), &a);
    if (scale != 1.0f) {
        f32 inv = 1.0f / scale;
        i = 0;
        do {
            char *c1 = (char *)out + 4;
            char *c2 = (char *)out + 8;
            s32 o = i * 12;
            f32 *p0 = (f32 *)((char *)out + o);
            f32 *p1 = (f32 *)(c1 + o);
            f32 *p2 = (f32 *)(c2 + o);
            i++;
            *p0 *= inv;
            *p1 *= inv;
            *p2 *= inv;
        } while (i < 3);
    }
    mtx_zero(&b);
    FUN_001430c8(&b, &axis, (s16)(angle + 0x4000), scale);
    FUN_00141618(out, out, &b);
}
