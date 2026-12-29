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
    VEnt *vt;
    char pad4[0x1D0 - 4];
    s64 f1D0;
    char pad1D8[8];
    f32 f1E0;
    f32 f1E4;
    char pad1E8[0x201 - 0x1E8];
    u8 f201;
} Self;

typedef Base *(*GetFn)(void *);
typedef void (*SetFn)(void *, s32);

s32 Creature_v27(Self *self, char *p) {
    char *start = p;
    s32 flags;

    {
        VEnt *e = (VEnt *)((char *)self->vt + 0x138);
        Base *o = ((GetFn)e->f)((char *)self + e->d);
        VEnt *e2 = (VEnt *)((char *)o->vt + 0x48);
        p += 4; ((SetFn)e2->f)((char *)o + e2->d, *(s32 *)(p - 4));
    }
    p += 4; self->f1E0 = self->f1E4 * *(f32 *)(p - 4);
    p += 4; flags = *(s32 *)(p - 4);
    if (flags & 1) self->f1D0 = self->f1D0 | 0x8000;
    if (flags & 2) self->f1D0 = self->f1D0 | 0x200000;
    if (flags & 4) self->f1D0 = self->f1D0 | 0x2000;
    if (flags & 8) self->f1D0 = self->f1D0 | 0x4000;
    self->f201 = self->f201 & 0xFE;
    if (flags & 0x20) self->f201 = self->f201 | 1;
    return p - start;
}
