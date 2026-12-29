#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt { s16 delta; s16 pad; void *fn; } VEnt;

typedef struct Self {
    VEnt *vt;
    char pad0[0x4CC - sizeof(void *)];
    s32 f4CC;
} Self;

extern char D_006CCAC0[];

extern s32 FUN_002cb710(f32, void *);
extern f64 lib_fptodp(f32) __attribute__((const));
extern f64 lib_dpmul(f64, f64) __attribute__((const));
extern f32 lib_dptofp(f64) __attribute__((const));
extern f64 lib_sqrt(f64);
extern f32 FUN_00188c88(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline s32 nz2(s32 n) { if (n == 0) n = 1; return n; }

void FUN_002f6270(Self *self)
{
    V3 p;
    V3 vel;
    VEnt *e;
    V3 *pos;
    f32 mid;
    f32 range;
    f32 h;
    f32 end;
    f32 up;

    if (self->f4CC == 0 || FUN_002cb710(0.1f, self) == 0) {
        return;
    }
    up = 36.0f;
    range = 66.0f;
    e = &self->vt[1];
    pos = ((V3 *(*)(void *))e->fn)((char *)self + e->delta);
    mid = pos->z + up;
    end = mid + range;
    for (h = mid - range; h < end; h += 12.0f) {
        f32 d = h - mid;
        f32 rad = lib_dptofp(lib_dpmul(lib_sqrt(lib_fptodp(fmax_(range * range - d * d, 0.0f))), 0.5));
        s32 n = (s32)(rad * 0.3f);
        s32 step;
        s32 a;

        if (n == 0) n = 1;
        step = 0xFFFE / n;

        for (a = (s32)(FUN_00188c88(self) * (f32)step); a < 0xFFFE;) {
            f32 c = FUN_00142c98(a) * rad;
            f32 s = FUN_00142d50(a) * rad;

            a += step;
            v3_set(&p, c, s, h + (FUN_00188c88(self) * 2.0f - 1.0f) * 6.0f);
            v3_set(&vel, 0.0f, 0.0f, 0.0f);
            particle_add(D_006CCAC0, &p, &vel, vel.x);
        }
    }
}
