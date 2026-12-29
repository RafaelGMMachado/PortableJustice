/* FUN_00220f00 (SpellFireBlast): deixa uma poça de fogo no chão onde a rajada bateu, se houver menos de duas por
   perto. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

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

typedef struct TI { s16 d; s16 i; void *ti; } TI;
typedef struct Pool Pool;

extern Forced D_003F7F60;
extern void *D_003F7368;
extern struct { s64 v; } D_003F7D88;
extern char MagicFire_type[], GameObject_type[];

extern void FUN_00182890(V3 *, V3 *, Actor **, s32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern f32 world_ground_height(void *, V3 *, f32);
extern void *FUN_0017b380(s32);
extern f32 FUN_0019f848(FireBlast *);
extern Pool *MagicFire_construct(Pool *, V3 *, s32, Actor *, f32);
extern void floor_sprite_add_rotated(V3 *, s16, s32, s32, s32, f32);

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

/* sorteio do próprio objeto (LCG), 0 a 65535 */
static inline u32 rnd(FireBlast *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}
static inline f32 rndf(FireBlast *self) { return (f32)(s32)rnd(self) * 0.0000152587890625f; }

static inline void v3_copy(V3 *d, V3 *s) { *d = *s; }

/* min.s e abs.s por asm, como no jogo */
static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline f32 fabs_s(f32 a)
{
    f32 r;

#ifdef __mips__
    asm("abs.s %0,%1" : "=f"(r) : "f"(a));
#else
    r = __builtin_fabsf(a);
#endif
    return r;
}

/* dynamic_cast para a classe da poça */
static inline Pool *as_pool(Actor *o)
{
    VE *e = o->vt;

    return lib_dynamic_cast(e->f, MagicFire_type, 1, (char *)o + e->d, GameObject_type, o);
}

void FUN_00220f00(FireBlast *self, V3 *pos)
{
    V3 lo;
    V3 hi;
    V3 p;
    V3 r0;
    V3 r1;
    Actor *list[32];
    s64 saved;
    s32 n;
    s32 i;
    f32 z;
    f32 lim;

    if (self->o->f3DC)
        return;
    v3_set(&lo, 0.0f, 0.0f, 0.0f);
    v3_set(&hi, 0.0f, 0.0f, 0.0f);
    v3_copy(&hi, pos);
    v3_copy(&lo, &hi);
    v3_set(&r0, 1.0f, 1.0f, 1.0f);
    v3_mul(&p, &r0, 120.0f);
    v3_dec(&lo, &p);
    v3_set(&r1, 1.0f, 1.0f, 1.0f);
    v3_mul(&p, &r1, 120.0f);
    v3_inc(&hi, &p);
    saved = D_003F7D88.v;
    D_003F7D88.v = (s64)0x8002 << 22;
    FUN_00182890(&lo, &hi, list, 30);
    D_003F7D88.v = saved;
    n = 0;
    for (i = 0; list[i]; i++) {
        Actor *o = list[i];

        if (o && as_pool(o))
            n++;
    }
    if (n >= 2)
        return;
    p = *pos;
    z = world_ground_height(D_003F7368, &p, 12.0f);
    z = fmin_s(o_pos(self->o)->z, z);
    lim = 48.0f;
    if (fabs_s(pos->z - z) > lim)
        return;
    p.z = z;
    p.x = pos->x + rndf(self) * 5.0f;
    p.y = pos->y + rndf(self) * 5.0f;
    {
        Pool *q = FUN_0017b380(0xC0);
        s32 lv = get_level(self);

        MagicFire_construct(q, &p, lv, self->o, FUN_0019f848(self));
    }
    floor_sprite_add_rotated(&p, (s16)rnd(self), 0, 0, 0, lim);
}
