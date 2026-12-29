#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void *(*fn)(void *); };
struct VGet { s16 delta; s16 index; void *(*fn)(void *, void *); };
struct VDel { s16 delta; s16 index; void (*fn)(void *, s32); };
struct Res__FUN_00313958 { char pad0[8]; struct VDel *vt; };
struct Obj__FUN_00313958 {
    struct VEnt *vt;
    char pad4[0x4A8];
    s32 f4ac;
    s32 f4b0;
    char pad4b4[4];
    s32 f4b8;
};
void *EffectLoopedSound_type(void);
void FUN_002cb4d0(void *);
void FUN_002caaf0(void *, s32);

void FUN_00313958(struct Obj__FUN_00313958 *self)
{
    void *s = self->vt[42].fn((char *)self + self->vt[42].delta);
    struct VGet *e = (struct VGet *)*(void **)s + 4;
    char *this_ = (char *)s + e->delta;
    struct Res__FUN_00313958 *r = e->fn(this_, EffectLoopedSound_type());

    if (r)
        r->vt[21].fn((char *)r + r->vt[21].delta, 3);
    self->f4ac = self->f4b0;
    self->f4b0 = 0;
    self->f4b8 = 0;
    FUN_002cb4d0(self);
    FUN_002caaf0(self, -1);
}
