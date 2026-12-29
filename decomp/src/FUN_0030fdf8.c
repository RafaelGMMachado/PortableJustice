/* Liga o movimento do chefe e toca a animação se preciso (nomes são hipóteses). */
#include "../include/common.h"


typedef struct Self {
    char pad0[0x94];
    s32 f94;
    s32 f98;
    char pad9C[0xA8 - 0x9C];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
} Self;

extern s32 D_003FABF8;
extern char D_003EB228[];
#ifdef __mips__
extern s32 FUN_0010d9d8(s32, f32, char *, f32, s32, f32, s32);
#else
extern s32 FUN_0010d9d8(s32, char *, s32, s32, f32, f32, f32);
#endif

void FUN_0030fdf8(Self *self)
{
    self->f94 = 0;
    self->f98 = 1;
    if (self->fAC == 0)
#ifdef __mips__
        FUN_0010d9d8(D_003FABF8, 0.5f, D_003EB228, 4.5f, 1, 240.0f, self->fB0);
#else
        FUN_0010d9d8(D_003FABF8, D_003EB228, 1, self->fB0, 0.5f, 4.5f, 240.0f);
#endif
    self->fB0 = 1;
    self->fA8 = 1;
    self->fB4 = 1;
}
