/* FUN_00213088 (irmã de FUN_00211758): posiciona os rastros de partículas do raio no ator: na mão, na ponta e no alvo, conforme o
 * estado (carregando, disparando, acertando). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat { V3 x, y, z, p; } Mat;
typedef struct Part { V3 pos; V3 vel; } Part;

/* Emissor de partículas. */
typedef struct Emit {
    s32 n;              /* 0x00 */
    char p4[0x10];
    Part *parts;        /* 0x14 */
    V3 target;          /* 0x18 */
    char p24[0x5C];
} Emit;

typedef struct Fx {
    char p0[0x10];
    void *o;            /* 0x010 */
    char p14[0x1C];
    s32 state;          /* 0x030 */
    s32 t;              /* 0x034 */
    s32 dur;            /* 0x038 */
    char p3C[0x24];
    Emit *hand;         /* 0x060 */
    Emit beam;          /* 0x064 */
    Emit tip;           /* 0x0E4 */
    Emit end;           /* 0x164 */
    void *tgt;          /* 0x1E4 */
} Fx;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
/* Chamadas virtuais (vtable do g++ 2.95: s16 d, s16 i, funcao) */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 o_tall(void *o) { VE *e = VENT(o, 0x38); return ((PFF)e->f)((char *)o + e->d); }
static inline f32 o_scale(void *o) { VE *e = VENT(o, 0x78); return ((PFF)e->f)((char *)o + e->d); }

extern s32 D_003F786C;
extern s32 D_003FB1C4;

extern void FUN_00189318(Mat *, void *, s32);
extern void FUN_00197358(Emit *, Mat *, f32);
extern void FUN_00199b30(Emit *, s32, s32, f32);
extern void *handle_target(void *);
extern s32 lib_fixunssfsi(f32);
extern void *lib_memset(void *, s32, u32);

static inline void *h_get(void **h) { return handle_target(h); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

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

static inline void mat_pos(V3 *out, Mat *m) { v3_set(out, m->p.x, m->p.y, m->p.z); }
static inline void mat_zero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }
#define step(e, m) FUN_00197358(e, m, 1.0f / 60.0f)
static inline void draw(Emit *e) { FUN_00199b30(e, D_003FB1C4, 1, -1.0f); }

typedef union V3S { V3 v; s32 pad[4]; } V3S;

void SpellLassoSpin_v5(Fx *self)
{
    Mat hand;
    Mat tip;
    Mat root;
    V3 tipPos;
    V3 rootPos;
    V3 p;
    union { V3S v[2]; Part part; } u; /* a partícula copiada divide o espaço com dois vetores */
    V3 te;
    V3 tf;
    V3 fwd;
    V3 t110;
    V3 t120;
    Mat m;
    s32 showTip, showBeam, showEnd, showHand;

    showEnd = 0;
    FUN_00189318(&hand, self->o, 17);
    FUN_00189318(&tip, self->o, 1);
    FUN_00189318(&root, self->o, 0);
    mat_pos(&tipPos, &tip);
    mat_pos(&rootPos, &root);
    if (self->state == 0) {
        showBeam = 0;
        if (self->t >= (s32)(self->dur / 3.0f))
            showBeam = 1;
        showTip = 0;
        if (self->t >= (s32)(self->dur / 5.5f))
            showTip = 1;
        showHand = 1;
    } else {
        showTip = self->state == 1;
        showBeam = 1;
        showHand = 1;
        showEnd = 1;
        if (self->state == 2) {
            showHand = 0;
            if (!self->tgt)
                showHand = showEnd; /* vale 1; com a constante o registrador muda */
        }
    }
    if (showHand) {
        if (!D_003F786C) {
            if (self->state == 0 && self->t < (s32)(self->dur / 5.5f))
                step(self->hand, &hand);
            else
                step(self->hand, &root);
        }
        draw(self->hand);
    }
    if (showBeam) {
        if (self->state == 1 || self->state == 2) {
            void **h = &self->tgt;

            if (*h) {
                f32 tall = o_tall(h_get(h));
                f32 k = o_scale(h_get(h));
                V3 *q;

                tall = tall * 0.5f * k;
                q = o_pos(h_get(h));
                v3_set(&u.v[0].v, 0.0f, 0.0f, tall);
                v3_add3(&p, q, &u.v[0].v);
                v3_sub3(&u.v[1].v, &rootPos, &p);
                v3_norm(&u.v[0].v, &u.v[1].v);
                tf = u.v[0].v;
                v3_mul(&te, &tf, *(f32 *)&self->end.p24[0x38]);
                v3_add3(&u.v[1].v, &p, &te);
                self->beam.target = u.v[1].v;
            }
        }
        if (!D_003F786C) {
            if (self->state == 2)
                step(&self->beam, &root);
            else
                step(&self->beam, &tip);
        }
        draw(&self->beam);
    }
    if (showTip) {
        Emit *e = &self->tip;

        e->target = rootPos;
        if (!D_003F786C)
            step(e, &tip);
        draw(e);
    }
    if (showEnd) {
        s32 i = self->beam.n - 1;

        u.part = self->beam.parts[i];
        p = u.part.pos;
        v3_set(&u.v[0].v, 0.0f, 0.0f, 0.0f);
        v3_set(&u.v[1].v, 0.0f, 0.0f, 0.0f);
        v3_set(&fwd, 0.0f, 0.0f, 0.0f);
        v3_sub3(&t120, &tipPos, &p);
        v3_norm(&t110, &t120);
        fwd = t110;
        v3_set(&t110, 0.0f, 0.0f, -1.0f);
        u.v[0].v = t110;
        v3_cross(&t110, &fwd, &u.v[0].v);
        u.v[1].v = t110;
        v3_norm(&t110, &u.v[1].v);
        v3_cross(&t110, &u.v[1].v, &fwd);
        u.v[0].v = t110;
        v3_norm(&t110, &u.v[0].v);
        mat_zero(&m);
        v3_set(&m.y, -u.v[0].v.x, -u.v[0].v.y, -u.v[0].v.z);
        v3_set(&m.z, -u.v[1].v.x, -u.v[1].v.y, -u.v[1].v.z);
        v3_set(&m.x, fwd.x, fwd.y, fwd.z);
        v3_set(&m.p, p.x, p.y, p.z);
        if (!D_003F786C)
            step(&self->end, &m);
        draw(&self->end);
    }
}
