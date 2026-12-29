/* Construtor derivado: base FUN_0012e1d0; guarda 2 floats, 2 s16 e escala 1.0. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ void *vtbl;
    /* 0x0C */ u8 padC[0x14];
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
} Obj12E5D8;

#ifdef __mips__
void EffectRegenerate_construct(Obj12E5D8 *self, void *arg1, s16 arg2, s16 arg3, f32 x, f32 y, f32 z);  /* extern */
#else
void EffectRegenerate_construct(Obj12E5D8 *self, void *arg1, f32 x, f32 y, f32 z, s16 arg2, s16 arg3);  /* extern */
#endif
extern s32 D_003B3E88[];

Obj12E5D8 *EffectPlayerRegenerate_construct(Obj12E5D8 *self, void *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5,
                        f32 x, f32 y, f32 f20, f32 f24, f32 z) {
#ifdef __mips__
    EffectRegenerate_construct(self, arg1, arg2, arg3, x, y, z);
#else
    EffectRegenerate_construct(self, arg1, x, y, z, arg2, arg3);
#endif
    self->vtbl = D_003B3E88;
    self->unk20 = f20;
    self->unk24 = f24;
    self->unk2A = arg4;
    self->unk2C = arg5;
    self->unk28 = 0;
    self->unk30 = 1.0f;
    self->unk34 = 1.0f;
    return self;
}
