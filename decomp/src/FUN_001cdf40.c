#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VE { s16 d; s16 i; void *f; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

typedef void *(*PFP)(void *);
typedef void (*PFVS)(void *, s16);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))

struct H { char p[12]; char *w; };

typedef struct Self {
    char *o;            /* 0x00 */
    char pad[0x10];
    struct H *h;        /* 0x14 */
} Self;

extern void *handle_target(void *h);
extern s64 actor_get_flags(void *o);
extern s16 FUN_00142d70(f32 y, f32 x);

void FUN_001cdf40(Self *self)
{
    struct H **hp = &self->h;

    if (self->h != 0) {
        if (!(actor_get_flags(handle_target(hp)) & 0x800000)) {
            V3 v;
            f32 dx;
            f32 dy;
            s16 ang;

            v = *POS(handle_target(hp));
            dx = v.x - POS(self->o)->x;
            dy = v.y - POS(self->o)->y;
            ang = FUN_00142d70(dy, dx);
            VCALL1(PFVS, self->o, 0x20, ang);
        }
    }
}
