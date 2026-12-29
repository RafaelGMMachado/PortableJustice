#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

asm(".extern D_003FBC8C, 4");
struct VEnt { s16 delta; s16 index; s32 (*fn)(void *); };
struct Src__FUN_002e5370 { struct VEnt *vt; };
struct Obj__FUN_002e5370 { char pad0[0x49C]; s32 f49c; };
extern f32 D_003FBC8C;
s32 FUN_00259e60(void *, f32, f32, f32, f32);
void ScriptActor_v26(void *, s32, void *);

void boss_FlyingHead_v26(struct Obj__FUN_002e5370 *self, s32 flags, struct Src__FUN_002e5370 *src)
{
    if ((flags & 2) && src) {
        if (src->vt[19].fn((char *)src + src->vt[19].delta) & 8) {
            if (FUN_00259e60(self, D_003FBC8C * 0.5f, 360.0f, 7.0f, 25.0f))
                self->f49c = 1;
        }
    }
    ScriptActor_v26(self, flags, src);
}
