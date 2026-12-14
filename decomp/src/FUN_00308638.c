typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

struct VEnt { short delta; short index; void *(*fn)(); };

extern char D_003EA070[];
extern char D_003EA080[];
extern void *FUN_00176f38(void *, void *, int);
extern void FUN_00106a88(void *, void *, int, f32);

void FUN_00308638(void ***arg0)
{
    void **s0;
    void **v1;
    void **r1;
    void **r2;
    void **r3;

    s0 = FUN_00176f38(D_003EA070, D_003EA080, 1);
    v1 = *arg0;
    r1 = ((struct VEnt *)*v1)[36].fn((char *)v1 + ((struct VEnt *)*v1)[36].delta);
    r2 = ((struct VEnt *)*r1)[8].fn((char *)r1 + ((struct VEnt *)*r1)[8].delta);
    r3 = ((struct VEnt *)*r2)[11].fn((char *)r2 + ((struct VEnt *)*r2)[11].delta);
    FUN_00106a88(r3, s0, 0x803, 0.1f);
}
