/* FUN_0024ca18 (irmã de FUN_001fdc48): rastro do projétil: solta partículas para trás ao longo do caminho andado e, às vezes, uma
 * nuvem em volta do dono. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Owner {
    char *vt;
    char p4[0xD];
    u8 size;            /* 0x011 */
    char p12[0x3CA];
    s32 f3DC;           /* 0x3DC */
} Owner;

typedef struct Trail {
    char p0[4];
    u32 seed;           /* 0x04 */
    char p8[0x28];
    Owner *o;           /* 0x30 */
    char p34[8];
    V3 vel;             /* 0x3C */
    f32 f48;            /* 0x48 */
    s32 t0;             /* 0x4C */
    char p50[0x38];
    f32 range;          /* 0x88 */
} Trail;

typedef void *(*PFP)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

extern s32 D_003F736C;
extern char D_006C6E80[];

extern s32 lib_fixunssfsi(f32);
extern float sqrtf(float);
extern char *FUN_00158368(V3 *);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline s32 irand(Trail *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(Trail *r) { return irand(r) * (1.0f / 65536.0f); }

/* Ponto sorteado dentro da esfera de raio 1. */
static inline void sphere(V3 *out, V3 *v, Trail *r)
{
    v3_set(v, 0.0f, 0.0f, 0.0f);
    do {
        v->x = 2.0f * frand(r) - 1.0f;
        v->y = 2.0f * frand(r) - 1.0f;
        v->z = 2.0f * frand(r) - 1.0f;
    } while (1.0f < v->x * v->x + v->y * v->y + v->z * v->z);
    *out = *v;
}

void FUN_0024ca18(Trail *self)
{
    V3 pos;
    V3 spd;
    V3 vel;
    V3 back;
    V3 t40;
    V3 t50;
    V3 t60;
    V3 t70;
    V3 t80;
    V3 t90;
    s32 dt, n, i;
    f32 len, step, run, lim;

    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    v3_set(&spd, 0.0f, 0.0f, 0.0f);
    vel = self->vel;
    dt = D_003F736C - self->t0;
    v3_neg(&back, &vel);
    v3_norm(&t40, &back);
    v3_scale(&back, 15.0f);
    v3_mul(&t40, &vel, 5.0f);
    spd = t40;
    {
        V3 *p = o_pos(self->o);

        v3_mul(&t60, &back, 0.25f);
        v3_mul(&t50, &t60, 1.2f);
        v3_add3(&t40, p, &t50);
    }
    pos = t40;
    pos.z += self->o->size * 0.6f;
    len = sqrtf(back.x * back.x + back.y * back.y + back.z * back.z);
    lim = self->range;
    step = len * 0.25f;
    run = step * 1.2f;
    if (lim == 0.0f && dt < 40)
        lim = step;
    do {
        v3_mul(&t40, &back, 0.25f);
        v3_add(&pos, &t40);
        run += len * 0.25f;
        particle_add(D_006C6E80, &pos, &spd, 0.0f);
    } while (run < lim);

    if (self->o->f3DC)
        return;
    if (frand(self) < 0.6f) {
        n = (u16)((u32)irand(self) % 30) + 8;
        if (dt < 40 || self->f48 > 0.1f) {
            if (self->f48 < 1.0f)
                n /= 8;
            else if (self->f48 < 2.0f)
                n /= 5;
            for (i = 0; i < n; i++) {
                V3 *p = o_pos(self->o);

                sphere(&t80, &t90, self);
                v3_mul(&t70, &t80, frand(self));
                v3_mul(&t50, &t70, 36.0f);
                v3_add3(&t40, p, &t50);
                pos = t40;
                v3_mul(&t40, &vel, 5.0f);
                spd = t40;
                particle_add(FUN_00158368(&pos), &pos, &spd, 0.0f);
            }
        }
    }
}
