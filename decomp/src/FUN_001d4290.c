#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define VC2(T, o, off, A, a, B, b) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A, B))e_->f)(o_ + e_->d, a, b); })

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

extern s32 lib_fixunssfsi(f32);
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}
static inline void v3_norm(V3 *v)
{
    f32 k = rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= k;
    v->y *= k;
    v->z *= k;
}
#define POS(o) VC(V3 *, o, 0x8)

typedef struct Part { char p0[0xC]; char *vt; } Part;
typedef struct Clip { char p0[0x14]; f32 len; } Clip;
typedef struct Clips {
    char p0[0x17C]; Clip *f17C;
    char p180[0xB4]; void *f234; s32 p238; void *f23C;
    char p240[0x64]; void *f2A4; s32 p2A8; void *f2AC;
    char p2B0[0x1C]; void *f2CC; s32 p2D0; void *f2D4;
} Clips;
typedef struct Blend { void *clip; Clip *from; f32 wa; s32 fC; f32 wb; s32 f14; s32 f18; s16 f1C; } Blend;
typedef struct Cape { char p0[0x390]; V3 f390; } Cape;
typedef struct Hero {
    char *vt;
    char p4[0xA8]; s8 fAC;
    char pAD[0x83]; Blend f130;
    char p150[0x110]; Clips *f260;
    char p264[0x104]; s32 f368;
    char p36C[0x9B]; u8 f407;
    char p408[0x94]; Cape *f49C;
    char p4A0[0x28C]; Part *part[19];
    f32 f778;
    char p77C[8]; s32 f784;
    s32 p788; s32 f78C;
    char p790[0x98]; f32 f828;
} Hero;
typedef struct Glide { Hero *h; char p4[0xC]; s16 ang; s16 vel; f32 dist; } Glide;
typedef struct In { char p0[0x18]; f32 x, y; } In;
typedef struct Res { char p0[0x2C]; char *name; } Res;

extern char D_003D8120[];
extern s32 D_003F736C;
extern s32 D_003F7368;

extern float sqrtf(float);
extern float fabsf(float);
extern s32 FUN_001ca4f0(void *);
extern void *handle_target(void *);
extern s32 lib_strcasecmp(char *, char *);
extern s32 FUN_001c8be8(void *, f32);
extern s32 FUN_001c5478(void *, s32, In *, V3 *);
extern s16 FUN_00142d70(f32, f32);
extern void FUN_001cba28(void *, f32, f32);
extern void FUN_001cb380(void *);
extern void FUN_001ca4e8(void *, s32);
extern void FUN_001cd560(void *);
extern f32 FUN_001b59c8(s32, void *);
extern f32 FUN_001c5390(s32);
extern void FUN_001d4b08(Glide *, In *, f32, f32);

static inline f32 absf(f32 x) { return fabsf(x); }
static inline f32 absa(f32 x)
{
#ifdef __mips__
    f32 r;

    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
#else
    return fabsf(x);
#endif
}
static inline f32 weight(f32 a, f32 l) { f32 w = l * fabsf(a) * 0.002f; if (1.0f < w) w = 1.0f; return w; }
static inline f32 cap(f32 w) { if (1.0f < w) w = 1.0f; return w; }
static inline f32 fmin1(f32 a, f32 b) { return b < a ? b : a; }
static inline s32 absi(s32 x) { return x < 0 ? -x : x; }
static inline f32 in_len(In *in) { return sqrtf(in->x * in->x + in->y * in->y); }
static inline s32 in_ang(In *in) { return FUN_00142d70(in->x, in->y); }
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

