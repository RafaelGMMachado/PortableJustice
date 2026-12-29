/* Construtor derivado: base FUN_00327ac8 (tipo 4), membro em +0x40 com construtor próprio. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    u8 pad0[0x18];
} Member33D388;

typedef struct {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ void *vtbl;
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ Member33D388 m;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ u32 color;
} Obj33D388;

void FCharacter_construct(Obj33D388 *self, s32 type, u16 arg2);   /* extern */
void FUN_00329640(Member33D388 *m);                       /* extern */
void FUN_00329670(Member33D388 *m);                       /* extern */
extern s32 D_003C7FC0[];

Obj33D388 *FText_construct(Obj33D388 *self, u16 arg1) {
    FCharacter_construct(self, 4, arg1);
    self->vtbl = D_003C7FC0;
    FUN_00329640(&self->m);
    self->unk58 = 0;
    self->unk28 = 0;
    self->color = 0x80808080;
    FUN_00329670(&self->m);
    return self;
}
