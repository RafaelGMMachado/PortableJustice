/* Efeito do ator: rajada de 25 partículas em direções aleatórias e rastros ao longo dos ossos. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[9]; V3 pos; } Mat34;
struct VE { s16 d; s16 i; void *f; };

typedef struct Actor { char *vt; char pad4[0x138]; char model[4]; /* 0x13C */ } Actor;

typedef struct Self {
    char pad0[0xC];
    Actor *actor;       /* 0x0C */
    s32 tri[2][6][3];   /* 0x10 */
    s32 link[8][2];     /* 0xA0 */
} Self;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = (struct VE *)(*(char **)o_ + (off)); ((T)e_->f)(o_ + e_->d); })

extern u32 D_003F7278;
extern s32 D_003F9AB0;
extern char D_004D4B28[];
extern char D_004D4B80[];
extern V3 D_004D5838;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00259510(void *, void *);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, BYREF(V3), f32);
extern void FUN_00180f88(void *, void *, V3 *, void *, s32, V3 *, f32 *, void *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline void v3_inc(V3 *r, V3 *b) { r->x += b->x; r->y += b->y; r->z += b->z; }

static inline s32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }
static inline f32 srnd(void) { return frnd() * 2.0f - 1.0f; }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    V3 *p = v;
    v3_scale(p, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    *out = *p;
}

static inline f32 height(Actor *a) { return VCALL(PFF, a, 0x38); }
static inline f32 scale(Actor *a) { return VCALL(PFF, a, 0x78); }

static inline void bone_pos(Self *self, s32 bone, V3 *out)
{
    void *skel = VCALL(PFP, VCALL(PFP, self->actor, 0x138), 0x10);
    Actor *a = self->actor;
    void *model = a->model;
    void *anim = VCALL(PFP, a, 0x18);
    V3 *o = out;

    FUN_00180f88(skel, model, &D_004D5838, anim, bone, o, 0, 0, scale(self->actor));
}

s32 EffectHyperCube_v2(Self *self)
{
    Mat34 m;
    V3 pos;
    V3 a;
    V3 b;
    V3 c;
    V3 d;
    V3 e;
    V3 t1;
    V3 g;
    V3 t2;
    V3 t3;
    f32 speed;
    f32 dist;
    s32 n;

    lib_memset(&m, 0, 0x30);
    speed = 20.0f;
    dist = 3.0f;
    FUN_00259510(self->actor, &m);
    v3_set(&pos, m.pos.x, m.pos.y, 0.0f);
    pos.z = m.pos.z + height(self->actor) * 0.5f;
    if (D_003F9AB0) {
        speed = 14.0f;
        dist = 2.1f;
    }
    for (n = 0; n < 25; n++) {
        v3_set(&d, srnd(), srnd(), srnd());
        v3_norm(&c, &d);
        v3_mul(&b, &c, speed);
        v3_mul(&a, &b, scale(self->actor));
        v3_mul(&e, &a, dist);
        { f32 s = scale(self->actor); v3_set(&b, pos.x + e.x * s, pos.y + e.y * s, pos.z + e.z * s); }
        v3_neg(&c, &a);
        particle_add(D_004D4B80, &b, BYREF_ARG(c), 0.0f);
    }
    {
        s32 i;
        for (i = 0; i < 8; i++) {
            s32 ba;
            s32 bb;
            f32 t;

            v3_set(&a, 0.0f, 0.0f, 0.0f);
            v3_set(&b, 0.0f, 0.0f, 0.0f);
            ba = self->link[i][0];
            bb = self->link[i][1];
            bone_pos(self, ba, &a);
            bone_pos(self, bb, &b);
            v3_inc(&a, &pos);
            v3_inc(&b, &pos);
            a.z -= height(self->actor) * 0.5f;
            b.z -= height(self->actor) * 0.5f;
            v3_sub(&c, &a, &b);
            t = 0.0f;
            do {
                v3_mul(&t1, &c, t);
                v3_sub(&d, &a, &t1);
                particle_add(D_004D4B28, &d, BYREF_ARG(D_004D5838), 0.0f);
                t += 0.1f;
            } while (t < 1.0f);
        }
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            s32 i;

            for (i = 0; i < 6; i++) {
                s32 ba;
                s32 bb;
                s32 bc;
                f32 t;
                f32 u;

                v3_set(&a, 0.0f, 0.0f, 0.0f);
                v3_set(&b, 0.0f, 0.0f, 0.0f);
                v3_set(&c, 0.0f, 0.0f, 0.0f);
                ba = self->tri[j][i][0];
                bb = self->tri[j][i][1];
                bc = self->tri[j][i][2];
                bone_pos(self, ba, &a);
                bone_pos(self, bb, &b);
                bone_pos(self, bc, &c);
                v3_inc(&a, &pos);
                v3_inc(&b, &pos);
                v3_inc(&c, &pos);
                a.z -= height(self->actor) * 0.5f;
                b.z -= height(self->actor) * 0.5f;
                c.z -= height(self->actor) * 0.5f;
                v3_sub(&d, &a, &b);
                t = 0.0f;
                do {
                    v3_mul(&t2, &d, t);
                    v3_sub(&g, &a, &t2);
                    particle_add(D_004D4B28, &g, BYREF_ARG(D_004D5838), 0.0f);
                    t += 0.1f;
                } while (t < 1.0f);
                v3_sub(&g, &a, &c);
                d = g;
                u = 0.0f;
                do {
                    v3_mul(&t3, &d, u);
                    v3_sub(&g, &a, &t3);
                    particle_add(D_004D4B28, &g, BYREF_ARG(D_004D5838), 0.0f);
                    u += 0.1f;
                } while (u < 1.0f);
            }
        }
    }
    return 1;
}