void PlayerStateFlying_v3(Glide *self, In *in)
{
    V3 a;
    s32 p0;
    V3 b;
    s32 p1;
    V3 c;
    s32 p2;
    V3 d3;
    s32 p3;

    if (FUN_001ca4f0(self->h) == 2) {
        s32 r;

        if (lib_strcasecmp(((Res *)handle_target(VC(void *, VC(void *, self->h, 0x128), 0x18)))->name, D_003D8120) == 0) {
            f32 k = 36.0f / (f32)(s32)(self->h->f260->f17C->len * 60.0f);

            VC1(void, VC(void *, self->h, 0x128), 0x70, V3 *, ({
                V3 *q = &b;
                char *o = VC(char *, self->h, 0x128);
                VE *e = VENT(o, 0x68);
                ((void (*)(V3 *, void *))e->f)(q, o + e->d);
                v3_set(&c, 0.0f, 0.0f, k);
                v3_add(&a, &b, &c);
                &a;
            }));
        }
        r = FUN_001c8be8(self->h, 1.0f);
        FUN_001c5478(self->h, 5, in, 0);
        if (r & 0x10) {
            self->dist = 0.0f;
            self->ang = in_ang(in);
            self->vel = 0;
            FUN_001cba28(self->h, in_len(in), 0.0f);
        }
        if (r & 0x20)
            FUN_001ca4e8(self->h, 0);
    } else if (FUN_001ca4f0(self->h) == 5) {
        s32 r = FUN_001c8be8(self->h, 1.0f);

        FUN_001c5478(self->h, 5, in, 0);
        if (r & 0x10) {
            self->dist = 0.0f;
            self->ang = in_ang(in);
            self->vel = 0;
            FUN_001cb380(self->h);
        }
        if (r & 0x20)
            FUN_001ca4e8(self->h, 0);
    } else {
        f32 dz = POS(self->h)->z - self->h->f778;
        f32 tilt, k, v, len, dist;
        s16 d, vel;
        Hero *h;

        if (self->h->f407 & 1) {
            if ((D_003F736C ^ 1) & 1)
                FUN_001cd560(self->h);
            VC1(void, self->h, 0x10, V3 *, ({
                V3 *p = POS(self->h);
                v3_set(&b, 0.0f, 0.0f, dz * 0.025f);
                v3_sub(&a, p, &b);
                &a;
            }));
        } else if (D_003F736C & 1) {
            V3 *p = POS(self->h);
            f32 z = p->z - FUN_001b59c8(D_003F7368, self->h);

            if (z < VC(f32, self->h, 0x38) * 0.5f) {
                Hero *o = self->h;
                Part *c2 = o->part[o->f784];
                VE *e = (VE *)(c2->vt + 0x28);

                if (((s32 (*)(void *, s32))e->f)((char *)c2 + e->d, 10) != 0)
                    o->f78C = 10;
                return;
            }
        }
        tilt = dz * 0.018867923f;
        k = FUN_001c5390(self->h->f368);
        len = in_len(in);
        v = k * len;
        if (k < v)
            v = k;
        if (v > 0.001f)
            tilt = v * 0.75f;
        d = in_ang(in) - self->ang;
        vel = self->vel;
        d = (f32)d * 0.03f;
        d = (f32)vel + ((f32)d - (f32)vel) * 0.5f;
        self->vel = d;
        self->ang += d;
        h = self->h;
        if (h->f828 > 0.5f && absi(d) > 10) {
            Blend *bl = &h->f130;
            f32 w;
            void *clip;

            if (bl->from) {
                *(s32 *)&bl->from->len = 0;
                bl->from = 0;
            }
            w = len * absa((f32)d) * 0.002f;
            if (1.0f < w)
                w = 1.0f;
            bl->wa = 1.0f - w;
            bl->wb = w;
            bl->f1C = 0x205;
            bl->f18 = 0;
            self->h->fAC = 5;
            if (d < 0) {
                if (FUN_001ca4f0(self->h) == 1)
                    clip = self->h->f260->f2A4;
                else if (FUN_001ca4f0(self->h) == 4)
                    clip = self->h->f260->f2CC;
                else
                    clip = self->h->f260->f23C;
            } else {
                if (FUN_001ca4f0(self->h) == 1)
                    clip = self->h->f260->f2AC;
                else if (FUN_001ca4f0(self->h) == 4)
                    clip = self->h->f260->f2D4;
                else
                    clip = self->h->f260->f234;
            }
            h->f130.clip = clip;
        }
        if (self->h->f49C) {
            v3_set(&a, 0.0f, tilt * 0.7f, tilt * 0.2f);
            self->h->f49C->f390 = a;
        }
        a = *POS(self->h);
        FUN_001c5478(self->h, 0, in, 0);
        b = *POS(self->h);
        v3_sub(&d3, &b, &a);
        dist = v3_len(&d3);
        self->dist = dist;
        FUN_001d4b08(self, in, len, dist);
    }
}
