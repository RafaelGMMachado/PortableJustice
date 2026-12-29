/* FUN_001f3378: Power::EffectStanceOfSteel, desenho por quadro: até 50 faíscas presas a vértices sorteados do modelo. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
/* Objeto polimórfico com a vtable em +0. */
typedef struct Obj {
    VEnt *vt;
} Obj;
typedef struct Handle {
    Obj *p;
} Handle;
/* Power::EffectStanceOfSteel */
typedef struct Stance {
    s32 f0;
    Handle target; /* 0x04 */
    VEnt *vt;      /* 0x08 */
    s32 end;       /* 0x0C: quadro em que acaba */
    s32 f10;       /* 0x10 */
    f32 f14;       /* 0x14 */
    s32 age;       /* 0x18: quadros desde o começo */
} Stance;

extern Obj *handle_target(Handle *h);

typedef struct V3 {
    f32 x, y, z;
} V3;
typedef struct Mat34 {
    f32 m[12];
} Mat34;

extern struct { s32 n; } D_003F736C;
extern struct { u32 v; } D_003F7278;
extern s32 D_003FAC0C;
extern char D_00498810[];

extern void *lib_memset(void *p, s32 c, s32 n);
extern void FUN_00259510(Obj *o, Mat34 *m);
extern s32 FUN_00180d48(Obj *mesh);
#ifdef __mips__
extern void FUN_00180e30(Obj *mesh, s32 mask);
#else
extern void FUN_00180e30(Obj *mesh, long long mask);
#endif
extern s32 FUN_00180e10(Obj *mesh, s32 k);
extern void FUN_00180f88(Obj *mesh, Obj *anim, V3 *pos, s32 yaw, s32 k, V3 *out, f32 *outY, void *mat, f32 scale);
#ifdef __mips__
extern void FUN_00181338(Obj *mesh, Mat34 *m, s32 k, V3 *out, f32 *outY, f32 scale);
#else
extern void FUN_00181338(Obj *mesh, Mat34 *m, s32 k, V3 *out, f32 scale, f32 *outY);
#endif
extern f32 FUN_00142c98(s32 a);
extern f32 FUN_00142d50(s32 a);
extern void face_sprite_add(V3 *p, f32 size, f32 z, s32 r, s32 g, s32 b, s32 a, s32 tex, s16 rot, s32 kind);

#define VC(R, o, n) \
    ({ Obj *o_ = (Obj *)(o); ((R (*)(void *))o_->vt[n].f)((char *)o_ + o_->vt[n].d); })

static inline const s32 *imin(const s32 *a, const s32 *b)
{
    return *b < *a ? b : a;
}

static inline s32 rnd_n(s32 n)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return (s32)(D_003F7278.v >> 16) % n;
}

static inline Obj *mesh(Obj *o)
{
    return VC(Obj *, VC(Obj *, o, 39), 2);
}

static inline void mzero(Mat34 *m)
{
    lib_memset(m, 0, sizeof(Mat34));
}

static inline f32 lerp(f32 a, f32 b, f32 t)
{
    return t * (b - a) + a;
}

static inline void spark(V3 *p, s32 alpha, f32 z)
{
    face_sprite_add(p, -10.0f, z + FUN_00142d50(D_003F736C.n << 10) * 250.0f, 200, 50, 60, alpha, D_003FAC0C, 0, 6);
}

void Power_EffectStanceOfSteel_v1(Stance *self)
{
    Obj *o = handle_target(&self->target);

    if (o) {
        Mat34 m;
        s32 lim;
        s32 n[1];
        f32 y;
        s32 max;
        u32 seed;
        s32 fails = 0;
        s32 i;

        mzero(&m);
        i = 0;
        FUN_00259510(o, &m);
        n[0] = FUN_00180d48(mesh(o));
        FUN_00180e30(mesh(o), VC(s32, VC(Obj *, o, 39), 6));
        seed = D_003F7278.v;
        lim = 50;
        max = *imin(&lim, n);
        D_003F7278.v = 0xFF00FF;
        while (i < max) {
            s32 k = rnd_n(n[0]);

            if (FUN_00180e10(mesh(o), k)) {
                V3 p;
                Obj *anim;
                f32 z;
                f32 t;
                s32 alpha;
                s32 start;

                fails = 0;
                p.x = 0.0f;
                p.y = 0.0f;
                p.z = 0.0f;
                anim = VC(Obj *, VC(Obj *, VC(Obj *, o, 36), 8), 11);
                if (anim != (Obj *)D_00498810) {
                    Obj *ms = mesh(o);
                    V3 q;
                    s32 yaw;

                    q = *VC(V3 *, o, 1);
                    yaw = VC(s32, o, 3);
                    FUN_00180f88(ms, anim, &q, yaw, k, &p, &y, 0, VC(f32, o, 15));
                } else {
#ifdef __mips__
                    FUN_00181338(mesh(o), &m, k, &p, &y, 1.0f);
#else
                    FUN_00181338(mesh(o), &m, k, &p, 1.0f, &y);
#endif
                }
                z = FUN_00142c98(D_003F736C.n * 1000) * 1000.0f + 10000.0f;
                t = (f32)self->age / 10.0f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                alpha = (s32)lerp(0.0f, 25.0f, t);
                start = self->end - 10;
                if (D_003F736C.n >= start) {
                    t = (f32)(D_003F736C.n - start) / 10.0f;
                    if (t > 1.0f) {
                        t = 1.0f;
                    }
                    alpha = (s32)lerp(25.0f, 0.0f, t);
                }
                i++;
                {
                    V3 *pp = &p;

                    spark(pp, alpha, z);
                }
            } else {
                if (++fails == 5) {
                    fails = 0;
                    i++;
                }
            }
        }
        D_003F7278.v = seed;
    }
}
