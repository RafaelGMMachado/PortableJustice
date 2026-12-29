/* Construtor: base FUN_0011b358, liga/limpa bits de +0xC e resolve 5 handles. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    /* 0x000 */ u8 pad0[0x260];
    /* 0x260 */ void **unk260;
} Actor12F128;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ void *vtbl;
    /* 0x0C */ u8 flags;
    /* 0x0D */ u8 padD[3];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ void *items[5];
} Obj12F128;

void Effect_construct(Obj12F128 *self, Actor12F128 *actor);  /* extern */
void *lump_get_entry(void *mgr, s32 id, s32 arg2);         /* extern */
extern s32 D_003A5490[];
extern s32 D_003B3D18[];

Obj12F128 *EffectFlashBlock_construct(Obj12F128 *self, Actor12F128 *actor) {
    s32 i;

    Effect_construct(self, actor);
    self->vtbl = D_003B3D18;
    self->unk10 = 0;
    self->flags |= 1;
    self->flags &= 0xF1;
    for (i = 0; i < 5; i++) {
        self->items[i] = lump_get_entry(*actor->unk260, D_003A5490[i], 1);
    }
    return self;
}
