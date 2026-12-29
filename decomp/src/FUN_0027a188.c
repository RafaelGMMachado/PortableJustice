/* Construtor: copia a posição, chama o construtor base, grava a vtable, inicia os
   subobjetos em +0x58, +0x88 e +0x9C e liga os bits 0x80002400 das flags. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj {
    void *vt;
    char pad4[0x28];
    void *f2c;
    char pad30[0x58 - 0x30];
    char m58[0x88 - 0x58];
    char m88[0x9C - 0x88];
    char m9c[4];
} Obj;

extern char D_003BE3C0[];
extern void GameObject_construct_00188550(Obj *, void *, V3 *, s32);
extern void StandardModel_construct_002bf378(void *);
extern void StandardSlave_construct(void *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern void FUN_002564f0(Obj *, void *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);

Obj *BasicPickupActor_construct(Obj *self, void *actor, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    GameObject_construct_00188550(self, actor, &pos, 0);
    self->vt = D_003BE3C0;
    StandardModel_construct_002bf378(self->m58);
    StandardSlave_construct(self->m88);
    StandardExternalForce_construct_002b6ba8(self->m9c);
    FUN_002564f0(self, self->f2c);
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 16 | 0x2400));
    return self;
}
