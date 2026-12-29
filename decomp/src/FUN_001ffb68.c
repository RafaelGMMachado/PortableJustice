#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

/* FUN_001ffb68: construtor do objeto de raio (base FUN_0019f2c8); o update e a FUN_00200b60.
   Cria tres efeitos, toca o som do dono e inicia o raio a partir da posicao e do rumo dele.
   Nomes sao hipoteses. */

asm(".extern D_003F8AE0, 4");
asm(".extern D_003F8AE8, 4");

/* Entrada de vtable do g++ 2.95: { delta, indice, funcao }. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Res Res;

typedef struct Owner {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 6];
    char pool[0x260 - 0xA8];/* 0x0A8 */
    char **names;           /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;               /* 0x3DC */
} Owner;

typedef struct Node {
    struct Node *next;      /* 0x00 */
    struct Node *prev;      /* 0x04 */
    u8 b8, b9;              /* 0x08 */
    s16 cA;                /* 0x0A */
    s16 cC;                /* 0x0C */
    s16 cE;                /* 0x0E */
    s16 c10;               /* 0x10 */
    s16 c12;               /* 0x12 */
    s16 c14;               /* 0x14 */
    s16 c16;               /* 0x16 */
    s16 c18;               /* 0x18 */
    char p1A[2];
    f32 f1C, f20;           /* 0x1C */
    f32 f24, f28;           /* 0x24 */
    f32 f2C;                /* 0x2C */
} Node;

typedef struct Anim {
    s32 a;                  /* 0x00 */
    s32 b;                  /* 0x04 */
    char m[0x30];           /* 0x08 */
} Anim;

typedef struct Beam {
    s32 x0;                 /* 0x000 */
    u32 x4;                 /* 0x004 */
    s32 x8;                 /* 0x008 */
    s32 xC;                 /* 0x00C */
    Owner *owner;           /* 0x010 */
    f32 x14;                /* 0x014 */
    s32 state;              /* 0x018 */
    s32 x1C;                /* 0x01C */
    s32 t0;                 /* 0x020 */
    s32 x24;                /* 0x024 */
    s32 x28;                /* 0x028 */
    void *vt;               /* 0x02C */
    s32 end;                /* 0x030 */
    void *voice;            /* 0x034 */
    Anim anim;              /* 0x038 */
    s32 cur;                /* 0x070 */
    s32 x74;                /* 0x074 */
    s32 x78;                /* 0x078 */
    s32 x7C;                /* 0x07C */
    s32 x80;                /* 0x080 */
    V3 a;                   /* 0x084 */
    V3 b;                   /* 0x090 */
    f32 z;                  /* 0x09C */
    f32 len;                /* 0x0A0 */
    f32 z1;                 /* 0x0A4 */
    f32 z0;                 /* 0x0A8 */
    f32 zAC;                /* 0x0AC */
    f32 maxLen;             /* 0x0B0 */
    Node node;              /* 0x0B4 */
    V3 tip;                 /* 0x0E4 */
    V3 dir;                 /* 0x0F0 */
    V3 ray;                 /* 0x0FC */
    s32 didHit;             /* 0x108 */
    s32 count;              /* 0x10C */
} Beam;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
/* Chamadas virtuais */
static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);
    return ((PFP)e->f)((char *)o + e->d);
}

static inline s32 o_yaw(void *o)
{
    VE *e = VENT(o, 0x18);
    return ((PFI)e->f)((char *)o + e->d);
}

static inline void *o_138(void *o)
{
    VE *e = VENT(o, 0x138);
    return ((PFP)e->f)((char *)o + e->d);
}

static inline void *m_10(void *o)
{
    VE *e = VENT(o, 0x10);
    return ((PFP)e->f)((char *)o + e->d);
}


typedef struct Clock { s32 t; } Clock;
extern Clock D_003F736C;
extern char *D_003F8AE0, *D_003F8AE8;
extern char D_006C4C28[], D_006C4CD8[], D_006C4E38[];
extern char D_003B90E0[];

extern void Spell_construct(Beam *, s32, Owner *, s32, s32);
extern void handle_set(void **, void *);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Anim *, V3 *, V3 *);
extern void FUN_0018b530(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
extern Res *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, Res *, s32);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00173128(Node *);

