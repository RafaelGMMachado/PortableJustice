/* FUN_00216480 (SpellLassoYank): puxa o alvo ate o dono; perto o bastante, comeca o golpe.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8BF0, 4");
asm(".extern D_003F8BFC, 4");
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
extern f32 sqrtf(f32); /* FUN_0036e610 */
extern CheatLevel D_003F7F60;
extern Actor *handle_target(Handle *);
extern s32 FUN_00186828(Actor *, V3 *, Actor *, s32, void *, s32);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern s32 FUN_001085f8(void *);
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_rad(Actor *o) { VE *e = VENT(o, 0x28); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_height(Actor *o) { VE *e = VENT(o, 0x38); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_scale(Actor *o) { VE *e = VENT(o, 0x78); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
/* metodo 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

extern char *D_003F8BF0, *D_003F8BFC;

void FUN_00216480(Self *self)
{
    V3 d;
    V3 old;
    V3 t;
    V3 b;
    Handle *h = &self->target;
    f32 dist;
    f32 r;

    if (!self->target.p)
        goto end;
    {
        V3 *p = o_pos(self->o);

        v3_sub3(&d, p, o_pos(handle_target(h)));
    }
    dist = sqrtf(v3_dot(&d, &d));
    v3_scale(&d, invsqrt(dist));
    v3_scale(&d, 72.0f);
    r = o_rad(self->o);
    r += o_rad(handle_target(h));
    if (dist < r + 24.0f) {
        Actor *o = self->o;
        void *anim = lump_get_entry(*o->names, o->f3DC ? D_003F8BFC : D_003F8BF0, 1);

        FUN_00106938(self->o->pool, anim, 0x802, 0.1f, 0.2f);
        self->t = 0;
        self->tMax = FUN_001085f8(anim);
        self->state = 3;
        self->o->f4A0 = self->held;
    } else {
        old = *o_pos(handle_target(h));
        {
            Actor *a = handle_target(h);

            FUN_00186828(a, &d, handle_target(h), 0, 0, 0);
        }
        v3_sub3(&t, &old, o_pos(handle_target(h)));
        if (v3_dot(&t, &t) < 36.0f) {
end:
            spell_end(self);
        } else {
            f32 k = o_height(handle_target(h));

            k = k * 0.5f * o_scale(handle_target(h));
            {
                V3 *p = o_pos(handle_target(h));

                v3_set(&b, 0.0f, 0.0f, k);
                v3_add3(&t, p, &b);
            }
            self->a.end = t;
        }
    }
}
