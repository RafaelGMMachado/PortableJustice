/* FUN_0014a328: atualização de uma esfera de energia: cresce e encolhe conforme o tempo de vida, ajusta a luz,
 * solta partículas na superfície e, a cada 12 quadros, fere quem está dentro dela. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Handle { void *p; } Handle;

typedef struct Light {      /* em Orb+0x8C */
    char p00[0x1C];
    f32 r0, inv0;           /* 0x1C */
    f32 r1, inv1;           /* 0x24 */
} Light;

typedef struct Orb {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    s16 p06;
    f32 radius;             /* 0x008 */
    char p00C[0x4C];
    f32 tick;               /* 0x058 */
    f32 f5C;                /* 0x05C */
    f32 count;              /* 0x060 */
    f32 f64, f68;           /* 0x064 */
    f32 glow;               /* 0x06C */
    f32 k;                  /* 0x070 */
    s32 p74;
    s8 f78, f79, f7A;       /* 0x078 */
    char p7B[9];
    s16 f84, f86;           /* 0x084 */
    s32 life;               /* 0x088 */
    Light light;            /* 0x08C */
    char p0B8[0x2B0];
    s32 player;             /* 0x368 */
    char p36C[0x148];
    Handle owner;           /* 0x4B4 */
} Orb;

typedef struct Hero { char p00[0x6C]; void *o; void *mv; char p74[0x44]; } Hero;

typedef void *(*PFP)(void *);
typedef s32 (*PFIP)(void *, void *);
typedef void (*PFPU)(void *, BYREF(V3), f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALLF(T, o, off, arg) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); o_ += e_->d; ((T)e_->f)(o_, arg); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))

extern s32 D_003F736C;
extern char D_005617F8[], D_005618A8[];
extern Hero D_006C2D60[];

