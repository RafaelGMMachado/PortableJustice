/* FUN_0022e338 (SpellCage): estado 1: no fim da espera, calcula os quatro cantos da jaula em volta do alvo e cria as
   quatro paredes. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[6];           /* 0x0A8 */
    u16 fAE;                /* 0x0AE */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x450];
    Comp *f830;             /* 0x830 */
} Actor;

typedef struct Node { struct Node *next; s32 f4, f8; Actor *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct S32Ref { s32 v; } S32Ref;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFV)(void *);
typedef void (*PFVF)(void *, f32);

/* maquina de estados (FUN_001f5e48) */
typedef struct State {
    u8 cur;                 /* 0x00 */
    char p01[7];
    s32 start;              /* 0x08 */
    s32 len;                /* 0x0C */
    char *name;             /* 0x10 */
    char *vt;               /* 0x14 */
} State;

typedef struct SpellCage {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 f1C;                /* 0x1C */
    s32 f20;                /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    Handle target;          /* 0x30 */
    V3 pos;                 /* 0x34 */
    State st;               /* 0x40 */
    s32 end;                /* 0x58 */
    s32 f5C;                /* 0x5C */
    s8 f60;                 /* 0x60 */
    Handle wall[5];         /* 0x64 */
} SpellCage;

typedef SpellCage Self;

extern char D_003D8ED0[];
extern char D_003D8EB0[];
extern char D_003DE270[];
extern char D_003DE390[];
extern char D_003DE3A8[];
extern char D_003F8E00[];
extern s32 FUN_001f5ef0(State *, s32, char *, s32);
extern f64 lib_fptodp(f32);  /* fptodp */
extern void FUN_0022e290(Self *, s32, V3 *);
extern void *BarrierWall_construct(void *, Actor *, V3 *, s32, f32, f32, s32, f32, s32, s32);

extern S32Ref D_003F7F60;
extern S32Ref D_003F736C;
extern s32 D_003A9DE8[];
extern void *FUN_0017b380(s32);
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void *, f32);
extern void debug_print(s32, char *, ...);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s16 FUN_00142d70(f32, f32);
extern s32 lib_fixunssfsi(f32);
extern f32 sqrtf(f32);  /* FUN_0036e610 */

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

/* raiz inversa aproximada pelos bits do float */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

/* nivel da magia: o global de teste vale so de 1 a 5 */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.v >= 1 && D_003F7F60.v <= 5)
        return D_003F7F60.v;
    return l;
}

/* valor do poder no nivel atual */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

static inline s32 st_done(State *s) { return s->len < D_003F736C.v - s->start; }

/* normaliza e devolve uma copia */
static inline void v3_unit(V3 *out, V3 *v)
{
    v3_scale(v, rsqrt(v3_dot(v, v)));
    *out = *v;
}

/* diferenca so no plano */
static inline void v3_flat(V3 *r, V3 *a, V3 *b)
{
    f32 y = a->y - b->y;
    f32 x = a->x - b->x;

    v3_set(r, x, y, 0.0f);
}

static inline f32 len2(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y); }

void FUN_0022e338(Self *self)
{
    V3 size;
    V3 d;
    V3 side;
    V3 pos;
    V3 r;
    V3 t;
    V3 u;
    V3 corner[4];
    V3 b;
    V3 c;
    V3 e;
    V3 f0;
    V3 f1;
    V3 f2;
    f32 k;
    char *fmt;
    u16 time;
    f32 dmg;
    s16 yaw;
    s16 yaw2;

    v3_zero(&size);
    FUN_0022e290(self, level(self), &size);
    time = (u16)(s32)stat(self, D_003D8ED0) * 60;
    dmg = stat(self, D_003D8EB0);
    {
        V3 *q = o_pos(self->o);

        v3_flat(&d, &self->pos, q);
    }
    v3_unit(&side, &d);
    yaw = FUN_00142d70(d.y, d.x);
    v3_set(&side, FUN_00142d50(yaw), -FUN_00142c98(yaw), 0.0f);
    v3_unit(&pos, &side);
    yaw2 = FUN_00142d70(side.y, side.x);
    fmt = D_003DE270;
    debug_print(0x800000, fmt, D_003F736C.v, yaw, yaw2, lib_fptodp(d.x), lib_fptodp(d.y),
                 lib_fptodp(side.x), lib_fptodp(side.y));
    pos = self->pos;
    k = size.x * -0.5f;
    u = d;
    v3_mul(&t, &u, k);
    v3_add(&r, &pos, &t);
    pos = r;
    if (st_done(&self->st)) {
        V3 *p = corner;
        s32 i = 3;
        Actor *o;

        do {
            v3_zero(p);
            p++;
            i--;
        } while (i != -1);

        v3_mul(&c, &side, 0.5f);
        v3_mul(&b, &c, size.y);
        v3_sub(&t, &self->pos, &b);
        v3_mul(&f0, &d, 0.5f);
        v3_mul(&e, &f0, size.x);
        v3_sub(&r, &t, &e);
        corner[0] = r;

        v3_mul(&c, &side, 0.5f);
        v3_mul(&b, &c, size.y);
        v3_add(&t, &self->pos, &b);
        v3_mul(&f1, &d, 0.5f);
        v3_mul(&e, &f1, size.x);
        v3_sub(&r, &t, &e);
        corner[1] = r;

        v3_mul(&c, &side, 0.5f);
        v3_mul(&b, &c, size.y);
        v3_add(&t, &self->pos, &b);
        v3_mul(&f2, &d, 0.5f);
        v3_mul(&e, &f2, size.x);
        v3_add(&r, &t, &e);
        corner[2] = r;

        v3_mul(&c, &side, 0.5f);
        v3_mul(&b, &c, size.y);
        v3_sub(&t, &self->pos, &b);
        v3_mul(&f0, &d, 0.5f);
        v3_mul(&e, &f0, size.x);
        v3_add(&r, &t, &e);
        corner[3] = r;

        o = self->o;
        v3_sub(&r, &corner[3], &corner[0]);
        v3_mul(&b, &r, 0.5f);
        v3_add(&t, &corner[0], &b);
        pos = t;
        BarrierWall_construct(FUN_0017b380(0x88), o, &pos, FUN_00142d70(r.y, r.x), len2(&r), size.z, time, dmg, 0, 0);

        v3_sub(&t, &corner[1], &corner[0]);
        r = t;
        v3_mul(&b, &r, 0.5f);
        v3_add(&t, &corner[0], &b);
        pos = t;
        BarrierWall_construct(FUN_0017b380(0x88), o, &pos, FUN_00142d70(r.y, r.x), len2(&r), size.z, time, dmg, 0, 0);

        v3_sub(&t, &corner[3], &corner[2]);
        r = t;
        v3_mul(&b, &r, 0.5f);
        v3_add(&t, &corner[2], &b);
        pos = t;
        BarrierWall_construct(FUN_0017b380(0x88), o, &pos, FUN_00142d70(r.y, r.x), len2(&r), size.z, time, dmg, 0, 0);

        v3_sub(&t, &corner[2], &corner[1]);
        r = t;
        v3_mul(&b, &r, 0.5f);
        v3_add(&t, &corner[1], &b);
        pos = t;
        BarrierWall_construct(FUN_0017b380(0x88), o, &pos, FUN_00142d70(r.y, r.x), len2(&r), size.z, time, dmg, 0, 0);

        FUN_001f4ba0(self->o, D_003DE390, D_003DE3A8, 1, 0x802, 0, 0.2f);
        FUN_001f5ef0(&self->st, 2, D_003F8E00, 0);
    }
}
