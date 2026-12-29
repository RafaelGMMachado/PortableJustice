#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct Self {
    s32 f0;
    void *h;                /* 0x04 */
    VEnt *vt;               /* 0x08 */
    s32 flags;              /* 0x0C */
} Self;

extern void *handle_target(void **h);
extern void FUN_00135208(Self *self);
extern void *EffectGlanternFly_type(void);

static inline void *vcall(Base *o, s32 n)
{
    return ((void *(*)(void *))o->vt[n].f)((u8 *)o + o->vt[n].d);
}

static inline s32 bcall(Base *o, s32 n)
{
    return ((s32 (*)(void *))o->vt[n].f)((u8 *)o + o->vt[n].d);
}

static inline s32 find(Base *o)
{
    VEnt *e = &o->vt[4];
    u8 *p = (u8 *)o + e->d;

    return ((s32 (*)(void *, void *))e->f)(p, EffectGlanternFly_type());
}

static inline void set_flags(Self *s, s32 f)
{
    s->flags = f;
    FUN_00135208(s);
}

s32 EffectGlanternLift_v2(Self *self)
{
    s32 r;
    s32 f;

    if (self->flags & 1) {
        if (self->flags & 2) {
            if (bcall((Base *)vcall((Base *)handle_target(&self->h), 37), 7)) {
                r = find((Base *)vcall((Base *)handle_target(&self->h), 42));
                f = self->flags;
                if (!(f & 0x10)) {
                    if (!r)
                        goto one;
                    set_flags(self, f | 0x10);
                } else {
                    if (r)
                        goto one;
                    set_flags(self, f & ~0x10);
                }
                goto one;
            }
        } else {
            if (bcall((Base *)vcall((Base *)handle_target(&self->h), 38), 9))
                goto kill;
            goto one;
        }
    }
kill:
    if (self) {
        ((void (*)(void *, s32))self->vt[21].f)((u8 *)self + self->vt[21].d, 3);
    }
    return 0;
one:
    return 1;
}