extern f32 sqrtf(f32);
extern s32 FUN_00181f50(void *, s32);
extern void FUN_00173278(void *);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern void FUN_0014b070(void *, u32);
extern void FUN_0014b1c0(void *);
extern void FUN_0014b338(void *);
extern void FUN_00188d68(V3 *, void *);
extern void particle_add(char *, V3 *, V3 *, f32);
#ifdef __mips__
extern void FUN_00182890(V3, V3, void **, s32);
#else
extern void FUN_00182890(BYREF(V3), BYREF(V3), void **, s32);
#endif
extern s64 actor_get_flags(void *);
extern s32 FUN_001ccca8(s32);
extern void *handle_target(Handle *);
#ifdef __mips__
extern void FUN_00163408(void *, void *, f32, f32, u32, s32, s32, s32, s32);
#else
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, s32, s32, s32);
#endif
extern void FUN_00182110(void *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void light_range(Light *l, f32 r)
{
    l->r1 = l->r0 = r;
    l->inv1 = l->inv0 = 1.0f / (r * r);
}

void StaticFire_v23(Orb *self)
{
    V3 a, b, c, d, e, f, g, h, z;
    void *arr[128];
    s32 i, n, j, m;

    if (!FUN_00181f50(self, 0x2D0))
        return;
    self->f79 = 0;
    if (self->life != -1) {
        if (self->life == 0 || --self->life == 0) {
            FUN_00173278(&self->light);
        } else if (self->life < 120) {
            self->k -= 1.0f / 120.0f;
            if (self->k < 0.0f)
                self->k = 0.0f;
        } else {
            self->k += 1.0f / 60.0f;
            if (self->k > 1.0f)
                self->k = 1.0f;
        }
    }
    if (!self->f78) {
        if (self->tick++ > 60.0f) {
            FUN_0014b070(self, FUN_00188c60(self));
            self->tick = 0.0f;
        }
    }
    if (self->life && FUN_00188c60(self) % 14 == 0) {
        self->f64 = self->f5C * 0.45f * 16.0f;
        self->f68 = 1.0f / self->f64;
        FUN_0014b1c0(self);
    }
    FUN_0014b338(self);
    if (self->f7A && self->life) {
        if (self->glow == 80.0f) {
            if (FUN_00188c60(self) % 10 == 0)
                self->glow += 28.0f;
        } else {
            self->glow -= 2.0f;
            if (self->glow < 80.0f)
                self->glow = 80.0f;
        }
        light_range(&self->light, (self->glow * 0.34f + 54.0f) * self->k);
        n = (s32)(self->count * 4.0f * self->k);
        for (i = 0; i < n; i++) {
            V3 *p = POS(self);

            FUN_00188d68(&e, self);
            v3_mul(&d, &e, self->radius);
            v3_mul(&c, &d, self->k);
            v3_mul(&b, &c, 0.693004f);
            v3_sum(&a, p, &b);
            FUN_00188d68(&c, self);
            v3_mul(&b, &c, 5.0f);
            if (b.z < 0.0f)
                b.z = -b.z;
            particle_add(D_005617F8, &a, &b, 0.0f);
        }
        if (FUN_00188c60(self) % 33 == 0) {
            for (j = 0; j < (s32)(self->k * 2.0f); j++) {
                V3 *p = POS(self);

                FUN_00188d68(&h, self);
                v3_mul(&g, &h, self->radius);
                v3_mul(&f, &g, self->k);
                v3_mul(&c, &f, 0.693004f);
                v3_sum(&b, p, &c);
                v3_set(&z, 0.0f, 0.0f, 12.0f);
                v3_sum(&a, &b, &z);
                FUN_00188d68(&b, self);
                if (b.z < 0.8f)
                    b.z = 0.8f;
                b.x *= 0.25f;
                b.y *= 0.25f;
                v3_scale(&b, 1.0f / sqrtf(b.x * b.x + b.y * b.y + b.z * b.z));
                v3_scale(&b, (FUN_00188c88(self) * 0.5f + 0.5f) * 16.0f);
                particle_add(D_005618A8, &a, &b, 0.0f);
            }
        }
        if (D_003F736C % 12 == 0) {
            f32 r = self->radius * self->k;

            v3_set(&a, POS(self)->x - r, POS(self)->y - r, POS(self)->z - r);
            v3_set(&b, POS(self)->x + r, POS(self)->y + r, POS(self)->z + r);
#ifdef __mips__
            FUN_00182890(a, b, arr, 128);
#else
            FUN_00182890(BYREF_ARG(a), BYREF_ARG(b), arr, 128);
#endif
            for (m = 0; arr[m]; m++) {
                if (arr[m] == self)
                    continue;
                if (actor_get_flags(arr[m]) & 0x200)
                    continue;
                if (actor_get_flags(arr[m]) & 0x100000) {
                    Orb *o = arr[m];

                    if (FUN_001ccca8(o->player)) {
                        char *o_;
                        VE *e_;

                        v3_dif(&c, POS(o), POS(self));
                        o_ = D_006C2D60[o->player].mv;
                        e_ = VENT(o_, 0x68);
                        ((PFPU)e_->f)(o_ + e_->d, BYREF_ARG(c), 0.3f);
                    }
                }
                if (self->owner.p) {
                    if (VCALLF(PFIP, handle_target(&self->owner), 0x158, arr[m]))
#ifdef __mips__
                        FUN_00163408(arr[m], handle_target(&self->owner), 3.0f, 3.0f, 0x806030, 0, 0, 0, 0);
#else
                        FUN_00163408(3.0f, 3.0f, arr[m], handle_target(&self->owner), 0x806030, 0, 0, 0, 0);
#endif
                } else if (actor_get_flags(arr[m]) & ((s64)0xC000 << 21)) {
#ifdef __mips__
                    FUN_00163408(arr[m], self, 3.0f, 3.0f, 0x806030, 0, 0, 0, 0);
#else
                    FUN_00163408(3.0f, 3.0f, arr[m], self, 0x806030, 0, 0, 0, 0);
#endif
                }
            }
        }
    }
    if (!self->life && self->f86 == self->f84)
        FUN_00182110(self);
}
