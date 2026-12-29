/* Se ativo, e o alvo nao tem o bit 0x80, dispara a consulta de colisao (raio 20). */
#include "../include/function_names.h"
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Info {
    char pad0[6];
    u16 flags;
} Info;

typedef struct Self {
    VEnt *vt;
    char pad4[0x254 - 4];
    s32 active;
} Self;

extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

void BigFan_v26(Self *self, s32 unused, void *tgt)
{
    Obj *a;
    Obj *b;
    Info *info;

    if (self->active == 0) {
        return;
    }
    if (tgt == 0) {
        return;
    }
    a = self->vt[36].fn((char *)self + self->vt[36].d);
    b = a->vt[8].fn((char *)a + a->vt[8].d);
    info = b->vt[11].fn((char *)b + b->vt[11].d);
    if ((info->flags & 0x80) == 0) {
        FUN_00163408(20.0f, 20.0f, tgt, self, 1, 0, 0, 0, 0);
    }
}
