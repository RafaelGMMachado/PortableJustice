/* FUN_00307788: nos instantes da tabela, lanca um objeto preso ao ator com direcao
 * sorteada e vira o ator para o alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Actor {
    VEnt *vt;
    char pad4[0x46C];
    void *target; /* 0x470 */
} Actor;
typedef struct Self {
    s32 end;      /* 0x00 */
    char pad4[8];
    void *owner;  /* 0x0C */
    s32 playing;  /* 0x10 */
    s32 step;     /* 0x14 */
} Self;
typedef struct Step { f32 time; char pad[0x18]; } Step;
typedef struct Table {
    char pad0[0x1C];
    s32 count;    /* 0x1C */
    Step step[1]; /* 0x20 */
} Table;
typedef struct Xform {
    char pad0[0x18];
    V3 lo;
    V3 hi;
} Xform;
/* handle do jogo: mais de 8 bytes para receber o primeiro slot da pilha */
typedef struct Handle {
    void *p;
    s32 pad[3];
} Handle;

extern s32 D_003F736C;
extern Table D_006CDC78;
extern u32 D_003F7278;
extern s32 FUN_001085f8(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern char D_003E9C78[];
extern char D_003E9E68[];
extern char D_003E9E78[];
extern char D_003E9E88[];

extern s32 FUN_00108860(void *, void *, s32, s32);
extern s32 FUN_00108660(f32, void *, s32);
extern void FUN_00189318(Xform *, Actor *, s32);
extern void *lump_get_entry(void *, void *, s32);
extern void *FUN_0017b380(s32);
extern void ActorProjectile_construct_0027c0a8(void *, Actor *, V3 *, s32, V3 *, void *, void *, s32, void *);
extern void *handle_target(void *);
extern void handle_set(void *, void *);
extern void list_free_all(void *);
extern s32 lib_fixunssfsi(f32);
extern void FUN_00305a18(Actor *, V3 *, s32);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vint(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline V3 *vpos(void *o) {
    return (V3 *)vcall(o, 1);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x) {
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_norm(V3 *out, V3 *v) {
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v2_rot(V3 *r, const V2 *v, f32 c, f32 s) { f32 nx = c * v->x - s * v->y; r->y = s * v->x + c * v->y; r->x = nx; }
static inline V3 *v3_norm_r(V3 *out, V3 *v) { v3_norm(out, v); return v; }
static inline void v2_norm(V2 *out, V2 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y);

    v->x *= s;
    v->y *= s;
    *out = *v;
}

static inline void launch(Actor *actor)
{
    Xform xf;
    V3 a;
    V3 b;
    V2 flat, flatn;
    V3 bn;
    void *s0;
    void *s1;
    s32 ang;
    V3 *pb;

    FUN_00189318(&xf, actor, 2);
    {
        Xform *x = &xf;

        if (!x) /* conversao de ponteiro do C++ com teste de nulo */
            x = 0;
        v3_set(&a, x->hi.x, x->hi.y, x->hi.z);
        v3_set(&b, x->lo.x, x->lo.y, x->lo.z);
    }
    s0 = lump_get_entry(D_003E9C78, D_003E9E68, 1);
    s1 = lump_get_entry(D_003E9C78, D_003E9E78, 1);
    flat.x = b.x;
    flat.y = b.y;
    v2_norm(&flatn, &flat);
    ang = (s32)(frand() * 4368.0f + -2184.0f);
    {
        f32 c = FUN_00142c98(ang);
        f32 s = FUN_00142d50(ang);

        v2_rot(&b, &flat, c, s);
    }
    b.z += frand() * 1.2f + -0.2f;
    pb = v3_norm_r(&bn, &b);
    {
        void *o = FUN_0017b380(0xD0);

        ActorProjectile_construct_0027c0a8(o, actor, &a, (s16)(vint(actor, 3) + ang), pb, s0, s1, 0x20, D_003E9E88);
    }
}

s32 GuardianAttackState_LauncherAttack_v4(Self *self, Actor *actor)
{
    s32 t;

    if (!(D_003F736C < self->end)) {
        return 0;
    }
    t = D_003F736C - (self->end - FUN_001085f8(self->owner));
    if (t == (s32)(D_006CDC78.step[0].time * 60.0f) || t == (s32)(D_006CDC78.step[1].time * 60.0f) ||
        t == (s32)(D_006CDC78.step[2].time * 60.0f) || t == (s32)(D_006CDC78.step[3].time * 60.0f) ||
        t == (s32)(D_006CDC78.step[4].time * 60.0f)) {
        launch(actor);
    }
    {
        Handle h;
        Handle *ph;

        h.p = 0;
        handle_set(&h, handle_target(&actor->target));
        ph = &h;
        {
            V3 *p = vpos(handle_target(ph));
            V3 *q = vpos(actor);
            V3 d;
            V3 dir;

            v3_set(&d, p->x - q->x, p->y - q->y, p->z - q->z);
            dir = d;
            if (!(dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f)) {
                V3 t;

                v3_norm(&t, &dir);
                FUN_00305a18(actor, &dir, 0);
            }
        }
        list_free_all(ph);
    }
    return 1;
}
