/* FUN_0027bc40: construtor de Projectile (base FUN_00188550): guarda o dono no handle +0x58 e herda dele
 * quatro bits das flags. Nomes são hipóteses. */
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

typedef struct Handle {
    void *p;
} Handle;

typedef struct Self {
    VE *vt;             /* 0x00 */
    char p4[0x54];
    Handle owner;       /* 0x58 */
    char m5C[4];        /* 0x5C */
} Self;

typedef void (*FloatFn)(void *, f32);

extern VE D_003BE818[];
extern void GameObject_construct_00188550(Self *, void *, V3 *, s32);
extern void handle_set(Handle *, void *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

static inline void handle_init(Handle *h, void *p)
{
    h->p = 0;
    handle_set(h, p);
}

static inline void set_float(Self *o, s32 n, f32 v)
{
    VE *e = &o->vt[n];
    ((FloatFn)e->f)((char *)o + e->d, v);
}

Self *Projectile_construct(Self *self, BYREF_PARAM(V3, pos), void *owner)
{ BYREF_LOCAL(V3, pos)
    GameObject_construct_00188550(self, 0, &pos, 0);
    self->vt = D_003BE818;
    handle_init(&self->owner, 0);
    StandardExternalForce_construct_002b6ba8(self->m5C);
    FUN_00188fd0(self, actor_get_flags(self) | 0x44000200);
    if (owner)
        FUN_00188fd0(self, actor_get_flags(self) | (actor_get_flags(owner) & ((s64)0xF000 << 21)));
    set_float(self, 6, 12.0f);
    handle_set(&self->owner, owner);
    return self;
}
