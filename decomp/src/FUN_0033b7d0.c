#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    /* 0x00 */ char pad0[0x28];
    /* 0x28 */ void *p28;
    /* 0x2C */ void *vt;
    /* 0x30 */ u8 f30;
    /* 0x34 */ s32 f34;
    /* 0x38 */ s32 f38;
    /* 0x3C */ s32 f3C;
    /* 0x40 */ s64 c40;
    /* 0x48 */ s64 c48;
    /* 0x50 */ s32 f50;
    /* 0x54 */ s16 f54;
    /* 0x58 */ s64 c58;
    /* 0x60 */ char pad60[0x10];
    /* 0x70 */ s32 f70;
    /* 0x74 */ s32 f74;
    /* 0x78 */ s32 f78;
    /* 0x7C */ s32 f7C;
    /* 0x80 */ char pad80[0x10];
    /* 0x90 */ s32 f90;
    /* 0x94 */ s32 f94;
    /* 0x98 */ s32 f98;
    /* 0x9C */ s32 f9C;
} Self;

extern char D_003C7DB0[];
extern void FCharacter_construct(void *, s32, s32);

Self *FShape_construct(Self *self, s32 arg1) {
    s64 c;

    FCharacter_construct(self, 0, arg1 & 0xFFFF);
    c = (s64)0xFF00 << 16;
    self->f50 = 0;
    self->f34 = 0;
    self->vt = D_003C7DB0;
    self->f38 = 0;
    self->f54 = 1;
    self->c40 = c;
    self->c48 = c;
    self->f30 = 0;
    self->f70 = 0;
    self->f74 = 0;
    self->f78 = 0;
    self->f7C = 0;
    self->f90 = 0;
    self->f94 = 0;
    self->c58 = c;
    self->f98 = 0;
    self->f9C = 0;
    self->p28 = 0;
    return self;
}
