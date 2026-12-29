/* FUN_002a08a8: le o estado gravado (V3, valor repassado a um metodo virtual, float e tipo de 6 bits) e devolve os bytes lidos. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef int s32; typedef float f32;
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct VE { s16 delta; s16 pad; void (*fn)(); } VE;
typedef struct Obj {
    VE *vt;
    u8 p4[0x3C];
    u64 low : 50;
    u64 kind : 6;
    u64 high : 8;
    u8 p48[0x10];
    s32 v[3];
    f32 f64;
} Obj;

static inline void set_value(Obj *o, f32 v) {
    VE *e = &o->vt[6];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

s32 Spawner_v27(Obj *self, u8 *p) {
    u8 *start;
    s32 *d;
    s32 i;

    start = p;
    d = self->v;
    for (i = 2; i >= 0; i--) {
        p += 4;
        *d++ = *(s32 *)(p - 4);
    }
    p += 4;
    set_value(self, *(f32 *)(p - 4));
    p += 4;
    self->f64 = *(f32 *)(p - 4);
    p += 4;
    self->kind = *(u8 *)(p - 4);
    return p - start;
}
