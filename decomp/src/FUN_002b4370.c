/* Construtor derivado (entidade com posicao): base FUN_0026bb60 (Vec3 por valor), subobjeto em
 * +0x118 (classe base + derivada, duas vtables), componente em +0x12C, recurso em +0x2E8. */
#include "../include/common.h"

typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

typedef struct Sub002b4370 {
    int f0;
    int f4;
    int f8;
    int fC;
    const void *vtable;
} Sub002b4370;

typedef struct Obj002b4370 {
    const void *vtable;
    char pad4[0x114];
    Sub002b4370 sub;
    char comp[0x2E8 - 0x12C];
    void *res;
    int f2EC;
} Obj002b4370;

extern void FUN_0026bb60(Obj002b4370 *self, int kind, V3 pos, void *owner);
extern void FUN_002bf138(void *comp, Obj002b4370 *self);
extern void *FUN_00185588(void *owner, const void *name, int flag);
extern void FUN_00188fd0(Obj002b4370 *self, s64 flags);
extern void FUN_00181ce8(Obj002b4370 *self);
extern char D_003C2B08[];
extern char D_003C04C0[];
extern char D_003C0498[];
extern char D_003E5820[];

Obj002b4370 *FUN_002b4370(Obj002b4370 *self, int kind, V3 pos, int unused, void *owner)
{
    Sub002b4370 *sub;

    FUN_0026bb60(self, kind, pos, owner);
    sub = &self->sub;
    sub->vtable = D_003C2B08;
    self->sub.f0 = 0;
    self->sub.f4 = 0;
    sub->fC = -1;
    sub->f8 = 0;
    self->sub.vtable = D_003C0498;
    self->vtable = D_003C04C0;
    FUN_002bf138(self->comp, self);
    self->f2EC = 0;
    self->res = FUN_00185588(owner, D_003E5820, 0);
    FUN_00188fd0(self, (s64)0x8000 << 21);
    FUN_00181ce8(self);
    return self;
}
