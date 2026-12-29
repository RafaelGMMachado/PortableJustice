#include "../include/function_names.h"
#include "../include/common.h"

struct VE { s16 d; s16 i; void *f; };
typedef struct Obj { struct VE *vt; } Obj;
typedef struct Self {
    s32 f0;
    s32 handle;
    struct VE *vt;
    f32 from;
    f32 to;
    s32 total;
    s32 frame;
    s32 mode;
} Self;

typedef Obj *(*GetObj)(void *);
typedef void (*SetF)(void *, f32);
typedef void (*Destroy)(void *, s32);

#define VENT(o, off) ((struct VE *)((char *)((Obj *)(o))->vt + (off)))

extern Obj *handle_target(void *);

s32 EffectScale_v2(Self *self)
{
    f32 v = self->from + (self->to - self->from) * ((f32)self->frame / (f32)self->total);

    switch (self->mode) {
    case 0: {
        Obj *o = handle_target(&self->handle);
        struct VE *e = VENT(o, 0x80);
        ((SetF)e->f)((char *)o + e->d, v);
        break;
    }
    case 1: {
        Obj *o = handle_target(&self->handle);
        struct VE *e = VENT(o, 0x150);
        Obj *m = ((GetObj)e->f)((char *)o + e->d);
        e = VENT(m, 0x70);
        ((SetF)e->f)((char *)m + e->d, v);
        break;
    }
    }
    if (self->total < ++self->frame) {
        if (self != 0) {
            struct VE *e = (struct VE *)((char *)self->vt + 0xA8);
            ((Destroy)e->f)((char *)self + e->d, 3);
        }
    }
    return 1;
}
