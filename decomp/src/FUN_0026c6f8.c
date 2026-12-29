/* FUN_0026c6f8: le o estado gravado (flags, dois s16, um valor da parte e um s64) e devolve os bytes lidos. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct VE { s16 delta; s16 pad; void *(*fn)(); } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Obj {
    VE *vt;
    u8 p4[0x54];
    s64 f58;
    u8 p60[0x6A];
    s16 fCA;
    u8 pCC[2];
    s16 fCE;
    u8 pD0[0x1C];
    s32 fEC;
    u8 pF0[4];
    s32 fF4;
} Obj;

static inline Any *part(Obj *o) {
    VE *e = &o->vt[39];
    return e->fn((char *)o + e->delta);
}

static inline void set_value(Any *o, s32 v) {
    VE *e = &o->vt[9];
    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

s32 Breakable_v27(Obj *self, u8 *p) {
    u8 *start;
    s32 v;
    s32 hi;

    start = p;

    p += 1;
    self->fEC = *(s8 *)(p - 1) != 0;
    p += 1;
    self->fF4 = *(s8 *)(p - 1) != 0;
    p += 2;
    p += 2;
    v = *(s16 *)(p - 2);
    self->fCA = v;
    p += 2;
    v = *(s16 *)(p - 2);
    self->fCE = v;
    p += 4;
    set_value(part(self), *(s32 *)(p - 4));
    p += 4;
    hi = *(s32 *)(p - 4);
    p += 4;
    self->f58 = ((s64)hi << 32) | *(s32 *)(p - 4);
    return p - start;
}
