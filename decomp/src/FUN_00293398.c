#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

struct Self {
    void *f0;
    char p4[0x18];
    s32 f1C;
};

extern char D_006C9F18[];
extern char D_006C9F70[];
extern char D_006C9FC8[];
extern char D_003E47B8[];
extern char D_003E4810[];

extern void FUN_00155c80(BYREF(V3), f32, void *, void *, void *, s32);
extern void *FUN_0017b380(s32);
extern void LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a4038(s32);

void BullseyeEffect_v5(struct Self *self, V3 *src)
{
    V3 v;
    void *o;

    v = *src;
    FUN_00155c80(BYREF_ARG(v), 5.0f, D_006C9F18, D_006C9F70, D_006C9FC8, 0);
    o = FUN_0017b380(0xC8);
    v = *src;
    LightEffect_construct(o, &v, 0, 0, -255.0f, -255.0f, -255.0f, -16.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                 300.0f, 288.0f, 1.0f, 0.2f);
    FUN_001a43f8(lump_get_entry(D_003E47B8, D_003E4810, 1), self->f0, 1.0f);
    FUN_001a4038(self->f1C);
}
