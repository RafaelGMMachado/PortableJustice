#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct Obj {
    u8 pad0[0x28];
    s32 f28;            /* 0x28 */
    void *vt;           /* 0x2C */
    u8 pad30[0x40 - 0x30];
    u8 m40[0x58 - 0x40];
    s32 f58;            /* 0x58 */
    u16 f5C;            /* 0x5C */
    u8 pad5E[2];
    u8 f60;             /* 0x60 */
    u8 f61;             /* 0x61 */
    u8 f62;             /* 0x62 */
    u8 pad63;
    u16 f64;            /* 0x64 */
    u16 f66;
    u16 f68;
    u16 f6A;            /* 0x6A */
    u8 pad6C[0x78 - 0x6C];
    s32 f78;            /* 0x78 */
    f32 f7C;            /* 0x7C */
    u64 f80;            /* 0x80 */
    u64 f88;            /* 0x88 */
    s32 f90;            /* 0x90 */
    s32 f94;
    s32 f98;
    s32 f9C;
    s32 fA0;            /* 0xA0 */
} Obj;

extern void FCharacter_construct(Obj *, s32, u16);
extern void FUN_00329640(void *);
extern s8 D_003C80C8[];

Obj *FTextField_construct(Obj *self, s32 id) {
    FCharacter_construct(self, 5, id);
    self->vt = D_003C80C8;
    FUN_00329640(self->m40);
    self->f28 = 0;
    self->f58 = 0;
    self->f5C = 0;
    self->f62 = 0;
    self->f64 = 0;
    self->f66 = 0;
    self->f68 = 0;
    self->f6A = 0;
    self->f60 = 0;
    self->f61 = 0;
    self->f7C = -1.0f;
    self->f80 = 0xFF000000;
    self->f78 = 0;
    self->f88 = 0xFF000000;
    self->f90 = 0;
    self->f94 = 0;
    self->f9C = 0;
    self->f98 = 0;
    self->fA0 = 0;
    return self;
}
