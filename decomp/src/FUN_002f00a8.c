/* Entra no estado 6: zera os contadores, desenha o efeito e troca a animação. */
#include "../include/common.h"

typedef struct Self {
    char pad0[0x48C];
    s32 state;
    s32 f490;
    char pad494[0x4B4 - 0x494];
    f32 f4b4;
    s32 f4b8;
} Self;

extern char D_006CC860[];
extern char D_003E8970[];
extern void FUN_0018b530(char *who, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, f32 x, f32 y, f32 z,
                         s32 h, s32 i, s32 j, s32 k, s32 l);
extern void FUN_002caaf0(Self *, s32);
extern void FUN_002cae10(Self *, char *);

void FUN_002f00a8(Self *self)
{
    self->f4b4 = 0.0f;
    self->f4b8 = 0;
    self->f490 = 0;
    self->state = 6;
    FUN_0018b530(D_006CC860, 0x41, 0x41, 0xFF, 0x28, 0x64, 0xC8, 0xC8, 40.0f, 150.0f, self->f4b4,
                 0, 1, 1, 6, 0);
    FUN_002caaf0(self, -1);
    FUN_002cae10(self, D_003E8970);
}
