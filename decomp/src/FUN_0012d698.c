/* Envia a cor empacotada (4 canais) ao objeto do handle e se destroi quando o prazo vence. */
#include "../include/function_names.h"
typedef short s16;
typedef int s32;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    char pad0[4];
    s32 handle;
    VEnt *vt;
    s32 time;
    s32 c0;
    s32 c1;
    s32 c2;
    s32 c3;
} Self;

extern s32 D_003F736C;
extern Obj *handle_target(void *);

s32 EffectPickupBoost_v2(Self *self)
{
    Obj *o = handle_target(&self->handle);
    Obj *p = o->vt[39].fn((char *)o + o->vt[39].d);

    p->vt[13].fn((char *)p + p->vt[13].d, self->c0 | (self->c1 << 8) | (self->c2 << 16) | (self->c3 << 24));
    if (self->time + 4 < D_003F736C) {
        if (self != 0) {
            self->vt[21].fn((char *)self + self->vt[21].d, 3);
        }
    }
    return 1;
}
