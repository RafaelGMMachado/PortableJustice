/* FUN_00321728: emissor temporizado; a cada meio segundo solta particulas (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };

typedef struct Self {
    struct VEnt *vt;            /* 0x00 */
    char p4[0x60];
    f32 life;                   /* 0x64 */
    f32 timer;                  /* 0x68 */
    s32 p6c;
    s32 state;                  /* 0x70 */
    s32 burst;                  /* 0x74 */
} Self;

extern struct { u32 seed; } D_003F7278;
extern char D_006D1668[];
extern char D_006D1718[];
extern char D_006D1770[];
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00188c88(Self *);
extern void particle_add(void *e, V3 *pos, V3 *vel, f32 t);

static inline V3 *position(Self *o)
{
    struct VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 frand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * 0.000015258789f;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

void FUN_00321728(Self *self)
{
    V3 pos;
    V3 vel;
    V3 n;
    V3 t;
    s32 i;

    if (self->life > 1.499996f) {
        self->life = 0.0f;
        self->state = 2;
    } else {
        self->timer += 0.016666668f;
        if (!(self->timer > 0.499999f))
            return;
        {
            if (self->burst) {
                for (i = 0; i < 80; i++) {
                    V3 *p = position(self);
                    V3 *d = &t;

                    randdir(&t);
                    { f32 s = invsqrt(t.x * t.x + t.y * t.y + t.z * t.z); v3_scale(d, s); }
                    n = *d;
                    v3_mul(&vel, &n, 40.0f);
                    v3_add(&pos, p, &vel);
                    pos.z = position(self)->z;
                    v3_set(&vel, 0.0f, 0.0f, 50.0f);
                    particle_add(D_006D1718, &pos, &vel, 0.0f);
                    vel.z = 50.0f;
                    particle_add(D_006D1770, &pos, &vel, 0.0f);
                }
            } else {
                f32 a = 2.0f * (FUN_00188c88(self) - 0.5f);
                f32 b = 2.0f * (FUN_00188c88(self) - 0.5f);

                v3_set(&pos, a, b, 10.0f);
                particle_add(D_006D1668, position(self), &pos, 0.0f);
            }
        }
    }
    self->timer = 0.0f;
}
