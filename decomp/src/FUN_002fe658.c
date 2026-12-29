#include "../include/function_names.h"
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    VEnt *vt;
    char pad4[0xE8 - 4];
    s32 state;
} Self;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef f32 (*GetF)(void *);
typedef void (*SetF)(void *, f32);

extern void FUN_00182110(Self *);

static inline Obj *body(Self *self)
{
    return self->vt[41].fn((char *)self + self->vt[41].d);
}

static inline f32 height(Obj *o) { return ((GetF)o->vt[11].fn)((char *)o + o->vt[11].d); }
static inline void fall(Obj *o, f32 d) { ((SetF)o->vt[10].fn)((char *)o + o->vt[10].d, d); }

/* No estado 4, aplica a diferenca de altura; dispara o evento se nao subiu. */
void boss_TheKeyPortal_v30(Self *self, V3 *pos)
{
    Obj *o;
    f32 dz;

    if (self->state == 4) {
        dz = height(body(self)) - pos->z;
        if (dz <= 0.0f) {
            FUN_00182110(self);
        }
        fall(body(self), dz);
    }
}
