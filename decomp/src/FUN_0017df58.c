#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 m[12]; } Mtx;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00107ef8(void *, s32, Mtx *);
extern void FUN_00140fb0(Mtx *);
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern void FUN_00142318(Mtx *, f32);

static inline void mtx_zero(Mtx *m) {
    lib_memset(m, 0, sizeof(Mtx));
}

static inline void mtx_make(Mtx *m, void *h, char *e, s32 idx) {
    if (h != 0) {
        FUN_00107ef8(h, *(s32 *)(e + idx * 0x34), m);
    } else {
        FUN_00140fb0(m);
    }
}

void FUN_0017df58(char *self, void *h, s32 idx, Mtx *out, f32 scale) {
    Mtx a;
    Mtx b;
    char *e;

    mtx_zero(&a);
    e = self + *(u16 *)(self + 0x5C) * 16;
    mtx_make(&a, h, e, idx);
    FUN_00141618(out, (Mtx *)(e + idx * 0x34 + 4), &a);
    mtx_zero(&b);
    FUN_00140fb0(&b);
    FUN_00142318(&b, scale);
    FUN_00141618(out, out, &b);
}
