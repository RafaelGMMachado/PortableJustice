#include "../include/common.h"

typedef struct {
    char pad000[0x490];
    s32 timer;
    char pad494[0x28];
    s32 count;
} Obj;

extern f32 FUN_002ca018(void *, u32);
extern void FUN_002ca790(void *, s32, s32);
extern s32 FUN_002ca338(void *);
extern u32 FUN_00188c60(void *);
extern void FUN_002cb3a8(void *, s32);
extern void FUN_002f1528(void *, s32);
typedef struct { s32 v; } Last;
extern Last D_003F9C28;
extern f32 D_003FBD04;
asm(".extern D_003F9C28, 4");

void FUN_002f1a10(Obj *self)
{
    s32 hi;

    if (D_003FBD04 < FUN_002ca018(self, 3)) {
        FUN_002ca790(self, 3, 0);
    } else if (FUN_002ca338(self) < 0x28 && self->timer >= 0x2D) {
        s32 k = (D_003F9C28.v + (s32)(FUN_00188c60(self) & 1) + 1) % 3;

        FUN_002cb3a8(self, k);
        D_003F9C28.v = k;
        self->timer = 0;
        self->count++;
        if (self->count >= (s32)(FUN_00188c60(self) % 3U + 1))
            FUN_002f1528(self, 1);
    }
    hi = 0x96;
    if (self->timer > hi)
        FUN_002f1528(self, 1);
}
