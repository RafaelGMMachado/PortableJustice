#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef V3 *(*PFV3)(void *);
typedef f32 (*PFF)(void *);
#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define POS(o) VCALL(PFV3, o, 0x8)
#define RAD(o) VCALL(PFF, o, 0x28)

extern float sqrtf(float);
extern short FUN_00142d70(f32, f32);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 dist2d(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    return sqrtf(x * x + y * y);
}

s32 FUN_00259378(void *self, BYREF_PARAM(V3, pos), s16 angle, s16 cone, f32 minDist, f32 maxDist)
{ BYREF_LOCAL(V3, pos)
    V3 t;
    V3 d;
    s16 diff;
    f32 len;

    t = *POS(self);
    v3sub(&d, &t, &pos);
    diff = FUN_00142d70(d.y, d.x) - angle;
    if (__builtin_abs(diff) < cone) {
        len = dist2d(&pos, &t);
        if (len - RAD(self) < maxDist && minDist <= len + RAD(self))
            return 1;
    }
    return 0;
}
