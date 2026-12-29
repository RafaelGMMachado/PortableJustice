#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s16 d; s16 pad; void *(*f)(void *); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Sub { s8 cur; s8 next; } Sub;
typedef struct Actor {
    VEnt *vt;
    char pad4[0x58 - 4];
    Sub sub;
    char pad5a[0x140 - 0x5A];
    char anim[0x250 - 0x140];
    s32 mode;
    char pad254[0x4B8 - 0x254];
    char aim[0x500 - 0x4B8];
    s32 state;
    Handle target;
} Actor;

Obj *handle_target(Handle *);
void FUN_002fb468(Actor *);
void StandardTarget_v5(void *, Obj *);
void FUN_002fe008(void *, s32);
f32 lib_sqrtf(f32);

static inline V3 *pos_of(void *o)
{
    VEnt *e = (VEnt *)(*(char **)o + 8);
    return (V3 *)e->f((char *)o + e->d);
}

static inline void sub3(V3 *r, V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    r->x = x;
    r->y = y;
    r->z = z;
}

s32 FUN_002fb298(Actor *self)
{
    switch (self->state) {
    case -1:
        return 0;
    case 4: {
        s32 mode = self->mode;

        if (mode == 1) {
            return 1;
        }
        if (mode == 3) {
            if (self->target.p != 0) {
                Obj *o = handle_target(&self->target);
                V3 *to = pos_of(o);
                V3 d;

                sub3(&d, to, pos_of(self));
                if (!(__builtin_sqrtf(d.x * d.x + d.y * d.y) < 120.0f)) {
                    Sub *s = &self->sub;

                    if (s->cur != mode) {
                        FUN_002fb468(self);
                        StandardTarget_v5(self->aim, handle_target(&self->target));
                        FUN_002fe008(self->anim, 1);
                        s->next = mode;
                    }
                    return 0;
                }
            }
        } else if (mode == 0) {
            return 1;
        }
        break;
    }
    }
    return 1;
}
