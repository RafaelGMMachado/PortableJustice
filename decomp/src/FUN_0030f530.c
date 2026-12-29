#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

struct VEnt { short delta; short index; void *(*fn)(); };

extern char D_003EB020[];
extern char D_003EB040[];
extern void *lump_get_entry(void *, void *, int);
extern void FUN_00106a88(f32, void *, void *, int);

void WMLeaderStateShocked_v2(void ***arg0)
{
    void **s0;
    void **v1;
    void **r1;
    void **r2;
    void **r3;

    s0 = lump_get_entry(D_003EB020, D_003EB040, 1);
    v1 = *arg0;
    r1 = ((struct VEnt *)*v1)[36].fn((char *)v1 + ((struct VEnt *)*v1)[36].delta);
    r2 = ((struct VEnt *)*r1)[8].fn((char *)r1 + ((struct VEnt *)*r1)[8].delta);
    r3 = ((struct VEnt *)*r2)[11].fn((char *)r2 + ((struct VEnt *)*r2)[11].delta);
    FUN_00106a88(0.20000000298023224f, r3, s0, 0x0);
}
