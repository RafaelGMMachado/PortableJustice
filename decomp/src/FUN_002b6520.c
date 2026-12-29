#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct V2 {
    f32 x, y;
} V2;

typedef struct VEntry {
    s16 delta;
    s16 index;
    V3 *(*fn)(void *);
} VEntry;

typedef struct Target {
    VEntry *vtbl;
} Target;

typedef struct Obj {
    u8 pad0[0x89];
    u8 delay;           /* 0x89 */
} Obj;

extern void FUN_002b6858(Obj *, s32, V3 *);
extern void FUN_002b66e8(Obj *, s32, V2 *);

static inline void v2set(V2 *o, f32 x, f32 y) {
    o->x = x;
    o->y = y;
}

void StandardSteering_v4(Obj *self, Target **ref, s32 arg2) {
    V3 pos;
    V2 p;
    Target *t;
    VEntry *e;

    if (self->delay != 0) {
        self->delay--;
    }
    t = *ref;
    e = &t->vtbl[1];
    pos = *e->fn((u8 *)t + e->delta);
    v2set(&p, pos.x, pos.y);
    FUN_002b6858(self, arg2, &pos);
    FUN_002b66e8(self, arg2, &p);
}
