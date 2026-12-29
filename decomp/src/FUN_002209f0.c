/* FUN_002209f0 (SpellFireBlast): testa a rajada no ponto pos: bate no chão (bit 0) e queima quem estiver no caminho
   (bit 1). Nomes são hipóteses. */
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

/* objeto de teste criado na pilha, só para as colisões */
typedef struct Probe { VE *vt; char p04[0x7C]; } Probe;

extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003F89A8[];
extern void *D_003F7368;
extern struct { s64 v; } D_003F7D88;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void Projectile_construct(Probe *, V3 *, Actor *);
extern void Projectile_v21(Probe *, s32);
extern f32 FUN_0019f790(FireBlast *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);
extern f32 world_ground_height(void *, V3 *, f32);
extern void FUN_00182890(V3 *, V3 *, Actor **, s32);
extern s64 actor_get_flags(void *);
extern s32 FUN_00185af8(void *, void *, V2 *);
extern s32 FUN_001856a0(void *, void *, V2 *);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif
extern s32 effect_on_fire_add(void *, s32, void *);
extern void FUN_001acd30(void *, void *, char *);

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

static inline s32 below(f32 z, f32 ground) { return z < ground; }
static inline void v3_copy(V3 *d, V3 *s) { *d = *s; }

/* valor do poder no nível atual */
static inline f32 stat(FireBlast *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)get_level(self)]);
}

static inline void burn(FireBlast *self, Actor *t, f32 dmg, u32 flags)
{
#ifdef __mips__
    FUN_00163408(t, self->o, dmg, dmg, flags, 0, 0, 0, 0);
#else
    FUN_00163408(dmg, dmg, t, self->o, flags, 0, 0, 0, 0);
#endif
    effect_on_fire_add(t, 180, self->o);
    FUN_001acd30(t, self->o, self->def->name);
}

s32 spell_fire_blast_hit(FireBlast *self, V3 *pos)
{
    V3 step;
    V3 p;
    Probe probe;
    Probe *pb;
    V3 lo;
    V3 hi;
    union { V3 v; V2 push; } e;
    V3 r0;
    V3 r1;
    Actor *list[32];
    s64 saved;
    s32 flags = 0x20;
    s32 hit;
    s32 i;
    f32 dmg;

    v3_set(&p, FUN_00142c98(self->yaw), FUN_00142d50(self->yaw), 0.0f);
    v3_set(&step, p.x * 10.0f, p.y * 10.0f, p.z);
    v3_add(&p, pos, &step);
    pb = &probe;
    Projectile_construct(pb, &p, self->o);
    dmg = FUN_0019f790(self);
    switch (get_level(self)) {
    case 1:
        flags = 0x4000020;
        break;
    case 2:
        flags = 0x4000020;
        break;
    case 3:
        flags = 0x8000020;
        break;
    case 4:
        flags = 0x8000020;
        break;
    case 5:
        flags = 0x8000020;
        break;
    }
    if (rndf(self) < stat(self, D_003F89A8))
        flags |= 0x800;
    {
        f32 z;

        lo = *o_pos(pb);
        z = world_ground_height(D_003F7368, &lo, o_rad(pb));
        hit = below(o_pos(pb)->z, z);
    }
    v3_set(&lo, 0.0f, 0.0f, 0.0f);
    v3_set(&hi, 0.0f, 0.0f, 0.0f);
    v3_copy(&hi, pos);
    v3_copy(&lo, &hi);
    v3_set(&r0, 1.0f, 1.0f, 1.0f);
    v3_mul(&e.v, &r0, 24.0f);
    v3_dec(&lo, &e.v);
    v3_set(&r1, 1.0f, 1.0f, 1.0f);
    v3_mul(&e.v, &r1, 24.0f);
    v3_inc(&hi, &e.v);
    saved = D_003F7D88.v;
    D_003F7D88.v = (((s64)0xA002 << 17) | 0x8210) << 5;
    FUN_00182890(&lo, &hi, list, 30);
    D_003F7D88.v = saved;
    for (i = 0; list[i]; i++) {
        Actor *t = list[i];

        if (t && !m_50(o_130(t))) {
            if (actor_get_flags(t) & 0x2000) {
                e.push.x = 0.0f;
                e.push.y = 0.0f;
                if (FUN_00185af8(&probe, t, &e.push)) {
                    hit |= 2;
                    burn(self, t, dmg, flags);
                }
            } else {
                e.push.x = 0.0f;
                e.push.y = 0.0f;
                if (FUN_001856a0(&probe, t, &e.push)) {
                    hit |= 2;
                    burn(self, t, dmg, flags);
                }
            }
        }
    }
    Projectile_v21(&probe, 2);
    return hit;
}
