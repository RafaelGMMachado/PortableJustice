#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 pad; V3 *(*f)(void *); } VEnt;
typedef struct VTbl { u8 pad[8]; VEnt e; } VTbl;
typedef struct Obj { VTbl *vt; } Obj;

s32 Player1_v28(Obj *self, f32 *out) {
    V3 v = *self->vt->e.f((u8 *) self + self->vt->e.d);
    f32 *p = out;
    asm("" : "=r"(out) : "0"(out)); /* impede o cse de dobrar (out + 1) - p em 4 */
    *out++ = v.z;
    return (u8 *) out - (u8 *) p;
}
