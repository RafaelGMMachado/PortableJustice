#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 pad; void *(*f)(void *); } VEnt;
typedef struct Obj { VEnt *vt; char pad4[0x28]; s32 x2C; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Actor {
    VEnt *vt;
    char pad4[0x94 - 4];
    V3 pos;
    char padA0[0xC4 - 0xA0];
    Handle hC4;
    char padC8[0xD8 - 0xC8];
    f32 fD8;
    char padDC[0x11C - 0xDC];
    f32 f11C;
    char pad120[0x13C - 0x120];
    s32 x13C;
    char pad140[0x14C - 0x140];
    Handle h14C;
    char pad150[0x17C - 0x150];
    s32 flags;
} Actor;

Obj *handle_target(Handle *);
s32 FUN_001c76f0(s32);
s32 lib_strcasecmp(s32, char *);
void handle_set(Handle *, Obj *);
extern char D_003D88F0[];

static inline V3 *pos_of(void *o)
{
    VEnt *e = (VEnt *)(*(char **)o + 8);
    return (V3 *)e->f((char *)o + e->d);
}

static inline void sub3(V3 *r, V3 *a, V3 *b)
{
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;
    f32 x = a->x - b->x;
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void sub3a(V3 *r, V3 *a, V3 *b)
{
    f32 my = b->y;
    f32 mz = b->z;
    f32 mx = b->x;
    f32 x = a->x - mx;
    f32 y = a->y - my;
    f32 z = a->z - mz;
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline f32 dot3(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline s32 valid(Handle *h)
{
    return h->p != 0;
}

s32 FUN_001e2288(Actor *self)
{
    if (FUN_001c76f0(self->x13C))
        return 0;
    if (valid(&self->h14C) && valid(&self->hC4)) {
        if (self->f11C < self->fD8)
            return 0;
        if (lib_strcasecmp(handle_target(&self->hC4)->x2C, D_003D88F0)) {
            V3 *me = &self->pos;
            V3 a, b;

            sub3a(&a, pos_of(handle_target(&self->hC4)), me);
            sub3(&b, pos_of(handle_target(&self->h14C)), me);
            if (!(dot3(&a, &b) <= 0.01f)) {
                handle_set(&self->h14C, handle_target(&self->hC4));
                self->flags = (self->flags & ~0x1E) | 0xD;
                return 1;
            }
        }
    }
    return 0;
}
