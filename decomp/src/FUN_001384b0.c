#include "../include/function_names.h"
#include "../include/common.h"

/* ElectricShockwave::Update: anel de 24 raios que cresce 3 unidades por quadro. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define POS(o) VC(V3 *, o, 0x8)

typedef struct H { void *p; } H;
typedef struct Shock {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    f32 radius;     /* 0x0C */
    f32 max;        /* 0x10 */
    s32 hit[32];    /* 0x14 */
    s32 nhit;       /* 0x94 */
    s32 bolt[24];   /* 0x98 */
} Shock;

extern struct { u32 seed; } D_003F7278;
extern char D_004D54C8[];
extern V3 D_004D5838;

extern void *handle_target(H *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern s32 FUN_0018edf8(s32);
extern void FUN_0018ee58(s32, V3 *, V3 *, s32, s32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_00138808(Shock *);

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

s32 ElectricShockwave_v2(Shock *self)
{
    V3 a, b, c;
    s32 i;
    s32 a0 = 0;
    s32 a1 = 0xAAA;
    u16 ar;

    self->radius += 3.0f;
    for (i = 0; i < 24; i++) {
        ar = rnd() % 65534;
        v3_set(&a, FUN_00142c98(a1), FUN_00142d50(a1), 0.0f);
        v3_set(&b, FUN_00142c98(a0), FUN_00142d50(a0), 0.0f);
        v3_set(&c, FUN_00142c98(ar), FUN_00142d50(ar), 0.0f);
        v3_mul(&a, self->radius);
        v3_mul(&b, self->radius);
        v3_mul(&c, self->radius);
        v3_addto(&a, POS(handle_target(&self->h)));
        v3_addto(&b, POS(handle_target(&self->h)));
        v3_addto(&c, POS(handle_target(&self->h)));
        a.z += 30.0f;
        b.z += 30.0f;
        c.z += 30.0f;
        if (!FUN_0018edf8(self->bolt[i]))
#ifdef __mips__
            self->bolt[i] = FUN_0018eb40(&a, &b, 10.0f, 400, 4, 0xFF7864FF, 0.25f);
#else
            self->bolt[i] = FUN_0018eb40(&a, &b, 400, 4, 0xFF7864FF, 10.0f, 0.25f);
#endif
        else
            FUN_0018ee58(self->bolt[i], &a, &b, 255, 400);
        particle_add(D_004D54C8, &c, &D_004D5838, 0.0f);
        a0 = a1;
        a1 += 0xAAA;
    }
    FUN_00138808(self);
    if (self->radius >= self->max) {
        if (self) {
            VE *e = (VE *)(self->vt + 0xA8);
            ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
        }
    }
    return 1;
}
