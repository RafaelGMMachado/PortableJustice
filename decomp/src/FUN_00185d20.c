#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef V3 *(*PFV3)(void *);
typedef f32 (*PFF)(void *);
#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define POS(o) VCALL(PFV3, o, 0x8)
#define RAD(o) VCALL(PFF, o, 0x28)

extern float sqrtf(float);

static inline f32 fmxv(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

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

f32 FUN_00185d20(void *a, void *b)
{
    V3 d;
    f32 len;

    v3sub(&d, POS(a), POS(b));
    len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    return fmxv(0.0f, len - (RAD(a) + RAD(b)));
}
