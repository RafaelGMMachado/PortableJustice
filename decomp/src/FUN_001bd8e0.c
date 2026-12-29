#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Entry { char pad[0xA0]; } Entry;

typedef struct Target {
    char pad0[0x38];
    s32 f38;
    s8 done;
} Target;

typedef struct Obj {
    Target *target;
    u32 index : 31;
    u32 done : 1;
    char pad8[0x18];
    s32 f20;
    char pad24[4];
    s32 x, y, z;
    s32 flags;
} Obj;

extern Entry D_006BC958[];
extern struct { s32 v; } D_003F736C;
/* A definição recebe a V3 por valor: no EE ela chega como ponteiro, no i386 vai na pilha. */
#ifdef __mips__
extern void emitter_update(V3 *, Entry *, Target *, s32, s32, s32, s32, s32);
#define POSITION(v) (&(v))
#else
extern void emitter_update(BYREF(V3), Entry *, Target *, s32, s16, s32, s32, s32);
#define POSITION(v) (v)
#endif

static inline void V3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void world_emitter_update(Obj *self)
{
    V3 v;
    Target *t;

    V3_set(&v, (f32)self->x * 0.25f, (f32)self->y * 0.25f, (f32)self->z * 0.25f);
    t = self->target;
    t->f38 = self->f20;
    t->done = self->done;
    emitter_update(BYREF_ARG(POSITION(v)), &D_006BC958[self->index], t, D_003F736C.v, 0, (self->flags >> 16) & 1, (self->flags >> 17) & 1, (self->flags >> 18) & 1);
    self->f20 = t->f38;
    if (t->done)
        self->done = 1;
    else
        self->done = 0;
}
