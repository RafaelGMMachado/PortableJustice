typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 {
    s32 v[3];
} V3;

typedef struct Obj {
    u8 pad0[0x498];
    s32 f498;       /* 0x498 */
    u8 pad49C[0x10];
    s32 f4AC;       /* 0x4AC */
    s32 f4B0;       /* 0x4B0 */
    u8 pad4B4[4];
    s32 f4B8;       /* 0x4B8 */
} Obj;

extern char D_003EB468[];
extern char D_003EB480[];
extern char D_003EB498[];
extern char D_003EB4B0[];
extern void FUN_002caaf0(Obj *, s32);
extern void FUN_002cae10(Obj *, char *);
extern void FUN_002cb4d0(Obj *);
extern s32 FUN_002ca5a0(Obj *, V3 *);

void FUN_00313dd0(Obj *self, V3 *arg1)
{
    V3 dir = *arg1;
    s32 a;

    self->f4B8 = 0;
    self->f4AC = self->f4B0;
    self->f4B0 = 9;
    FUN_002cb4d0(self);
    FUN_002caaf0(self, -1);
    a = FUN_002ca5a0(self, &dir);
    if ((u32)(a - 0x1F) >= 0x135)
        FUN_002cae10(self, D_003EB468);
    else if ((u32)(a - 0x1F) < 0x5A)
        FUN_002cae10(self, D_003EB480);
    else if ((u32)(a - 0x78) < 0x5B)
        FUN_002cae10(self, D_003EB498);
    else
        FUN_002cae10(self, D_003EB4B0);
    self->f498 = 1;
}
