#include "../include/function_names.h"
asm(".extern D_003F8A7C, 4");
#include "../include/common.h"

/* Power::EffectMirrorImage::Update: brilho nos ossos e, no fim, estouro de 1000 particulas. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

typedef struct Mirror {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    s32 end;        /* 0x0C */
} Mirror;
typedef struct Bones { s32 b[10]; } Bones;

extern Bones D_003D9B68;
extern s32 D_003F736C;
extern u32 D_003F7278;
extern void *D_003F8A7C;
extern char D_006C4278[];
extern char D_006C42D0[];
extern char D_006C4328[];
extern char D_006C4380[];
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00182110(void *);
extern void *FUN_001c0498(s32);
extern void *lump_get_entry(void *, void *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_001894d0(V3 *, void *, s32);
extern s32 lib_fixunssfsi(f32);

static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}
static inline u32 rnd(void) { D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F; return D_003F7278 >> 16; }
static inline f32 frnd(void) { return (f32)(s32)rnd() * (1.0f / 65536.0f); }
static inline f32 rnd1(void) { return frnd() * 2.0f - 1.0f; }
static inline V3 *rand_dir(V3 *v)
{
    V3 *w = v;

    v3_set(v, rnd1(), rnd1(), rnd1());
    v3_mul(w, rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z));
    return w;
}

s32 Power_EffectMirrorImage_v2(Mirror *self)
{
    union {
        struct { V3 pos; s32 p0; V3 p; s32 p1; V3 vel; s32 p2; V3 t; s32 p3; V3 s; s32 p4; V3 n; s32 p5; V3 r; } a;
        struct { Bones bones; s32 p0[2]; V3 vel; s32 p1; V3 at; s32 p2[9]; V3 p; s32 p3; V3 s; s32 p4; V3 n; s32 p5; V3 r; } b;
    } u;
    s32 i, j;

    if (D_003F736C >= self->end) {
        void *o;

        u.a.pos = *POS(handle_target(&self->h));
        u.a.pos.z += VC(f32, handle_target(&self->h), 0x38) * 0.5f;
        v3_set(&u.a.p, 0.0f, 0.0f, 0.0f);
        v3_set(&u.a.vel, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < 1000; i++) {
            V3 *c = &u.a.pos;
            s32 k;

            u.a.n = *rand_dir(&u.a.r);
            v3_scale(&u.a.s, &u.a.n, 33.0f);
            v3_add(&u.a.t, c, &u.a.s);
            u.a.p = u.a.t;
            v3_sub(&u.a.t, &u.a.p, &u.a.pos);
            u.a.vel = u.a.t;
            k = i % 100;
            if (k) {
                if (k < 70)
                    particle_add(D_006C4278, &u.a.p, &u.a.vel, 0.0f);
                else
                    particle_add(D_006C42D0, &u.a.p, &u.a.vel, 0.0f);
            } else {
                particle_add(D_006C4328, &u.a.p, &u.a.vel, 0.0f);
            }
        }
        o = handle_target(&self->h);
        FUN_00188fd0(o, actor_get_flags(handle_target(&self->h)) | 0x800000);
        FUN_00182110(handle_target(&self->h));
        o = lump_get_entry(FUN_001c0498(6), D_003F8A7C, 1);
        FUN_001a43f8(o, handle_target(&self->h), 1.0f);
        DESTROY(self);
        return 0;
    } else {
        void *o;
        s32 m;

        u.b.bones = D_003D9B68;
        o = handle_target(&self->h);
        v3_set(&u.b.vel, 0.0f, 0.0f, -5.0f);
        for (m = 0; m < 10; m++) {
            FUN_001894d0(&u.b.at, o, u.b.bones.b[m]);
            for (j = 0; j < 3; j++) {
                u.b.n = *rand_dir(&u.b.r);
                v3_scale(&u.b.s, &u.b.n, 6.0f);
                v3_add(&u.b.p, &u.b.at, &u.b.s);
                if (j < 2)
                    particle_add(D_006C4380, &u.b.p, &u.b.vel, 0.0f);
                else
                    particle_add(D_006C42D0, &u.b.p, &u.b.vel, 0.0f);
            }
        }
    }
    return 1;
}
