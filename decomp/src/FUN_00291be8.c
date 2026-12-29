/* FUN_00291be8: atualiza e desenha o anel de particulas do efeito preso ao dono (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;

typedef struct Vt {
    s16 delta;
    s16 index;
    void *fn;
} Vt;

typedef struct Obj {
    Vt *vtable;
} Obj;

typedef struct Part {
    f32 radius;
    f32 z;
    u16 angle;
    u16 pad;
} Part;

typedef struct Emitter {
    s32 id;
    s32 handle;
} Emitter;

typedef struct Self {
    Obj *owner;                 /* 0x00 */
    char p4[0x1C - 4];
    Emitter em;                 /* 0x1C */
    char mtx[0x54 - 0x24];      /* 0x24 */
    Part part[20];              /* 0x54 */
} Self;

extern struct { u32 s; } D_003F7278;
extern V3 D_004D5838;
extern char D_006C9CB0[];
extern char D_006C9C58[];
extern char D_006C9D08[];

extern void FUN_00143180(void *mtx, V3 *dir, V3 *up, f32 scale);
extern s32 FUN_0018af88(s32 handle);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ad50(s32 handle);
extern void FUN_0018adc8(s32 handle, void *mtx);
extern void FUN_0018ad88(s32 handle);
extern f32 FUN_00142c98(u16 angle);
extern f32 FUN_00142d50(u16 angle);
extern void particle_add(void *emitter, V3 *pos, V3 *vel, f32 t);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline f32 frand(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.s >> 16) * 0.000015258789f;
}

static inline Obj *owner_node(Obj *o)
{
    return ((Obj *(*)(void *))o->vtable[35].fn)((char *)o + o->vtable[35].delta);
}

static inline void node_place(Obj *n, Obj *owner, V3 *p, V2 *at)
{
    Vt *e = &n->vtable[6];
    char *o = (char *)n + e->delta;

    v3_set(p, at->x, at->y, 0.0f);
    ((void (*)(void *, Obj *, V3 *))e->fn)(o, owner, p);
}

static inline void orient(void *mtx, V3 dir, V3 up)
{
    FUN_00143180(mtx, &dir, &up, 1.0f);
}

static inline void emitter_start(Self *self, Emitter *e)
{
    if (FUN_0018af88(e->handle) == 0) {
        e->handle = FUN_0018ac88();
        self->em.id = 1;
    }
    FUN_0018ad50(e->handle);
}

static inline void spread(Self *self, V3 *v, s32 i)
{
    v->z = self->part[i].z;
    self->part[i].radius += 2.0f * frand() + -1.0f;
    v->x = FUN_00142c98(self->part[i].angle) * self->part[i].radius;
    v->y = -FUN_00142d50(self->part[i].angle) * self->part[i].radius;
}

void WhirlpoolEffect_v3(Self *self, V3 *dir, V2 *at)
{
    char *mtx = self->mtx;
    Emitter *e = &self->em;
    V3 v;
    s32 i;
    s32 j;

    {
        Obj *node = owner_node(self->owner);

        node_place(node, self->owner, &v, at);
    }
    v3_set(&v, 0.0f, 1.0f, 0.0f);
    orient(mtx, *dir, v);
    emitter_start(self, e);
    FUN_0018adc8(e->handle, mtx);
    v3_set(&v, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 20; i++) {
        spread(self, &v, i);
        particle_add(D_006C9CB0, &v, &D_004D5838, 0.0f);
        particle_add(D_006C9C58, &v, &D_004D5838, 0.0f);
        self->part[i].angle += 3000;
    }
    FUN_0018ad88(e->handle);
    for (j = 0; j < 20; j++) {
        spread(self, &v, j);
        v.x += dir->x;
        v.y += dir->y;
        v.z += dir->z;
        particle_add(D_006C9D08, &v, &D_004D5838, 0.0f);
    }
}
