#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 a[8]; s32 b; } V3__FUN_0013fa40;
struct Obj__FUN_0013fa40 {
    char pad0[0xC];
    s32 fc;
    s32 f10;
    char name[0x20];
    char name2[0x20];
    V3__FUN_0013fa40 pos;
};
struct Flag__FUN_0013fa40 { s32 n; };
extern struct Flag__FUN_0013fa40 D_003F6ECC;
void *lump_get_entry(void *, void *, s32);
s32 FUN_001a43f8(void *, s32, f32);
s32 FUN_001a4640(void *, V3__FUN_0013fa40 *, f32);
void FUN_001a36b8(s32);

s32 EffectLoopedSound_v2(struct Obj__FUN_0013fa40 *self)
{
    if (self->f10 == -1 && D_003F6ECC.n == 0) {
        void *h = lump_get_entry(self->name, self->name2, 1);
        if (self->fc) {
            self->f10 = FUN_001a43f8(h, 0, 1.0f);
        } else {
            V3__FUN_0013fa40 v = self->pos;
            self->f10 = FUN_001a4640(h, &v, 1.0f);
        }
        FUN_001a36b8(self->f10);
    }
    return 1;
}
