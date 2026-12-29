/* FUN_00216880 (SpellLassoYank): golpe no alvo puxado: empurra ate o impacto, aplica o dano e solta.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Part { V3 pos; V3 vel; } Part;
/* corda (curva de particulas) */
typedef struct Rope {
    s32 n;                  /* 0x00 */
    char p04[4];
    f32 len;                /* 0x08 */
    char p0C[8];
    struct Part *parts;     /* 0x14 */
    V3 end;                 /* 0x18 */
    char p24[0x38];
    f32 tail;               /* 0x5C */
    char p60[0x20];
} Rope;
typedef struct Ref { char p00[0xC]; struct Actor *obj; } Ref;
typedef struct Handle { Ref *p; } Handle;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x10C];       /* 0x0A8 */
    Ref *lock;              /* 0x1B4 */
    char p1B8[0xA8];
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    struct Rope *f4A0;      /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
    char p4D8[0x220];
    char f6F8[4];           /* 0x6F8 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct SpellLassoYank {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 t;                  /* 0x34 */
    s32 tMax;               /* 0x38 */
    V3 tip;                 /* 0x3C */
    char p48[4];
    Rope *held;             /* 0x4C */
    Rope a;                 /* 0x050 */
    Rope b;                 /* 0x0D0 */
    Rope c;                 /* 0x150 */
    Handle target;          /* 0x1D0 */
} SpellLassoYank;
typedef SpellLassoYank Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern s32 lib_fixunssfsi(f32);
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void list_free_all(void *);
extern void handle_set(Handle *, Actor *);
extern Actor *handle_target(Handle *);
extern s32 FUN_00186828(Actor *, V3 *, Actor *, s32, void *, s32);
extern f32 FUN_0019f790(Self *);
extern void FUN_001acd30(Actor *, Actor *, void *);
extern s32 FUN_001c83f8(Actor *, Actor *, u32, V3 *, f32, f32);
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
/* metodo 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}
static inline s32 iround(f32 x) { return (s32)(x + 0.5f); }
static inline s32 irand(Self *s)
{
    s->seed = s->seed * 0x19660D + 0x3C6EF35F;
    return s->seed >> 16;
}
static inline f32 frand(Self *s) { return irand(s) * (1.0f / 65536.0f); }
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}
static inline void h_new(Handle *h, Actor *o) { h->p = 0; handle_set(h, o); }
static inline Actor *h_get(Handle *h) { return handle_target(h); }
static inline void h_free(Handle *h) { list_free_all(h); }

extern char D_003D8E50[], D_003F89A8[], D_003D8E90[], D_003F89A0[];

void FUN_00216880(Self *self)
{
    V3 v;
    union { V3 v; Handle h; s32 pad[4]; } u;
    V3 d;
    V3 n;
    V3 e;
    s32 hit = iround(self->tMax * 0.32f);

    Handle *h = &self->target;

    if (self->target.p) {
        if (self->t < hit) {

            {
                V3 *p = o_pos(self->o);

                v3_sub3(&d, p, o_pos(handle_target(h)));
            }
            v3_norm(&u.v, &d);
            v3_mul(&v, &u.v, 72.0f);
            {
                Handle *z = &self->target;
                Actor *a = handle_target(z);

                FUN_00186828(a, &v, handle_target(z), 0, 0, 0);
            }
        }
        if (self->target.p && self->t >= hit) {
            f32 dmg = FUN_0019f790(self);
            f32 crit = stat(self, D_003D8E50);
            u32 flags;

            FUN_001acd30(handle_target(&self->target), self->o, self->def->name);
            flags = 0x8000020;
            if (frand(self) < stat(self, D_003F89A8))
                flags = 0x8000820;
            v3_set(&v, 0.0f, 0.0f, 0.0f);
            if (frand(self) < stat(self, D_003D8E90)) {
                f32 k = stat(self, D_003F89A0) * 100.0f;
                V3 *p = o_pos(handle_target(&self->target));

                v3_sub3(&e, p, o_pos(self->o));
                v3_norm(&n, &e);
                v3_mul(&u.v, &n, k);
                v = u.v;
                flags |= 0x10000000;
            }
            {
                Handle *g = &self->target;
                Actor *o = self->o;

                FUN_001c83f8(o, handle_target(g), flags, &v, dmg, dmg + crit * dmg);
                h_new(&u.h, 0);
                handle_set(g, h_get(&u.h));
                h_free(&u.h);
            }
        }
    }
    if (self->t >= self->tMax)
        spell_end(self);
}
