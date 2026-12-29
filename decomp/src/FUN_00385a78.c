#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Obj {
    s32 unk0;       /* 0x00 */
    s32 unk4;
    s32 unk8;
    u8 name[0x19];  /* 0x0C */
    u8 nameEnd;     /* 0x25 */
    u8 pad26[2];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    void *vtbl;     /* 0x38 */
};

extern void lib_strncpy(u8 *, const char *, s32);
extern void FUN_00385858(struct Obj *, s32, s32);
extern u8 D_003B6090[];

struct Obj *HashTable_CellHashKey_GadsQueryResult_construct(struct Obj *self, s32 arg1, const char *name) {
    self->unk0 = 0;
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk28 = 0;
    self->unk2C = 0;
    self->unk30 = 0;
    self->unk34 = 0;
    self->vtbl = D_003B6090;
    lib_strncpy(self->name, name, 0x19);
    self->nameEnd = 0;
    FUN_00385858(self, arg1, 1);
    return self;
}
