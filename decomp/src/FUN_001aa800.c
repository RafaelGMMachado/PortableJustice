
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct R
{
    int a;
    int b4;
    char pad[0x70];
};

extern struct R D_003A5CE0[];

int FUN_001aa800(int i)
{
    return D_003A5CE0[i].b4;
}
