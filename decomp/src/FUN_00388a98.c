#include "../include/function_names.h"
typedef unsigned char u8; typedef unsigned short u16;
typedef int s32;
typedef struct { char b[8]; } U8x;
struct V { U8x v; s32 x; };
typedef struct Handle { void *p; } Handle;
typedef struct Obj {
    Handle a;
    struct V v;
    Handle b;
    u16 c;
    u8 d, e;
} Obj;

extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);

static inline void h_assign(Handle *dst, Handle *src)
{
    handle_set(dst, handle_target(src));
}

Obj *FUN_00388a98(Obj *self, Obj *o)
{    *(int *)((char *)self + 0x0) = 0;

    h_assign(&self->a, &o->a);
    self->v = o->v;
    *(int *)((char *)self + 0x10) = 0;
    h_assign(&self->b, &o->b);
    self->c = o->c;
    self->d = o->d;
    self->e = o->e;
    return self;
}
