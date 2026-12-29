#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 pad; void *fn; } VEnt;
typedef struct { char *vt; } Obj;

typedef struct {
    Obj *owner;            /* 0x00 */
    char pad4[0x10];
    s32 count;             /* 0x14 */
    V3 at;                 /* 0x18 */
} Self;

extern struct { u32 seed; } D_003F7278;
extern char D_006C9628[];
extern char D_006C9680[];
extern char D_006C96D8[];
extern s32 lib_fixunssfsi(f32);
extern void FUN_0028c890(Self *self, V3 *at, f32 k);
extern void particle_add(void *fx, V3 *pos, V3 *vel, f32 t);

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline f32 frand(void) { return (f32) (s32) rnd() * 0.000015258789f; }
static inline void vset(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void vmul(V3 *o, V3 *a, f32 k) { vset(o, a->x * k, a->y * k, a->z * k); }
static inline void vadd(V3 *o, V3 *a, V3 *b) { vset(o, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline f32 vdot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline f32 rsqrtf(f32 sum)
{
    u32 bits = *(u32 *) &sum;
    f32 var = (f32) bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    return *(f32 *) &k;
}
static inline void vscale(V3 *v, f32 k) { v->x = v->x * k; v->y = v->y * k; v->z = v->z * k; }
static inline void vnorm(V3 *out, V3 *v)
{
    vscale(v, rsqrtf(vdot(v, v)));
    *out = *v;
}
static inline void randdir(V3 *out)
{
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (vdot(out, out) > 1.0f);
}
static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    randdir(out);
}

void IceShardBlastEffect_v3(Self *self, V3 *pos, V3 *vel)
{
    V3 dir;
    V3 p;
    V3 off;
    V3 step;
    V3 t;
    V3 t2;
    Obj *o;
    VEnt *e;

    if (++self->count < 20) {
        if (rnd() % 100 < 65)
            FUN_0028c890(self, &self->at, 20.0f);
    }

    dir = *vel;
    vnorm(&p, &dir);
    vscale(&dir, frand() * 25.0f);

    randvec(&t);
    step = t;
    vmul(&off, &step, 2.5f);
    vadd(&p, pos, &off);
    particle_add(D_006C9628, &p, &dir, 0.0f);

    randvec(&t2);
    step = t2;
    vmul(&off, &step, 2.5f);
    vadd(&p, &p, &off);
    particle_add(D_006C9680, &p, &dir, 0.0f);

    randvec(&t);
    step = t;
    vmul(&off, &step, 2.5f);
    vadd(&p, &p, &off);
    particle_add(D_006C96D8, &p, &dir, 0.0f);

    e = (VEnt *) (self->owner->vt + 0x138);
    o = ((Obj *(*)(void *)) e->fn)((char *) self->owner + e->delta);
    e = (VEnt *) (o->vt + 0x58);
    ((void (*)(void *, u32)) e->fn)((char *) o + e->delta, 0x5A5A5A);
}
