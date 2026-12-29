/* FUN_002eb3b0: destrutor (g++ 2.95, hipotese): solta os recursos de +0x578 e +0x57C[3], o objeto de +0x4EC, chama o da base e libera com o bit 0. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef int s32;

extern char D_003C4BF0[];
extern s32 D_003F7AE0;

struct Sub { u8 p0[0x52C]; s32 f52C; };
struct Self {
    char *vtbl;
    u8 p4[0x4E8];
    struct Sub *sub;
    u8 p4F0[0x88];
    s32 res;
    s32 resv[3];
};

extern void FUN_001a4038(s32);
extern void FUN_00170c10(s32, s32);
extern void ScriptActor_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

void boss_KillerFrost_destroy(struct Self *self, s32 flags)
{
    s32 i;

    self->vtbl = D_003C4BF0;
    if (self->res != -1)
        FUN_001a4038(self->res);
    for (i = 0; i < 3; i++) {
        if (self->resv[i] != -1)
            FUN_001a4038(self->resv[i]);
    }
    FUN_00170c10(D_003F7AE0, self->sub->f52C);
    self->sub = 0;
    ScriptActor_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
