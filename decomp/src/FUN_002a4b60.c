/* Raio preso a um alvo: partículas em volta do alvo, traçado do feixe e som. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;
typedef struct Emitter { char p0[0x58]; } Emitter;

typedef struct Obj {
    char *vt;           /* 0x000 */
    s16 yaw;            /* 0x004 */
    char p6[0x17A];
    H target;           /* 0x180 */
    char p184[0x14];
    s32 done;           /* 0x198 */
    char p19c[0xC];
    s16 fade;           /* 0x1A8 */
    char p1aa[2];
    s32 snd;            /* 0x1AC */
    s32 t0;             /* 0x1B0 */
    s32 t1;             /* 0x1B4 */
    V3 from;            /* 0x1B8 */
} Obj;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFVI)(void *, s32);

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })
static inline void *vget(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define GET(h) ((char *)FUN_0025a298(h))

extern u32 D_003F7278;
extern V3 D_004D5838;
extern Emitter D_006CA800;
extern Emitter D_006CA858;

extern void *handle_target(H *);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(Emitter *, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00188c88(void *);
extern s32 FUN_0018e238(s32);
extern s32 FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
extern void FUN_0018e058(s32, V3 *, V3 *, f32);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline void v3mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3crossp(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

static inline s32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }
static inline f32 srnd(void) { return frnd() * 2.0f - 1.0f; }

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline f32 lerp(f32 a, f32 b, f32 t) { return t * (b - a) + a; }

void FUN_002a4b60(Obj *self)
{
    V3 pos;
    V3 to;
    V3 e;
    V3 rnd;
    V3 up;
    V3 side;
    V3 tmp;
    V3 a;
    V3 t;
    V3 neg;
    V3 r;

    if (self->target.p) {
        f32 ft;
        f32 fu;
        f32 z;
        f32 step;
        f32 one;
        H *h;
        V3 *from;
        s32 i;

        self->t0++;
        self->t1++;
        ft = self->t0 / 90.0f;
        fu = self->t1 / 12.0f;
        if (ft > 1.0f) {
            self->t0 = 0;
            self->done = 1;
            self->t1 = 0;
        } else {
            s32 alpha = 0;

            if (self->fade == 1)
                alpha = lerp(255.0f, 0.0f, ft);
            else if (self->fade == 2)
                alpha = lerp(0.0f, 255.0f, ft);
            VCALL1(PFVI, vget(GET(&self->target), 0x138), 0x58, alpha << 24);
        }
        h = &self->target;
        pos = *POS(GET(h));
        {
            V3 *p = POS(GET(h));

            z = p->z + vflt(GET(h), 0x38) + 10.0f;
        }
        step = z / 30.0f;
        for (i = 0; i < 50; i++) {
            pos.z = z;
            z -= step;
            v3set(&rnd, srnd(), srnd(), srnd());
            {
                V3 *p = &rnd;

                v3mul(p, invsqrt(rnd.x * rnd.x + rnd.y * rnd.y + rnd.z * rnd.z));
                e = *p;
            }
            v3scale(&to, &e, 4.0f);
            v3addto(&pos, &to);
            v3sub(&to, POS(GET(h)), &pos);
            v3mul(&to, invsqrt(to.x * to.x + to.y * to.y + to.z * to.z));
            e = to;
            v3mul(&to, 4.0f);
            {
                V3 *p = &to;

                particle_add(&D_006CA800, &pos, p, 0.0f);
            }
        }
        one = 1.0f;
        if (fu > one)
            self->t1 = 0;
        from = &self->from;
        self->from = *POS(self);
        self->from.z += vflt(self, 0x38) * 0.46f;
        to = *POS(GET(h));
        {
            f32 k = vflt(GET(h), 0x38) * ft + 0.2f;

            e.x = to.x - from->x;
            e.y = to.y - from->y;
            to.z += k;
            e.z = to.z - from->z;
            {
                /* up = (0, 0, 1): os zeros entram como inteiro, e o produto vetorial os relê */
                s32 *u = (s32 *)&up;

                up.z = one;
                u[0] = 0;
                u[1] = 0;
            }
        }
        v3set(&side, 0.0f, 0.0f, 0.0f);
        v3crossp(&tmp, &e, &up);
        side = tmp;
        v3mul(&side, invsqrt(side.x * side.x + side.y * side.y + side.z * side.z));
        tmp = side;
        v3mul(&side, 25.0f);
        v3set(&neg, -side.x, -side.y, -side.z);
        v3sub(&t, &neg, &side);
        v3scale(&a, &t, fu);
        v3add(&tmp, &side, &a);
        v3addto(&e, &tmp);
        tmp = e;
        v3mul(&tmp, invsqrt(tmp.x * tmp.x + tmp.y * tmp.y + tmp.z * tmp.z));
        a = tmp;
        v3set(&t, self->from.x + e.x, from->y + e.y, from->z + e.z);
        v3scale(&r, &tmp, vflt(GET(h), 0x28));
        v3add(&a, &t, &r);
        to = a;
        {
            f32 c = FUN_00142c98(self->yaw);
            f32 s = FUN_00142d50(self->yaw);

            v3set(&t, c, s, 0.0f);
            v3set(&a, t.x * 10.0f, t.y * 10.0f, t.z);
            self->from.x += a.x;
            from->y += a.y;
            from->z += a.z;
        }
        if (!FUN_0018e238(self->snd))
            self->snd = FUN_0018de00(3, 0x3E8, 0.2f, 2, 0x96, 0x32, 0xC8, 8);
        for (i = 0; i < 10; i++) {
            v3add(&neg, &e, &tmp);
            v3scale(&t, &neg, FUN_00188c88(self));
            v3set(&a, self->from.x + t.x, from->y + t.y, from->z + t.z);
            {
                V3 *p = &a;

                particle_add(&D_006CA858, p, &D_004D5838, 0.0f);
            }
        }
        a = self->from;
        {
            V3 *p = &a;
            V3 *q = &to;

            FUN_0018e058(self->snd, p, q, 0.2f);
        }
    } else {
        self->t1 = 0;
        self->done = 1;
        self->t0 = 0;
    }
}
