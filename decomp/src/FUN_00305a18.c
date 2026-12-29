#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Self { struct VE *vt; } Self;

typedef s16 (*GetAng)(void *);
typedef void (*SetAng)(void *, s16);

#define VENT(o, off) ((struct VE *)((char *)(o)->vt + (off)))

extern s16 FUN_00142d70(f32, f32);

static inline void set_ang(Self *self, s16 a)
{
    struct VE *e = VENT(self, 0x20);
    ((SetAng)e->f)((char *)self + e->d, a);
}

void FUN_00305a18(Self *self, V3 *dir, s32 snap)
{
    V3 v;
    s16 ang;
    s16 cur;
    s16 d;
    s32 ad;

    v = *dir;
    ang = FUN_00142d70(v.y, v.x);
    if (snap == 0) {
        struct VE *e = VENT(self, 0x18);
        cur = ((GetAng)e->f)((char *)self + e->d);
        d = ang - cur;
        ad = __builtin_abs(d);
        if (ad >= 0x247) {
            goto turn;
        }
    }
    set_ang(self, ang);
    return;
turn:
    {
        s32 m = -1;
        s16 step = d <= m ? m : 1;
        if (ad > 0x7FFF) step = -step;
        set_ang(self, step * 0x247 + cur);
    }
}
