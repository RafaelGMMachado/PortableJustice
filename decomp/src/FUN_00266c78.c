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
#define YAW(o) VC(s32, o, 0x18)
#define ANIM(o) VC(void *, o, 0x48)
#define TGT(o) VC(void *, ANIM(o), 0x30)

typedef struct Msg { void *obj; s32 f4; V3 v; u16 ang; } Msg;
typedef struct Ctl {
    char *vt;
    char f4[0x10];
    char f14[0x11C];
    char f130[0x10];
    char f140[0x28];
    char f168[4];
} Ctl;

extern void StandardActivityMetrics_v2(void *, Msg *);
extern void StandardAnimation_v2(void *, Msg *, f32);
extern s16 StandardAnimation_v9(void *);
extern void NoScriptAction_v2(void *, Msg *);
extern s32 NoScriptAction_v11(void *);
extern void StandardBehaviorThread_v2(void *, Msg *, s32);
extern void CritterSteering_v4(void *, Msg *, void *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 CritterSteering_v3(void *);
extern V3 *CritterSteering_v5(V3 *, void *);
extern s32 FUN_00258c90(void *, V3 *);
extern u8 *NoScriptAction_v10(void *);
extern s16 FUN_00142d70(f32, f32);
extern void StandardAnimation_v8(V3 *, void *, s32);

static inline s32 absi(s32 x) { return x < 0 ? -x : x; }

void CritterBehavior_v2(Ctl *self, Msg *m)
{
    V3 dir;
    V3 t;
    V3 u;
    s16 ang;
    void *obj = m->obj;

    StandardActivityMetrics_v2(self->f140, m);
    StandardAnimation_v2(self->f14, m, VC(f32, VC(void *, obj, 0x150), 0x68));
    m->ang += StandardAnimation_v9(self->f14);
    NoScriptAction_v2(self->f4, m);
    StandardBehaviorThread_v2(self->f168, m, NoScriptAction_v11(self->f4));
    {
        void *tgt = TGT(self);
        CritterSteering_v4(self->f130, m, tgt, NoScriptAction_v11(self->f4));
    }
    v3_set(&dir, FUN_00142c98(YAW(obj)), FUN_00142d50(YAW(obj)), 0.0f);
    if (VC(s32, TGT(self), 0x20)) {
        if (CritterSteering_v3(self->f130)) {
            CritterSteering_v5(&t, self->f130);
            dir = t;
        } else
            dir = *VC(V3 *, TGT(self), 0x40);
    }
    ang = 0;
    if ((VC(s32, ANIM(self), 0x40) & 4) && VC(s32, TGT(self), 0x20))
        ang = FUN_00258c90(obj, VC(V3 *, TGT(self), 0x40));
    else if ((VC(s32, ANIM(self), 0x40) & 2) && VC(s32, TGT(self), 0x20))
        ang = FUN_00258c90(obj, &dir);
    {
        f32 f = VC(f32, VC(void *, obj, 0x150), 0x68);

        m->ang += (s32)(ang * f);
    }
    if (NoScriptAction_v10(self->f4)[0x10] == 2) {
        f32 k = 1.0f;
        f32 dy = dir.y - POS(obj)->y;
        s32 a = FUN_00142d70(dy, dir.x - POS(obj)->x);
        f32 d = (s16)absi(a - YAW(obj));

        if (d > 16383.5f)
            k = 0.0f;
        else if (d > 9830.1005859375f)
            k -= d * 3.0518509447574615e-05f;
        StandardAnimation_v8(&u, self->f14, YAW(obj));
        v3_scale(&t, &u, k);
        v3_addto(&m->v, &t);
    } else {
        StandardAnimation_v8(&t, self->f14, YAW(obj));
        v3_addto(&m->v, &t);
    }
    if (NoScriptAction_v11(self->f4)) {
        if (!(VC(s32, ANIM(self), 0x40) & 0x10) && CritterSteering_v3(self->f130)) {
            if (VC(s32, ANIM(self), 0x40) & 4) {
                f32 dy = dir.y - POS(obj)->y;
                s16 d = FUN_00142d70(dy, dir.x - POS(obj)->x);
                s32 ad;

                d -= YAW(obj);
                ad = absi(d);
                if (ad < 0x2000)
                    VC2(void, VC(void *, VC(void *, obj, 0x120), 0x38), 0x28, void *, obj, s32, 5);
                else if (ad >= 0x6000)
                    VC2(void, VC(void *, VC(void *, obj, 0x120), 0x38), 0x28, void *, obj, s32, 6);
                else if (d > 0)
                    VC2(void, VC(void *, VC(void *, obj, 0x120), 0x38), 0x28, void *, obj, s32, 3);
                else
                    VC2(void, VC(void *, VC(void *, obj, 0x120), 0x38), 0x28, void *, obj, s32, 4);
            } else
                VC2(void, VC(void *, VC(void *, obj, 0x120), 0x38), 0x28, void *, obj, s32, 2);
        } else
            VC2(void, VC(void *, VC(void *, obj, 0x120), 0x38), 0x28, void *, obj, s32, 1);
    }
}
