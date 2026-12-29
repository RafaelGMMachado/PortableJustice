/* FUN_001ee1d8 (EffectGLHammer): a pancada: treme a camera, levanta poeira, toca o som e fere (e empurra) quem estiver
   perto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F8A64, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 ang;                /* 0x004 */
    char p006[0x25A];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x3A4];
    s32 action;             /* 0x784 */
} Actor;

typedef struct Mat34 { f32 v[9]; V3 pos; } Mat34;

/* EffectGLHammer (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x004 */
    char *vt;               /* 0x008 */
    Actor *hero;            /* 0x00C */
    s32 level;              /* 0x010 */
    void *obj;              /* 0x014 */
    void *tex;              /* 0x018 */
    V3 pos;                 /* 0x01C */
    V3 off;                 /* 0x028 */
    V3 dir;                 /* 0x034 */
    V3 axis;                /* 0x040 */
    V3 fwd;                 /* 0x04C */
    Mat34 mtx;              /* 0x058 */
    f32 ground;             /* 0x088 */
    s32 f8C;
    char trail[0x58];       /* 0x090 */
    char emitter[0x30];     /* 0x0E8 */
    V3 emitPos;             /* 0x118 */
    char p124[0x34];
    s32 state;              /* 0x158 */
    f32 ang;                /* 0x15C */
    f32 speed;              /* 0x160 */
    f32 scale;              /* 0x164 */
    f32 base;               /* 0x168 */
    f32 damage;             /* 0x16C */
    f32 f170;               /* 0x170 */
    f32 radius;             /* 0x174 */
    f32 len;                /* 0x178 */
    V3 org;                 /* 0x17C */
    V3 f188;                /* 0x188 */
    s32 f194;               /* 0x194 */
    s32 ticks;              /* 0x198 */
    s32 grow;               /* 0x19C */
    void *markTex;          /* 0x1A0 */
    void *markObj;          /* 0x1A4 */
    V3 mark;                /* 0x1A8 */
    s32 alpha;              /* 0x1B4 */
    s32 push;               /* 0x1B8 */
    s32 stun;               /* 0x1BC */
    f32 force;              /* 0x1C0 */
} Self;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

/* chamadas virtuais do ator */
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }

#define POS(o) ((V3 *)vptr(o, 0x8))
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern void *handle_target(void *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern s32 lib_fixunssfsi(f32);

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

static inline void v3_norm(V3 *v)
{
    f32 k = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, k);
}

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
extern char D_003D9A38[];
extern char D_006C3EB0[];
extern char *D_003F8A64;
extern void FUN_00182890(V3 *, V3 *, Actor **, s32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_0015ead0(s32, f32);
extern void FUN_001ad6f8(V3 *, s32, s32, s32, s32, u32, f32);
extern s32 FUN_001292c0(Actor *, V3 *, s32, s32, char *, s32, f32, f32);
extern void FUN_001acd30(Actor *, Actor *, char *);
extern void FUN_001ee1d8(Self *);

static inline V3 v3_normalize(V3 *v)
{
    v3_norm(v);
    return *v;
}

/* no EE a ordem dos parametros decide a ordem dos moves; fora dele vale a ordem da definicao */
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, s32, s32, V3 *);
#define DAMAGE(a, b, x, y, f, v) FUN_00163408(a, b, x, y, f, 0, 0, 0, v)
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, s32, s32, V3 *);
#define DAMAGE(a, b, x, y, f, v) FUN_00163408(x, y, a, b, f, 0, 0, 0, v)
#endif

static inline const s32 *max_p(const s32 *a, const s32 *b) { return *a < *b ? b : a; }

/* elemento da lista pelo deslocamento em bytes (a ordem da soma e a do original) */
static inline Actor **slot_at(s32 off, Actor **l) { return (Actor **)((char *)l + off); }

void FUN_001ee1d8(Self *self)
{
    V3 a, b, c, d, e;
    Actor *list[64];
    V3 f, g, h;
    s32 three;
    s64 mask;
    u32 flags = 0x8000060;
    s32 i;
    f32 r, k;
    Actor **p, **q;
    s32 off;

    FUN_0015ead0(0, self->level * 3.0f + 20.0f);
    three = 3;
    k = *max_p(&self->level, &three) * 12.0f;
    c = self->dir;
    v3_mul(&b, &c, k);
    v3_sub(&a, &self->pos, &b);
    r = self->radius;
    FUN_001ad6f8(&a, 1, 2, 4, 2, 4, 40.0f);
    FUN_001292c0(self->hero, &a, 500, 0, D_006C3EB0, 0, r * 1.5f, 4.0f);
    FUN_001a43f8(lump_get_entry(self->hero->names[0], D_003F8A64, 1), handle_target(&self->owner), 1.0f);
    mask = ((s64)0xB002 << 22) | 0x200;
    FUN_00181bb8(&mask);
    d.x = r; d.y = r; d.z = 72.0f;
    v3_sub(&b, &self->pos, &d);
    e.x = r; e.y = r; e.z = 72.0f;
    v3_add(&d, &self->pos, &e);
    q = list;   /* `q` reatribuido no laco: impede o cc1 de tratar o endereco como invariante */
    FUN_00182890(&b, &d, q, 64);
    FUN_00181bd0();
    if (self->push)
        flags = 0x10000060;
    if (self->stun)
        flags |= 0x800;
    for (i = 0; (off = i * (s32)sizeof(Actor *), p = list, *slot_at(off, p)); i++) {
        Actor *o = (q = p, *slot_at(i * (s32)sizeof(Actor *), q));

        FUN_001acd30(o, self->hero, D_003D9A38);
        v3_zero(&e);
        if (self->push) {
            v3_sub(&h, POS(o), &self->pos);
            g = v3_normalize(&h);
            v3_mul(&f, &g, self->force);
            e = f;
        }
        DAMAGE(o, self->hero, self->damage, self->damage, flags, &e);
    }
}
