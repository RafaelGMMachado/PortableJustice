/* FUN_002b4cd8: construtor de um ator (StandardCreature em +0x60; base FUN_00188550) com raio, vida e
 * dono. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Handle {
    void *p;
} Handle;

/* StandardCreature: componente de vida. */
typedef struct Creature {
    void *vt;           /* 0x00 */
    f32 f4;             /* 0x04 */
    s16 f8;             /* 0x08 */
    s64 f10;            /* 0x10 */
    f32 max;            /* 0x18 */
    f32 hp;             /* 0x1C */
} Creature;

typedef struct Self {
    void *vt;           /* 0x00 */
    char p4[0x54];
    Handle owner;       /* 0x58 */
    s32 f5C;
    Creature life;      /* 0x60 */
} Self;

extern char D_003F99E0[];
extern char D_003C01B8[];
extern char D_003BC860[];
extern Self *GameObject_construct_00188550(Self *, char *, V3 *, s32);
extern void handle_set(Handle *, void *);
extern void ICreature_construct_003941f0(Creature *);
extern void GameObject_v6(Self *, f32);
extern void FUN_00181ce8(Self *);
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);

static inline void handle_init(Handle *h, void *p)
{
    h->p = 0;
    handle_set(h, p);
}

Self *GLDome_construct(Self *self, BYREF_PARAM(V3, pos), s32 kind, void *owner, f32 radius, f32 hp)
{ BYREF_LOCAL(V3, pos)
    Creature *life = &self->life;

    GameObject_construct_00188550(self, D_003F99E0, &pos, kind);
    self->vt = D_003C01B8;
    handle_init(&self->owner, 0);
    ICreature_construct_003941f0(life);
    self->life.vt = D_003BC860;
    life->f8 = 0;
    life->f10 = 0;
    life->max = 0;
    life->hp = 0;
    life->f4 = 8.0f;
    GameObject_v6(self, radius);
    FUN_00181ce8(self);
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 20));
    life->max = hp;
    life->hp = hp;
    handle_set(&self->owner, owner);
    return self;
}
