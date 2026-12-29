#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { char pad[160]; } Sub;

typedef struct {
    char pad000[0x2C];
    /* 0x02C */ void *vtbl;
    /* 0x030 */ s32 f30;
    /* 0x034 */ s32 f34;
    /* 0x038 */ s32 f38;
    /* 0x03C */ s32 f3C;
    /* 0x040 */ s32 f40;
    /* 0x044 */ s32 f44;
    /* 0x048 */ s32 f48;
    /* 0x04C */ s32 f4C;
    /* 0x050 */ s16 f50;
    /* 0x052 */ s16 f52;
    char pad054[4];
    /* 0x058 */ u64 f58;
    /* 0x060 */ u64 f60;
    /* 0x068 */ u64 f68;
    /* 0x070 */ u64 f70;
    char pad078[0x10];
    /* 0x088 */ Sub a;
    /* 0x128 */ Sub b;
    /* 0x1C8 */ Sub *cur;
    /* 0x1CC */ s32 f1CC;
    /* 0x1D0 */ s32 f1D0;
} Obj;

extern char D_003C7CA8[];

extern void FCharacter_construct(Obj *, s32, s32);
extern void FShape_construct(Sub *, s32);

Obj *FMorph_construct(Obj *self, u16 id)
{
    FCharacter_construct(self, 1, id);
    self->vtbl = D_003C7CA8;
    FShape_construct(&self->a, 0);
    FShape_construct(&self->b, 0);
    self->f50 = 0;
    self->f60 = 0xFF000000;
    self->f58 = 0xFF000000;
    self->f52 = 0;
    self->f70 = 0xFF000000;
    self->f30 = 0;
    self->f34 = 0;
    self->f38 = 0;
    self->f48 = 0;
    self->f4C = 0;
    self->f68 = 0xFF000000;
    self->cur = &self->a;
    self->f1CC = 0;
    self->f1D0 = 0;
    self->f3C = 0;
    self->f40 = 0;
    self->f44 = 0;
    return self;
}
