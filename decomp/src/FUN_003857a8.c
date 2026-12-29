#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Vec {
    void *data;  /* 0x00 */
    s32 count;   /* 0x04 */
    s32 cap;     /* 0x08 */
    s16 unkC;    /* 0x0C */
    u8 padE[2];
    void *vtbl;  /* 0x10 */
};

extern u8 D_003B60A8[];
extern s32 D_003CD8E8[];
extern void *FUN_0017b478(s32, s32 *);

struct Vec *DArray_DataTable_construct(struct Vec *self) {
    self->count = 0;
    self->unkC = 0;
    self->cap = 30;
    self->vtbl = D_003B60A8;
    self->data = FUN_0017b478(30 * 4, D_003CD8E8);
    return self;
}
