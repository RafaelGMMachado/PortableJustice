#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));
struct VEnt { short delta; short index; void *fn; };
typedef struct { f32 x, y, z; } V3;
struct Obj { struct VEnt *vt; char pad[0x24]; char f28[4]; };
typedef V3 *(*Fn0)(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00174bc8(void *, void *, void *);
extern s32 D_005CE970[][120];
extern s32 D_005DCA70[][120];
extern s32 D_003FAF60;

void FUN_00182440(struct Obj *self)
{
    struct VEnt *e;
    char *th;
    s32 x, y;
    void *dst;

    e = self->vt;
    th = (char *)self + e[1].delta;
    x = ((s32)((V3 *)((Fn0)e[1].fn)(th))->x + 0x3C00) >> 8;
    e = self->vt;
    th = (char *)self + e[1].delta;
    y = ((s32)((V3 *)((Fn0)e[1].fn)(th))->y + 0x3C00) >> 8;
    if (!(actor_get_flags(self) & 0x200000) && x >= 0 && x < 0x78 && y >= 0 && y < 0x78) {
        if (actor_get_flags(self) & 0x8000)
            dst = &D_005DCA70[y][x];
        else
            dst = &D_005CE970[y][x];
    } else {
        dst = &D_003FAF60;
    }
    FUN_00174bc8(dst, self->f28, self);
}
