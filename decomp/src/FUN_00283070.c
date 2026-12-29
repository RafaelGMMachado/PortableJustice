#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 pad; void *fn; } VEnt;
typedef struct { char *vt; } Obj;

typedef struct {
    char pad0[0x6C];
    Obj *body;             /* 0x6C */
    Obj *phys;             /* 0x70 */
    char pad74[0x44];
} Player;                  /* 0xB8 */

extern Player D_006C2D60[];
extern struct { u32 seed; } D_003F7278;
extern s32 D_003F85F8;
extern char D_006C85A8[];
extern char D_006C8600[];

extern void particle_add(void *fx, V3 *pos, V3 *vel, f32 t);
extern s32 FUN_001ccca8(s32 i);

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.0000152587890625f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 v3_len2(V3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }

static inline V3 rnd_ball(void)
{
    V3 r;
    r.x = 0.0f;
    r.y = 0.0f;
    r.z = 0.0f;
    do {
        r.x = 2.0f * frand() - 1.0f;
        r.y = 2.0f * frand() - 1.0f;
        r.z = 2.0f * frand() - 1.0f;
    } while (v3_len2(&r) > 1.0f);
    return r;
}

static inline void v3_mulv(V3 *r, V3 a, f32 k) { v3_set(r, a.x * k, a.y * k, a.z * k); }
static inline V3 rnd_wrap(void) { V3 v = rnd_ball(); return v; }
static inline void ball_out(V3 *o)
{
    V3 r;
    r.x = 0.0f;
    r.y = 0.0f;
    r.z = 0.0f;
    do {
        r.x = 2.0f * frand() - 1.0f;
        r.y = 2.0f * frand() - 1.0f;
        r.z = 2.0f * frand() - 1.0f;
    } while (v3_len2(&r) > 1.0f);
    *o = r;
}

static inline void v3_subv(V3 *r, V3 a, V3 b) { v3_set(r, a.x - b.x, a.y - b.y, a.z - b.z); }
static inline V3 v3_subr(V3 *a, V3 *b) { V3 r; v3_set(&r, a->x - b->x, a->y - b->y, a->z - b->z); return r; }

void TBoySporeEffect_v3(void *self, V3 *pos)
{
    V3 p, t;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 5; i++) {
        {
            v3_mulv(&t, rnd_ball(), 1.0f);
            v3_add(&p, pos, &t);
        }
        {
            v3_mulv(&t, rnd_ball(), 8.0f);
            t.z += 20.0f;
            particle_add(D_006C85A8, &p, &t, 0.0f);
        }
    }
    for (j = 0; j < 1; j++) {
        {
            v3_mulv(&t, rnd_ball(), 15.0f);
            v3_add(&p, pos, &t);
        }
        {
            v3_mulv(&t, rnd_ball(), 10.0f);
            t.z += 15.0f;
            particle_add(D_006C8600, &p, &t, 0.0f);
        }
    }
    for (k = 0; k < D_003F85F8; k++) {
        if (FUN_001ccca8(k)) {
            Obj *o = D_006C2D60[k].body;
            if (o) {
                VEnt *e = (VEnt *)(o->vt + 8);
                V3 *q = ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
                v3_sub(&p, q, pos);
                if (p.x * p.x + p.y * p.y < 3600.0f) {
                    Obj *ph = D_006C2D60[k].phys;
                    e = (VEnt *)(ph->vt + 0x68);
                    ((void (*)(void *, V3 *, f32))e->fn)((char *)ph + e->delta, &p, 0.2f);
                }
            }
        }
    }
}
