/* FUN_0021e740: construtor de MagicFire (base FUN_00188550), com uma luz 36 acima do ponto. Nomes são
 * hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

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

/* Luz pontual, registrada numa lista por FUN_00173128. */
typedef struct Light {
    void *next;         /* 0x00 */
    void *prev;         /* 0x04 */
    u8 f8;
    u8 f9;
    s16 r0, g0, b0, a0; /* 0x0A */
    s16 r1, g1, b1, a1; /* 0x12 */
    s16 pad1A;
    f32 range0, inv0;   /* 0x1C */
    f32 range1, inv1;   /* 0x24 */
    f32 f2C;
    V3 pos;             /* 0x30 */
} Light;

/* MagicFire: fogo mágico no chão. */
typedef struct Self {
    VE *vt;             /* 0x00 */
    char p4[0x54];
    V3 pos;             /* 0x58 */
    f32 radius0;        /* 0x64 */
    f32 radius;         /* 0x68 */
    f32 damage;         /* 0x6C */
    s32 total;          /* 0x70 */
    s32 tick;           /* 0x74 */
    s32 f78;            /* 0x78 */
    Light light;        /* 0x7C */
    Handle owner;       /* 0xB8 */
} Self;

extern VE D_003BA040[];
extern void GameObject_construct_00188550(Self *, void *, V3 *, s32);
extern void FUN_00173128(Light *);
extern void handle_set(Handle *, void *);
extern f32 FUN_00188c88(Self *);
extern u32 FUN_00188c60(Self *);
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern void FUN_00181ce8(Self *);
extern void FUN_00183178(Self *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_zero(V3 *v)
{
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

static inline void light_init(Light *l, V3 *p)
{
    v3_zero(&l->pos);
    l->f9 = 0;
    l->pos = *p;
    l->f2C = 160.0f;
    l->range0 = 60.0f;
    l->range1 = 60.0f;
    l->r0 = 190;
    l->inv0 = 1.0f / 3600.0f;
    l->inv1 = 1.0f / 3600.0f;
    l->g0 = 63;
    l->b0 = 12;
    l->r1 = 190;
    l->a0 = 0;
    l->g1 = 63;
    l->a1 = 0;
    l->b1 = 12;
    l->f8 = 0;
    l->next = 0;
    l->prev = 0;
    FUN_00173128(l);
}

static inline void handle_init(Handle *h, void *p)
{
    h->p = 0;
    handle_set(h, p);
}

Self *MagicFire_construct(Self *self, V3 *pos, s32 arg2, void *owner, f32 damage)
{
    V3 p = *pos;
    V3 r;
    V3 off;

    GameObject_construct_00188550(self, 0, &p, 0);
    self->vt = D_003BA040;
    v3_zero(&self->pos);
    self->damage = damage;
    v3_set(&off, 0.0f, 0.0f, 36.0f);
    v3_add(&r, pos, &off);
    light_init(&self->light, &r);
    handle_init(&self->owner, 0);
    self->pos = *pos;
    self->radius = self->radius0 = FUN_00188c88(self) * 10.0f + 15.0f;
    self->total = (FUN_00188c60(self) % 5 + 3) * 60;
    self->tick = 0;
    self->f78 = arg2;
    FUN_00188fd0(self, actor_get_flags(self) | 0x40200);
    FUN_00181ce8(self);
    FUN_00183178(self);
    handle_set(&self->owner, owner);
    return self;
}
