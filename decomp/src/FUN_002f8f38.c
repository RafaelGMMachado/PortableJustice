/* Hypothesis: FUN_002f8f38(self, anim) keeps anim->time past the minimum length of the current
   animation and forwards the remaining time to a sub-object. FUN_002bfe98 also receives anim
   (no extra instruction; it only changes the prologue order). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef f32 (*GetF)(void *);
typedef void (*SetF)(void *, f32);

typedef struct Self {
    VEnt *vt;
    char pad4[0x74 - 4];
    s32 state;              /* 0x74 */
    char pad78[0xF8 - 0x78];
    s32 fF8;                /* 0xF8 */
} Self;

typedef struct Anim {
    s32 f0;
    s32 f4;
    f32 time;               /* 0x08 */
} Anim;

extern void StandardEffects_v9(s32 *, Anim *);
extern f32 FUN_00166388(void);
extern void FUN_002f90b0(Self *);

static inline void *vcall(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return e->f((char *)o + e->d);
}

static inline f32 vcallf(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((GetF)e->f)((char *)o + e->d);
}

static inline f32 duration(Self *self)
{
    f32 len = vcallf(vcall(self, 41), 9);

    return len / FUN_00166388();
}

void boss_Bee_v30(Self *self, Anim *anim)
{
    f32 now;

    StandardEffects_v9(&self->fF8, anim);
    now = anim->time;
    if (now != 0.0f && self->state != 5) {
        f32 t = now;
        Obj *o;
        VEnt *e;
        char *self2;

        if (t < duration(self)) {
            t = duration(self) + 1.0f;
        }
        anim->time = t;
        FUN_002f90b0(self);
        o = vcall(self, 41);
        e = &o->vt[10];
        self2 = (char *)o + e->d;
        ((SetF)e->f)(self2, vcallf(vcall(self, 41), 11) - anim->time);
    }
}
