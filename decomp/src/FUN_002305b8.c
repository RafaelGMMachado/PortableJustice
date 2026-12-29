/* FUN_002305b8 (SpellGrinders): desenha os dois discos nas maos do dono. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
typedef struct Mat33 { f32 m[9]; } Mat33;
typedef struct Mat34 { V3 x, y, z, p; } Mat34;
/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x38C];
    char f6F8[0x138];       /* 0x6F8 */
    Comp *f830;             /* 0x830 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct Model { char p00[0x4A]; s8 f4A; } Model;
typedef struct Handle { void *p; } Handle;
/* luz com emissor preso */
typedef struct Emit { s32 f0; s32 on; char p08[0x28]; V3 pos; char p3C[0x34]; } Emit;
typedef struct Light { char p00[0x58]; Emit e; } Light;
typedef struct SpellGrinders {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C */
    s32 t1;                 /* 0x20 */
    char p24[4];
    s32 f28;                /* 0x28 */
    VE *vt;                 /* 0x2C */
    s32 first;              /* 0x30 */
    V3 dir;                 /* 0x34 */
    s16 f40;                /* 0x40 */
    s16 f42;                /* 0x42 */
    s32 fxA;                /* 0x44 */
    s32 fxB;                /* 0x48 */
    s32 fxC;                /* 0x4C */
    Model *model;           /* 0x50 */
    void *tex;              /* 0x54 */
    char p58[4];
    char mtx[0x30];         /* 0x5C */
    f32 size;               /* 0x8C */
    s32 tStart;             /* 0x90 */
    s32 len;                /* 0x94 */
    s32 snd;                /* 0x98 */
    V3 tipA;                /* 0x9C */
    V3 tipB;                /* 0xA8 */
    Handle target;          /* 0xB4 */
    s32 hit;                /* 0xB8 */
    s32 oldHit;             /* 0xBC */
    Light lightA;           /* 0x0C0 */
    Light lightB;           /* 0x188 */
    s32 count;              /* 0x250 */
} SpellGrinders;
typedef SpellGrinders Self;
static inline void *vp(Actor *o, s32 off) { VE *e = VENT(o, off); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 vi(Actor *o, s32 off) { VE *e = VENT(o, off); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 vf(Actor *o, s32 off) { VE *e = VENT(o, off); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline void set_pos(Actor *o, V3 *p) { VE *e = VENT(o, 0x10); ((void (*)(void *, V3 *))e->f)((char *)o + e->d, p); }
static inline void set_rad(Actor *o, f32 r) { VE *e = VENT(o, 0x30); ((void (*)(void *, f32))e->f)((char *)o + e->d, r); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_inc(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
extern s32 lib_fixunssfsi(f32);
/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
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

extern char D_003F89B8[];
extern s32 D_003F736C;
extern V3 D_004D5838;
extern s32 FUN_0018ac88(void);
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_0017d850(void *, s64, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
extern void FUN_0017e9c8(s32);
extern Mat34 FUN_00231af8(Self *, s32, BYREF(V3));
extern void FUN_00141618(Mat34 *, Mat34 *, Mat34 *);
extern void FUN_00142318(Mat34 *, f32);
extern s32 gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, s32, s32, s32);
extern void FUN_001731d0(Emit *);
extern void FUN_00173298(Emit *);
extern void FUN_0017ea50(void);
extern void FUN_00172898(void);

static inline void v3_norm(V3 *r, V3 *v)
{
    v3_scale(v, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    *r = *v;
}
static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}
static inline void m34_clear(Mat34 *m) { lib_memset(m, 0, sizeof(Mat34)); }
/* Posicao de um osso do dono. */
#define bone(id, out)                                                                            \
    {                                                                                            \
        void *m_ = vp(vp(self->o, 0x138), 0x10);                                                 \
                                                                                                 \
        s7 = *o_pos(self->o);                                                                    \
        FUN_0017e2c0(m_, &s7, vi(self->o, 0x18), self->o->pool, id, out, 0, 1.0f);                 \
    }

void SpellGrinders_v5(Self *self)
{
    V3 a0, b0, a1, b1, da, db;
    V3 s7, s8, s9, sA, sB, sC, sD, sE, sF;
    Mat34 base, spin, world, tmp;
    s32 box[6];
    s32 n = level(self) - 1;

    if (D_003F736C >= self->tStart) {
        s32 full = self->tStart + 30;
        f32 k;

        if (self->first) {
            self->fxA = FUN_0018ac88();
            self->fxB = FUN_0018ac88();
            self->fxC = FUN_0018ac88();
            self->first = 0;
        }
        k = stat(self, D_003F89B8) * 0.75f;
        if (D_003F736C < full)
            k *= (f32)(D_003F736C - self->t0) / (f32)(full - self->t0);
        v3_set(&a0, 0.0f, 0.0f, 0.0f);
        v3_set(&b0, 0.0f, 0.0f, 0.0f);
        v3_set(&a1, 0.0f, 0.0f, 0.0f);
        v3_set(&b1, 0.0f, 0.0f, 0.0f);
        v3_set(&da, 0.0f, 0.0f, 0.0f);
        v3_set(&db, 0.0f, 0.0f, 0.0f);
        bone(0, &a0);
        bone(1, &b0);
        bone(4, &a1);
        bone(5, &b1);
        v3_sub(&s7, &a0, &a1);
        da = s7;
        v3_sub(&s7, &b0, &b1);
        db = s7;
        v3_norm(&s7, &da);
        v3_norm(&s7, &db);
        {
            f32 d = (f32)(n * 5 + 30);

            s9 = da;
            v3_mul(&s8, &s9, d);
            v3_add(&s7, &a0, &s8);
            self->tipA = s7;
            sA = db;
            v3_mul(&s8, &sA, d);
            v3_add(&s7, &b0, &s8);
            self->tipB = s7;
        }
        v3_set(&s7, 0.0f, 0.0f, 0.0f);
        s7.x = FUN_00142c98(vi(self->o, 0x18));
        s7.y = FUN_00142d50(vi(self->o, 0x18));
        s7.z = 0.0f;
        v3_set(&s8, 0.0f, 0.0f, 0.0f);
        v3_set(&s9, 0.0f, 0.0f, 0.0f);
        v3_set(&sB, 0.0f, 0.0f, 0.0f);
        v3_set(&sC, 0.0f, 0.0f, 1.0f);
        v3_norm(&sD, &s7);
        s9 = sD;
        v3_cross(&sE, &s9, &sC);
        v3_norm(&sD, &sE);
        s8 = sD;
        v3_cross(&sF, &s8, &s9);
        v3_norm(&sD, &sF);
        sB = sD;
        m34_clear(&base);
        v3_set(&base.x, s8.x, s8.y, s8.z);
        v3_set(&base.y, s9.x, s9.y, s9.z);
        v3_set(&base.z, sB.x, sB.y, sB.z);
        FUN_0017d850(self->model, self->model->f4A, &box[0], &box[1], &box[2], &box[3], &box[4], &box[5]);
        {
            f32 up = (f32)n;

            sE = s8;
            v3_mul(&sD, &sE, -self->size);
            v3_inc(&self->tipA, &sD);
            sE = s8;
            v3_mul(&sD, &sE, self->size);
            v3_inc(&self->tipB, &sD);
            sE = sC;
            v3_mul(&sD, &sE, up);
            v3_inc(&self->tipA, &sD);
            sE = sC;
            v3_mul(&sD, &sE, up);
            v3_inc(&self->tipB, &sD);
            FUN_0017e9c8(0x60);
            spin = FUN_00231af8(self, 0, BYREF_ARG(D_004D5838));
            m34_clear(&world);
            FUN_00141618(&world, &spin, &base);
            v3_set(&world.p, self->tipA.x, self->tipA.y, self->tipA.z);
            FUN_00142318(&world, k);
            sD = self->tipA;
            gs_send_registers(self->model, self->tex, 3, &sD, &world, 0, -1, 0, 0);
            tmp = FUN_00231af8(self, 1, BYREF_ARG(D_004D5838));
            spin = tmp;
            FUN_00141618(&world, &spin, &base);
            v3_set(&world.p, self->tipB.x, self->tipB.y, self->tipB.z);
            FUN_00142318(&world, k);
            sD = self->tipB;
            gs_send_registers(self->model, self->tex, 3, &sD, &world, 0, -1, 0, 0);
            if (!self->lightA.e.on)
                FUN_001731d0(&self->lightA.e);
            if (!self->lightB.e.on)
                FUN_001731d0(&self->lightB.e);
            v3_set(&sE, 0.0f, 0.0f, 36.0f);
            v3_add(&sD, &self->tipA, &sE);
            self->lightA.e.pos = sD;
            FUN_00173298(&self->lightA.e);
            v3_set(&sE, 0.0f, 0.0f, 36.0f);
            v3_add(&sD, &self->tipB, &sE);
            self->lightB.e.pos = sD;
            FUN_00173298(&self->lightB.e);
        }
        FUN_0017ea50();
        FUN_00172898();
    }
}
