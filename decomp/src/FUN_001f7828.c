#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *fn; };
typedef struct { f32 x, y, z; } V3;
typedef struct { s32 a, b; } P2;
struct Obj { struct VEnt *vt; char pad[0x8C]; char f90[0x28]; V3 fB8; s32 fC4; };
asm(".extern D_003F736C, 4");
extern s32 D_003F736C;
typedef V3 *(*Fn0)(void *);
typedef void (*Fn1)(void *, V3 *);
extern void FUN_00182110(void *);
extern void FUN_00106c80(void *, V3 *, P2 *, s32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

void Power_Flyer_v23(struct Obj *self)
{
    struct VEnt *e;
    V3 pos;
    P2 z;
    V3 v;
    char *s0;
    s32 c = self->fC4;
    if (c == 0 || (c != -1 && D_003F736C - c >= 3)) {
        FUN_00182110(self);
        return;
    }
    if (c == -1)
        self->fC4 = 0;
    pos = *((Fn0)self->vt[1].fn)((char *)self + self->vt[1].delta);
    z.a = 0;
    z.b = 0;
    FUN_00106c80((char *)self + 0x90, &pos, &z, 0);
    e = &self->vt[2];
    s0 = (char *)self + e->delta;
    v3_add(&v, ((Fn0)self->vt[1].fn)((char *)self + self->vt[1].delta), &self->fB8);
    ((Fn1)e->fn)(s0, &v);
}
