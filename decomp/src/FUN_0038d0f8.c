
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_0017c7e8(s8 *arg0);
void FUN_00108510(char *a0, int a1);

void FUN_0038d0f8(s8 *arg0, s32 arg1)
{
    FUN_00108510((char *)arg0, 2);

    if (arg1 & 1)
    {
        FUN_0017c7e8(arg0);
    }
}
