/* Hipotese: emissor que solta 5 pares de particulas, orientadas pela direcao dada. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx { f32 m[12]; } Mtx;

typedef struct Cfg {
    s16 h0, h2, h4, h6, h8, hA, hC, hE, h10, h12, h14, h16, h18;
} Cfg;

extern char D_006C8FA0[];
extern char D_006C8FF8[];

extern void FUN_00191298(Cfg *, V3 *, V3 *);
extern void lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mtx *);
extern void FUN_00141bf0(Mtx *, s32, s16);
extern s16 FUN_00142d70(f32, f32);
extern void FUN_001427d0(V3 *, Mtx *, V3 *);
extern void particle_add(char *, V3 *, V3 *, f32);
extern f32 sqrtf(f32);        /* FUN_0036e610 */

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void mat_clear(Mtx *m) { lib_memset(m, 0, 0x30); }
static inline f32 len2(f32 x, f32 y)
{
    V2 v;

    v.x = x;
    v.y = y;
    return sqrtf(v.x * v.x + v.y * v.y);
}

static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

void RobotFlamethrowerParticleEffect_v3(void *self, V3 *pos, V3 *dir)
{
    Cfg cfg;
    s32 i;
    V3 vel;
    V3 off;
    union { Mtx m; struct { V3 p; f32 pad; V3 s; } t; } u;

    cfg.h0 = 0;
    cfg.h2 = 0;
    cfg.h4 = 7;
    cfg.h6 = 1;
    cfg.h8 = 1;
    cfg.hA = 40;
    cfg.hC = 0;
    cfg.hE = 0;
    cfg.h10 = 0;
    cfg.h12 = 0;
    cfg.h14 = 0;
    cfg.h16 = 20;
    cfg.h18 = 0;
    for (i = 4; i >= 0; i--) {
        v3_set(&vel, 0.0f, 0.0f, 0.0f);
        v3_set(&off, 0.0f, 0.0f, 0.0f);
        FUN_00191298(&cfg, &vel, &off);
        if (dir->x != 0.0f || dir->y != 0.0f || dir->z != 0.0f) {
            mat_clear(&u.m);
            FUN_00140fb0(&u.m);
            FUN_00141bf0(&u.m, 2, FUN_00142d70(dir->y, dir->x) + 0x4000);
            FUN_00141bf0(&u.m, 0, FUN_00142d70(len2(dir->x, dir->y), dir->z));
            FUN_001427d0(&vel, &u.m, &vel);
            FUN_001427d0(&off, &u.m, &off);
        }
        {
            v3_scale(&u.t.s, &off, 0.1f);
            v3_sub(&u.t.p, pos, &u.t.s);
            v3_add(&vel, &vel, &u.t.p);
            v3_scale(&u.t.s, &off, 0.1f);
            v3_sub(&u.t.p, &vel, &u.t.s);
            particle_add(D_006C8FF8, &u.t.p, &off, 0.0f);
            particle_add(D_006C8FA0, &vel, &off, 0.0f);
        }
    }
}