static inline void h_init(void **h)
{
    *h = 0;
    handle_set(h, 0);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 v3_y(V3 *v)
{
    return v->y;
}

static inline void v3_add(V3 *v, V3 *o)
{
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}


static inline void node_init(Node *n)
{
    n->next = 0;
    n->prev = 0;
}

static inline void node_flags(Node *n)
{
    n->b8 = 0;
    n->b9 = 0;
}

static inline void node_reset(Node *n)
{
    n->f1C = 60.0f;
    n->f20 = 0.000277777777f;
    n->f24 = 60.0f;
    n->f28 = 0.000277777777f;
    n->f2C = 1.0f;
    n->cA = 0;
    n->cC = 0;
    n->cE = 0;
    n->c10 = 0;
    n->c12 = 0;
    n->c14 = 0;
    n->c16 = 0;
    n->c18 = 0;
    n->b8 = 0;
    FUN_00173128(n);
}

Beam *SpellHeatVision_construct(Beam *self, s32 a1, s32 a2, s32 a3, Owner *owner, s32 a5)
{
    Anim *p;
    V3 v1;
    V3 v2;
    V3 t;
    V3 fwd;
    f32 rayY;
    f32 dirZ;

    Spell_construct(self, a3, owner, a5, 1);
    self->vt = D_003B90E0;
    self->end = D_003F736C.t;
    h_init(&self->voice);
    p = &self->anim;
    p->a = 0;
    p->b = 0;
    lib_memset(p->m, 0, 0x30);
    v1.x = 0.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    v3_set(&v2, 0.0f, 1.0f, 0.0f);
    FUN_00383760(p, &v1, &v2);
    self->cur = -1;
    v3_set(&self->a, 0.0f, 0.0f, 0.0f);
    v3_set(&self->b, 0.0f, 0.0f, 0.0f);
    node_init(&self->node);
    v3_set(&self->tip, 0.0f, 0.0f, 0.0f);
    node_flags(&self->node);
    v3_set(&self->dir, 0.0f, 0.0f, 0.0f);
    v3_set(&self->ray, 0.0f, 0.0f, 0.0f);
    rayY = v3_y(&self->ray);
    FUN_0018b530(D_006C4C28, 200, 50, 50, 100, 200, 50, 50, 15.0f, 12.0f, rayY, -64, 1, 1, 8, 0);
    FUN_0018b530(D_006C4CD8, 200, 50, 50, 100, 200, 50, 50, 28.0f, 10.0f, rayY, -64, 0, 1, 8, 0);
    FUN_0018b530(D_006C4E38, 255, 0, 0, 26, 200, 20, 10, 20.0f, 20.0f, rayY, 26, 0, 0, 6, 0);
    self->t0 = D_003F736C.t;
    self->state = 8;
    {
        Res *r;

        if (self->owner->f3DC)
            r = lump_get_entry(self->owner->names[0], D_003F8AE8, 1);
        else
            r = lump_get_entry(self->owner->names[0], D_003F8AE0, 1);
        FUN_00106a88(0.2f, self->owner->pool, r, 0x806);
    }
    {
        void *m = m_10(o_138(self->owner));

        t = *o_pos(self->owner);
        FUN_0017e2c0(m, BYREF_ARG(t), o_yaw(self->owner), self->owner->pool, 9, &self->a, 0, 1.0f);
    }
    self->zAC = self->a.z;
    self->z = self->a.z;
    self->z0 = self->a.z;
    self->z1 = self->a.z;
    self->len = 0.0f;
    self->b = *o_pos(self->owner);
    {
        Owner *o = self->owner;
        f32 sn = FUN_00142c98(o->yaw);

        v3_set(&fwd, sn, FUN_00142d50(o->yaw), 0.0f);
    }
    dirZ = fwd.z;
    v3_mul(&t, &fwd, self->len * 500.0f);
    v3_add(&self->b, &t);
    self->x80 = -9;
    self->x7C = 0;
    self->b.z = self->z;
    self->x78 = 0;
    t = self->a;
    self->tip = t;
    node_reset(&self->node);
    self->maxLen = dirZ;
    self->x74 = 0;
    self->didHit = 0;
    self->count = 0;
    return self;
}
