#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

struct Vec3 { f32 x; f32 y; f32 z; };
struct VEntS { short delta; short index; s32 (*fn)(); };
struct Self {
    char pad0[0x10];
    void **obj;
    char pad1[0x20];
    struct Vec3 v;
    s16 s40;
};

extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

void FUN_00231818(struct Self *arg0)
{
    struct Vec3 *s1;
    struct Vec3 tmp;
    void **obj;
    s32 r;
    u32 bits;
    f32 sum;
    f32 var;
    f32 arg;
    s32 k;
    f32 scale;

    s1 = &arg0->v;
    obj = arg0->obj;
    r = ((struct VEntS *)*obj)[3].fn((char *)obj + ((struct VEntS *)*obj)[3].delta);
    arg0->s40 = r;
    arg0->v.x = FUN_00142c98((s16) r);
    arg0->v.y = FUN_00142d50(arg0->s40);
    arg0->v.z = 0.0f;
    sum = arg0->v.x * arg0->v.x + s1->y * s1->y + s1->z * s1->z;
    bits = *(u32 *)&sum;
    var = (f32) bits;
    arg = var * -0.5f + 1.5973587e9f;
    k = lib_fixunssfsi(arg);
    scale = *(f32 *)&k;
    s1->x = s1->x * scale;
    s1->y = s1->y * scale;
    s1->z = s1->z * scale;
    tmp = *s1;
}
