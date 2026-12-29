#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

struct VEnt { short delta; short index; void *(*fn)(); };

extern char D_003EA0E0[];
extern char D_003EA1A8[];
extern void *lump_get_entry(void *, void *, int);
extern void FUN_00106a88(f32, void *, void *, int);

void GuardianPivotState_v1(void ***arg0)
{
    void **s0;
    void **v1;
    void **r1;
    void **r2;
    void **r3;

    s0 = lump_get_entry(D_003EA0E0, D_003EA1A8, 1);
    v1 = *arg0;
    r1 = ((struct VEnt *)*v1)[36].fn((char *)v1 + ((struct VEnt *)*v1)[36].delta);
    r2 = ((struct VEnt *)*r1)[8].fn((char *)r1 + ((struct VEnt *)*r1)[8].delta);
    r3 = ((struct VEnt *)*r2)[11].fn((char *)r2 + ((struct VEnt *)*r2)[11].delta);
    FUN_00106a88(0.1f, r3, s0, 0x803);
}
