/* FUN_0026a480: construtor de HitPointOnlyCreature (base FUN_00188550): cria o componente de vida em +0x58
 * com 50 pontos. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

/* Componente de vida. */
typedef struct Sub {
    VE *vt;             /* 0x00 */
    s32 f4;
    s32 f8;
} Sub;

typedef struct Self {
    VE *vt;             /* 0x00 */
    char p4[0x54];
    Sub sub;            /* 0x58 */
} Self;

typedef void (*FloatFn)(void *, f32);

extern VE D_003BCAE0[];
extern VE D_003BC7D8[];
extern void GameObject_construct_00188550(Self *, void *, V3 *, s32);
extern void ICreature_construct_003941f0(Sub *);
extern void FUN_00258288(void *);
extern void GameObject_v20(void *, s32);

static inline void set_float(void *o, VE *vt, s32 n, f32 v)
{
    VE *e = &vt[n];
    ((FloatFn)e->f)((char *)o + e->d, v);
}

Self *Barrier_construct(Self *self, void *owner, BYREF_PARAM(V3, pos), s32 i30)
{ BYREF_LOCAL(V3, pos)
    Sub *sub = &self->sub;
    f32 k;

    GameObject_construct_00188550(self, owner, &pos, i30);
    k = 50.0f;
    self->vt = D_003BCAE0;
    ICreature_construct_003941f0(sub);
    self->sub.vt = D_003BC7D8;
    sub->f4 = 0;
    sub->f8 = 0;
    set_float(sub, self->sub.vt, 10, k);
    set_float(sub, self->sub.vt, 8, k);
    FUN_00258288(self);
    GameObject_v20(self, 2);
    return self;
}
