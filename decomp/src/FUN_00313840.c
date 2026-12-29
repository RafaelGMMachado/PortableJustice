#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32; typedef float f32;

struct VEnt { s16 delta; s16 index; s32 (*fn)(void *); };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct Self {
    char pad0[0x48C];
    s32 f48C;
    char pad490[0x4B4 - 0x490];
    s32 f4B4;
} Self;

extern char D_003EB440[];
asm(".extern D_003FBED4, 4");
extern f32 D_003FBED4;

s32 FUN_00259e60(Self *, f32, f32, f32, f32);
unsigned char FUN_002cb438(Self *);
void FUN_002cae10(Self *, char *);
void ScriptActor_v26(Self *, s32, Obj *);

void boss_Doomsday_v26(Self *self, s32 a1, Obj *o)
{
    if (self->f4B4 != 4 && self->f48C == 0 && o != 0 &&
        (o->vt[19].fn((char *)o + o->vt[19].delta) & 8) != 0) {
        if (FUN_00259e60(self, D_003FBED4, 100.0f, 12.0f, 36.0f) != 0) {
            if (FUN_002cb438(self) != 0x13) {
                FUN_002cae10(self, D_003EB440);
            }
        }
    }
    ScriptActor_v26(self, a1, o);
}
