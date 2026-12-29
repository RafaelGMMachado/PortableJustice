/* FUN_002c0f90: construtor de ator derivado (base FUN_00188550) com quatro componentes. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 pad; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Sub {
    VE *vt;
    s32 f4;
    s32 f8;
} Sub;
typedef struct Self {
    VE *vt;             /* 0x00 */
    char p4[0x54];
    Obj m58;            /* 0x58 */
    char p5C[0x2C];
    s32 m88;            /* 0x88 */
    char p8C[0x10];
    Obj m9C;            /* 0x9C */
    char pA0[0x14];
    Sub mB4;            /* 0xB4 */
    s32 mC0;            /* 0xC0 */
    char pC4[8];
    s32 fCC;            /* 0xCC */
    s32 fD0;            /* 0xD0 */
} Self;

extern VE D_003C37E0[];
extern VE D_003BC7D8[];
extern void GameObject_construct_00188550(Self *, void *, V3 *, s32);
extern void StandardModel_construct_002bf378(void *);
extern void StandardSlave_construct(void *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern void ICreature_construct_003941f0(void *);
extern void StandardEffects_construct_002bf958(void *);
extern void FUN_00181e88(void *);
extern void FUN_00258288(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void GameObject_v20(void *, s32);
extern u8 StandardSlave_v4(void *);
extern void StandardSlave_v3(void *, u8);
extern s32 FUN_0013bc30(void *, s32, s32, s32);

typedef void (*FloatFn)(void *, f32);
typedef void (*IntFn)(void *, s32);
typedef void (*ByteFn)(void *, u8);
typedef u8 (*GetByteFn)(void *);

static inline void set_float(void *o, VE *vt, s32 n, f32 v) {
    VE *e = &vt[n];
    ((FloatFn)e->f)((char *)o + e->d, v);
}

Self *Swingable_construct(Self *self, void *owner, BYREF_PARAM(V3, pos), s32 i30) { BYREF_LOCAL(V3, pos)
    Obj *a = &self->m58;
    s32 *b = &self->m88;
    Obj *c = &self->m9C;
    Sub *d = &self->mB4;
    f32 k;

    GameObject_construct_00188550(self, owner, &pos, i30);
    k = 50.0f;
    self->vt = D_003C37E0;
    StandardModel_construct_002bf378(a);
    StandardSlave_construct(b);
    StandardExternalForce_construct_002b6ba8(c);
    ICreature_construct_003941f0(d);
    self->mB4.vt = D_003BC7D8;
    d->f4 = 0;
    d->f8 = 0;
    StandardEffects_construct_002bf958(&self->mC0);
    FUN_00181e88(self);
    set_float(d, self->mB4.vt, 10, k);
    set_float(d, self->mB4.vt, 8, k);
    FUN_00258288(self);
    set_float(self, self->vt, 6, 16.0f);
    FUN_00188fd0(self, actor_get_flags(self) | (((s64)0xC000 << 17) | 0x1000));
    GameObject_v20(self, 0x10);
    StandardSlave_v3(b, StandardSlave_v4(b) | 2);
    {
        VE *e = &self->m58.vt[9];
        ((IntFn)e->f)((char *)a + e->d, 0);
    }
    self->fCC = 1;
    self->fD0 = 0;
    {
        VE *set = &self->m9C.vt[12];
        char *that = (char *)c + set->d;
        VE *get = &self->m9C.vt[11];

        ((ByteFn)set->f)(that, ((GetByteFn)get->f)((char *)c + get->d) | 2);
    }
    FUN_0013bc30(self, 1, 1, 1);
    return self;
}
