#include "../include/function_names.h"
#include "../include/common.h"

/* EffectBunny: encolhe o ator e solta particulas depois da explosao. Nomes sao hipoteses. */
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

typedef struct Emit { s32 f0; s32 f4; char *vt; s32 fC[2]; } Emit;
typedef struct Bunny {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    s32 time;       /* 0x0C, quadros restantes */
    s32 total;      /* 0x10 */
    s32 done;       /* 0x14, ja' explodiu */
    s32 hidden;     /* 0x18 */
    Emit em;        /* 0x1C */
    s32 f30;        /* 0x30 */
    f32 scale;      /* 0x34 */
    f32 speed;      /* 0x38 */
    f32 factor;     /* 0x3C */
} Bunny;

extern s64 actor_get_flags(void *);

extern u32 D_003F7278;
extern char D_004D4550[];
extern char D_004D45A8[];
extern void particle_add(void *, V3 *, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline f32 rndf(void) { return (f32)(s32)rnd() * 0.000015258789f; }
static inline void randvec(V3 *r)
{
    v3_set(r, 0.0f, 0.0f, 0.0f);
    do {
        v3_set(r, 2.0f * rndf() - 1.0f, 2.0f * rndf() - 1.0f, 2.0f * rndf() - 1.0f);
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
}

static inline f32 ratio(s32 a, s32 b) { return (f32)a / (f32)b; }
static inline u32 not_(u32 b) { return b ^ 1; }
static inline s64 and64(s64 a, s64 b) { return a & b; }
static inline f32 lerp(f32 a, f32 b, f32 t) { return a + (b - a) * t; }

void FUN_001219c8(Bunny *self)
{
    V3 pos, vel, t, r1, d, r2;
    s32 i, n;

    pos = *POS(handle_target(&self->h));
    n = 30;
    if (self->time < 29) {
        f32 k = 1.0f;
        f32 f = ratio(self->time, n);

        if (actor_get_flags(handle_target(&self->h)) & (and64(not_(self->hidden), 0x200000)))
            self->hidden = 1;
        else if (!self->hidden)
            k = lerp(self->scale, 0.0f, f);
        VC1(void, handle_target(&self->h), 0x80, f32, k);
    }
    for (i = 0; i < 30; i++) {
        randvec(&r1);
        t = r1;
        v3_scale(&vel, &t, 25.0f);
        vel.z += rndf() * 50.0f + 20.0f;
        randvec(&r2);
        d = r2;
        v3_scale(&t, &d, 5.0f);
        v3_addto(&pos, &t);
        if (!(i & 1))
            particle_add(D_004D4550, &pos, &vel, 0.0f);
        particle_add(D_004D45A8, &pos, &vel, 0.0f);
    }
}
