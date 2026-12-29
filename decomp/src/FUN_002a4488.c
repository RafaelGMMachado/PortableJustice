#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef void *(*GetFn)(void *);
typedef void (*MsgFn)(void *, V3 *);
typedef f32 (*FloatFn)(void *);
typedef void (*SetFn)(void *, f32);

typedef struct Self {
    VEnt *vt;          /* 0x0 */
    u8 pad4[0x28];
    char *name;        /* 0x2C */
    u8 pad30[0x144];
    s32 f174;          /* 0x174 */
} Self;

extern char D_003F9928[];
extern s32 lib_strcasecmp(char *, char *);
extern void Breakable_v30(Self *, V3 *);

static inline Base *get_a(Self *o)
{
    VEnt *e = &o->vt[42];
    return (Base *)((GetFn)e->f)((u8 *)o + e->d);
}

static inline Base *get_b(Self *o)
{
    VEnt *e = &o->vt[41];
    return (Base *)((GetFn)e->f)((u8 *)o + e->d);
}

static inline void send(Base *o, V3 *m)
{
    VEnt *e = &o->vt[9];
    ((MsgFn)e->f)((u8 *)o + e->d, m);
}

static inline f32 height(Base *o)
{
    VEnt *e = &o->vt[11];
    return ((FloatFn)e->f)((u8 *)o + e->d);
}

void SimpleAnimatedObject_v30(Self *self, V3 *msg)
{
    if (self->f174 != 0) {
        if (lib_strcasecmp(self->name, D_003F9928) == 0) {
            Base *b;
            VEnt *e;
            u8 *t;

            send(get_a(self), msg);
            b = get_b(self);
            e = &b->vt[10];
            t = (u8 *)b + e->d;
            ((SetFn)e->f)(t, height(get_b(self)) - msg->z);
        } else {
            Breakable_v30(self, msg);
        }
    }
}
