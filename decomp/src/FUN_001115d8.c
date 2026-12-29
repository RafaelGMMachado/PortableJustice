#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003F6E60[], D_003C9C38[];
extern void FUN_00110d68(void *, s32);
extern void FUN_00110da8(void *);
extern void FUN_00110e08(void *);
extern void FUN_00110d88(void *, s32);
extern void FUN_00111260(void *, s32);
extern void FUN_001110e8(void *, s32, s32);
extern void FUN_001111e0(void *, s32);
extern void FUN_00119820(void);
extern void FUN_00110c68(void *, s32);
extern void FUN_00110c88(void *, s32);
extern void FUN_00110d30(void *, s32);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_001a43f8(void *, s32, f32);

void FUN_001115d8(void *arg0, u32 arg1)
{
    void *o;
    switch (arg1) {
    case 0: FUN_00110d68(arg0, 1); break;
    case 1: FUN_00110da8(arg0); break;
    case 2: FUN_00110e08(arg0); break;
    case 3: FUN_00110d88(arg0, 1); break;
    case 4: FUN_00111260(arg0, 0x14); break;
    case 5: FUN_001110e8(arg0, 6, 3); break;
    case 6: FUN_001111e0(arg0, 5); break;
    case 7: FUN_00119820(); break;
    case 8: FUN_00110c68(arg0, 1); break;
    case 9: FUN_00110c88(arg0, 1); break;
    case 10: FUN_00110d30(arg0, 1); break;
    }
    o = lump_get_entry(D_003F6E60, D_003C9C38, 1);
    if (o != 0)
        FUN_001a43f8(o, 0, 1.0f);
}
