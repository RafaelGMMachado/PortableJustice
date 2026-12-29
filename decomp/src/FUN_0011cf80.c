#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct H { void *p; } H;
struct VE { s16 d; s16 i; void *f; };

typedef struct Obj {
    s32 f0;             /* 0x00 */
    H h;                /* 0x04, handle do dono */
    char *vt;           /* 0x08 */
    char padC[0x20];
    s32 f2C;            /* 0x2C */
    s32 f30;            /* 0x30 */
    s32 f34;            /* 0x34 */
    s32 f38;            /* 0x38 */
    s32 f3C;            /* 0x3C */
    s32 f40;            /* 0x40 */
    s32 f44;            /* 0x44 */
    s32 f48;            /* 0x48 */
    s32 f4C;            /* 0x4C */
    s32 f50;            /* 0x50 */
    s32 f54;            /* 0x54 */
    s32 f58;            /* 0x58 */
    char pad5C[8];
    s32 f64;            /* 0x64 */
    s32 f68;            /* 0x68 */
} Obj;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = (struct VE *)(*(char **)o_ + (off)); ((T)e_->f)(o_ + e_->d); })

extern u32 D_003F7278;
extern s32 D_003F736C;
extern char D_004D4340[];
extern V3 D_004D5838;

extern void *handle_target(H *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_0012bbc0(f32, void *);
extern s32 FUN_00180d48(void *);
extern void lib_memset(void *, s32, s32);
extern void FUN_00259510(void *, void *);
extern void FUN_00180f88(void *, void *, V3 *, s32, s32, V3 *, f32 *, void *, f32);
extern void FUN_00142640(V3 *, Mat34 *, V3 *);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, BYREF(V3), f32);
extern s32 FUN_001819b8(void);
extern s32 FUN_001819c0(void);
extern void FUN_0011ba58(void *, s32);

static inline void *hget(H *h)
{
    return handle_target(h);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, const V3 *a, f32 k)
{
    r->x = a->x * k;
    r->y = a->y * k;
    r->z = a->z * k;
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 rndf(void)
{
    return (f32) (s32) rnd() * 0.000015258789f;
}

static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;
    s32 k;

    u.f = v;
    k = lib_fixunssfsi((f32) u.i * -0.5f + 1.5973587e9f);
    u.i = k;
    return u.f;
}

static inline s32 lerp(s32 a, s32 b, f32 t)
{
    return (s32) ((f32) a + (f32) (b - a) * t);
}

static inline f32 fmin1(f32 t)
{
    if (t > 1.0f)
        t = 1.0f;
    return t;
}

s32 EffectFrozen_v2(Obj *self)
{
    if (self->f68 == 0) {
        if (D_003F736C % 6 == 0) {
            if (--self->f64 < 0) {
                if (self != 0) {
                    struct VE *e = (struct VE *) (self->vt + 0xA8);
                    ((void (*)(void *, s32)) e->f)((char *) self + e->d, 3);
                }
                return 0;
            }
        }
    } else {
        s32 len = 15;
        s32 count;

        if (self->f2C == self->f34 - 30) {
            {
                char *o = (char *) VCALL(PFP, VCALL(PFP, hget(&self->h), 0x120), 0x38);
                struct VE *e = (struct VE *) (*(char **) o + 0x30);
                char *t = o + e->d;
                ((void (*)(void *, void *, s32)) e->f)(t, hget(&self->h), 8);
            }
            {
                char *o = (char *) VCALL(PFP, hget(&self->h), 0x130);
                struct VE *e = (struct VE *) (*(char **) o + 0x18);
                char *t = o + e->d;
                ((void (*)(void *, u8)) e->f)(t, VCALL(PFI, VCALL(PFP, hget(&self->h), 0x130), 0x20) | 1);
            }
            FUN_0012bbc0(1.5f, hget(&self->h));
        }
        if (self->f2C > len) {
            f32 t = fmin1((f32) self->f30 / (f32) len);

            self->f30++;
            self->f48 = lerp(self->f38, 60, t);
            self->f4C = lerp(self->f3C, 90, t);
            self->f50 = lerp(self->f40, 255, t);
            self->f54 = lerp(self->f44, 72, t);
        } else {
            f32 t = fmin1((f32) (len - self->f2C) / (f32) len);

            self->f48 = lerp(60, self->f38, t);
            self->f4C = lerp(90, self->f3C, t);
            self->f50 = lerp(255, self->f40, t);
            self->f54 = lerp(72, self->f44, t);
        }
        count = FUN_00180d48(VCALL(PFP, VCALL(PFP, hget(&self->h), 0x138), 0x10));
        if (count > 0 && !(actor_get_flags(hget(&self->h)) & 0x200000)) {
            Mat34 m;
            V3 pos;
            V3 tmp;
            V3 dir;
            f32 outY;
            s32 i;

            lib_memset(&m, 0, 0x30);
            if (((H *) VCALL(PFP, VCALL(PFP, hget(&self->h), 0x130), 0x30))->p == 0) {
                FUN_00259510(hget(&self->h), &m);
            } else {
                char *o = (char *) VCALL(PFP, handle_target((H *) VCALL(PFP, VCALL(PFP, hget(&self->h), 0x130), 0x30)), 0x128);
                struct VE *e = (struct VE *) (*(char **) o + 0x60);
                ((void (*)(void *, void *)) e->f)(o + e->d, &m);
            }
            for (i = 0; i < 2; i++) {
                s32 frame = (s32) rnd() % count;
                void *anim;
                void *model;

                v3_set(&pos, 0.0f, 0.0f, 0.0f);
                anim = VCALL(PFP, VCALL(PFP, hget(&self->h), 0x138), 0x10);
                model = VCALL(PFP, VCALL(PFP, VCALL(PFP, hget(&self->h), 0x120), 0x40), 0x58);
                FUN_00180f88(anim, model, &D_004D5838, -0x4000, frame, &pos, &outY, 0,
                             VCALL(PFF, hget(&self->h), 0x78));
                FUN_00142640(&pos, &m, &pos);
                v3_set(&dir, 2.0f * rndf() - 1.0f, 2.0f * rndf() - 1.0f, 2.0f * rndf() - 1.0f);
                { V3 *p = &dir; v3_scale(p, p, rsqrt_approx(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z)); tmp = *p; }
                particle_add(D_004D4340, &pos, BYREF_ARG(tmp), 0.0f);
            }
        }
        if ((actor_get_flags(hget(&self->h)) & 0x800000)
            || VCALL(PFF, VCALL(PFP, hget(&self->h), 0x148), 0x58) < 0.0f) {
            s32 cur = FUN_001819b8();

            if ((f32) cur / ((f32) FUN_001819c0() - 1.0f) < 0.75f) {
                FUN_0011ba58(hget(&self->h), 0x19);
                FUN_00188fd0(hget(&self->h), actor_get_flags(hget(&self->h)) | 0x200000);
                self->f58 &= 0xFFFEFFFF;
            }
        }
        if (--self->f2C < 0 || !(self->f58 & 0x10000)) {
            if (self != 0) {
                struct VE *e = (struct VE *) (self->vt + 0xA8);
                ((void (*)(void *, s32)) e->f)((char *) self + e->d, 3);
            }
        }
    }
    return 1;
}
