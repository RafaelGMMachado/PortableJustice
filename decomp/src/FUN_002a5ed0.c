#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

struct VEnt { s16 delta; s16 index; void *(*fn)(void *); };
struct VFlt { s16 delta; s16 index; f32 (*fn)(void *); };
struct Obj__FUN_002a5ed0 {
    struct VEnt *vt;
    char pad4[0x170];
    s32 f174;
};

void Breakable_v30(void *, void *);
s64 actor_get_flags(void *);
void FUN_00188fd0(void *, s64);
void FUN_00182110(void *);

static inline f32 health(struct Obj__FUN_002a5ed0 *o)
{
    void *s = o->vt[41].fn((char *)o + o->vt[41].delta);
    struct VFlt *e = (struct VFlt *)*(void **)s + 11;
    return e->fn((char *)s + e->delta);
}

void TeleportingColumn_v30(struct Obj__FUN_002a5ed0 *self, void *hit)
{
    if (self->f174)
        Breakable_v30(self, hit);
    if ((actor_get_flags(self) & 0x800000) || health(self) <= 0.0f) {
        FUN_00188fd0(self, actor_get_flags(self) | 0x800000);
        FUN_00182110(self);
    }
}
