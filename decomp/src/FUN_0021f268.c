/* FUN_0021f268 (SpellFireBlast): fase de carga: acompanha as duas mãos com faíscas e luz crescente e, no fim, mira no
   alvo (ou para a frente) e começa a rajada. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **bank;            /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

/* luz ligada na grade do cenário */
typedef struct Light {
    struct Light *next;     /* 0x00 */
    struct Light *prev;     /* 0x04 */
    u8 b8, b9;              /* 0x08 */
    s16 r0, g0, b0, a0;     /* 0x0A */
    s16 r1, g1, b1, a1;     /* 0x12 */
    char p1A[2];
    f32 rad0, inv0;         /* 0x1C */
    f32 rad1, inv1;         /* 0x24 */
    f32 f2C;                /* 0x2C */
    V3 pos;                 /* 0x30 */
} Light;

/* SpellFireBlast (nome do RTTI) */
typedef struct FireBlast {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    s32 f14;
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    s32 phase;              /* 0x30: 0 carga, 1 rajada */
    s32 time;               /* 0x34 */
    s32 end;                /* 0x38 */
    s32 charge;             /* 0x3C: quadros de carga */
    s32 yaw;                /* 0x40 */
    V3 dir;                 /* 0x44 */
    V3 handL;               /* 0x50 */
    V3 handR;               /* 0x5C */
    V3 a;                   /* 0x68 */
    V3 b;                   /* 0x74 */
    Light light;            /* 0x80 */
} FireBlast;

typedef struct Forced { s32 n; } Forced;

asm(".extern D_003F8C98, 4");

typedef void (*PFV)(void *);

extern Forced D_003F7F60;
extern char D_006C5958[];
extern char *D_003F8C98;

#ifdef __mips__
extern Actor *FUN_001f4d80(Actor *, f32, f32, s32, f32, s32, s64, s32);
#else
extern Actor *FUN_001f4d80(Actor *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, V3 *, f32);
extern void FUN_00173298(Light *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }
static inline f32 o_tall(void *o) { VE *e = VENT(o, 0x38); return ((PFF)e->f)((char *)o + e->d); }
static inline s32 m_50(void *o) { VE *e = VENT(o, 0x50); return ((PFI)e->f)((char *)o + e->d); }
static inline void *o_130(void *o) { VE *e = VENT(o, 0x130); return ((PFP)e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_inc(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_dec(V3 *v, V3 *o) { v->x -= o->x; v->y -= o->y; v->z -= o->z; }

/* o nível forçado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(FireBlast *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline void v3_norm(V3 *r, V3 *v)
{
    f32 s = rsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
    *r = *v;
}

/* alcance da luz e o inverso do quadrado */
static inline void light_range(Light *l, f32 r)
{
    f32 inv = 1.0f / (r * r);

    l->rad1 = r;
    l->rad0 = r;
    l->inv0 = inv;
    l->inv1 = inv;
}

/* posição de um osso do ator; macro porque o 1.0f fica num registrador salvo entre as duas chamadas */
#define BONE(self, id, out, t) \
    { \
        void *m = m_10(o_138((self)->o)); \
\
        *(t) = *o_pos((self)->o); \
        FUN_0017e2c0(m, t, o_yaw((self)->o), (self)->o->pool, id, out, 0, 1.0f); \
    }

void FUN_0021f268(FireBlast *self)
{
    V3 mid;
    V3 t;
    V3 p;
    V3 q;
    V3 d;
    V3 *l = &self->handL;
    V3 *r = &self->handR;
    Light *light = &self->light;
    Actor *target;
    s32 i;

#ifdef __mips__
    target = FUN_001f4d80(self->o, 0.0f, 400.0f, 0, 0.0f, 1, (s64)0x8000 << 21, 0);
#else
    target = FUN_001f4d80(self->o, 0, 1, (s64)0x8000 << 21, 0, 0.0f, 400.0f, 0.0f);
#endif
    BONE(self, 1, l, &mid);
    BONE(self, 0, r, &mid);
    v3_sub(&t, r, l);
    v3_add(&mid, l, &t);
    self->light.pos = mid;
    FUN_00173298(light);
    v3_set(&t, 0.0f, 0.0f, 0.0f);
    if (get_level(self) < 4) {
        s32 k;

        for (k = 0; k < 5; k++)
            particle_add(D_006C5958, l, &t, 0.16f);
    } else {
        for (i = 0; i < 10; i++) {
            particle_add(D_006C5958, l, &t, 0.16f);
            particle_add(D_006C5958, r, &t, 0.16f);
        }
    }
    light_range(light, (f32)self->time / (f32)self->charge * 60.0f + 60.0f);
    if (self->time == self->charge - 10)
        FUN_001a43f8(lump_get_entry(*self->o->bank, D_003F8C98, 1), 0, 1.0f);
    if (self->time > self->charge) {
        self->time = 0;
        self->end = 45;
        self->yaw = self->o->yaw;
        self->phase = 1;
        {
            VE *e = &self->vt[6];

            ((PFV)e->f)((char *)self + e->d);
        }
        if (target) {
            p = *o_pos(target);
            p.z += o_tall(target) * 0.6f;
            q = mid;
            if (get_level(self) < 4)
                q = self->handL;
            v3_sub(&d, &p, &q);
            self->dir = d;
            v3_norm(&d, &self->dir);
        } else {
            Actor *o = self->o;

            v3_set(&p, FUN_00142c98(o->yaw), FUN_00142d50(o->yaw), 0.0f);
            self->dir = p;
            v3_norm(&p, &self->dir);
        }
    }
}
