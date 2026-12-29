/* FUN_002dd378: entra no estado 13. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct VE { s16 delta; s16 pad; void (*fn)(void *, f32); } VE;
typedef struct Part { u8 p0[0x60]; s32 time; s32 on; } Part;
typedef struct Obj { VE *vt; u8 p4[0x484]; s32 state; u8 p48C[4]; s32 t; u8 p494[0x20]; f32 speed; u8 p4B8[0x54]; Part *part; } Obj;

extern char D_003E7980[];
extern struct { s32 v; } D_003F736C;
extern void FUN_002cb4d0(Obj *);
extern void FUN_002cae10(Obj *, char *);

static inline void set_speed(Obj *o, f32 v) {
    VE *e = &o->vt[8];
    e->fn((char *)o + e->delta, v);
}

static inline void start(Part *p) {
    p->on = 1;
    p->time = D_003F736C.v;
}

void FUN_002dd378(Obj *self) {
    self->state = 13;
    self->t = 0;
    FUN_002cb4d0(self);
    FUN_002cae10(self, D_003E7980);
    set_speed(self, self->speed);
    start(self->part);
}
