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

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Owner {
    VEnt *vt;
    char pad4[0x3DC - 4];
    s32 f3DC;
} Owner;

typedef struct Self {
    Owner *owner;
    char pad4[0xC];
    s32 f10;
    char pad14[4];
    f32 f18;
    s32 f1C;
} Self;

typedef Base *(*GetFn)(void *);
typedef void (*SetFn)(void *, f32);
typedef void (*VecFn)(V3 *, void *);
typedef void (*PutFn)(void *, void *, V3 *);

extern char D_003D7E20[];
extern void debug_print(s32, void *);

void PlayerStateCasting_v1(Self *self) {
    debug_print(0x800000, D_003D7E20);
    if (self->owner->f3DC != 0) {
        f32 z = 0.0f;
        V3 t;

        {
            VEnt *e = (VEnt *)((char *)self->owner->vt + 0x118);
            Base *o = ((GetFn)e->f)((char *)self->owner + e->d);
            VEnt *e2 = (VEnt *)((char *)o->vt + 0x50);
            ((SetFn)e2->f)((char *)o + e2->d, z);
        }
        {
            VEnt *e = (VEnt *)((char *)self->owner->vt + 0x118);
            Base *o = ((GetFn)e->f)((char *)self->owner + e->d);
            VEnt *e2 = (VEnt *)((char *)o->vt + 0x28);
            ((VecFn)e2->f)(&t, (char *)o + e2->d);
        }
        self->f18 = t.z;
        {
            VEnt *e = (VEnt *)((char *)self->owner->vt + 0x118);
            Base *o = ((GetFn)e->f)((char *)self->owner + e->d);
            VEnt *e2 = (VEnt *)((char *)o->vt + 0x30);
            char *th = (char *)o + e2->d;
            V3 v;
            v.x = t.x;
            v.y = t.y;
            v.z = z;
            ((PutFn)e2->f)(th, self->owner, &v);
        }
        self->f1C = 0;
        self->f10 = -1;
        return;
    }
    self->f1C = 0;
    self->f10 = -1;
}
