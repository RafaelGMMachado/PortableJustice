typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct Ram_D_003A5CE0
{
    u8 f0;              /* +0x00: locked */
    u8 f1;              /* +0x01: skins owned */
    u8 f2;              /* +0x02: newest skin */
    u8 f3;              /* +0x03: level */
    u8 f4;              /* +0x04: power points */

    u8 pad5[0x3];

    f32 f8;
    f32 fC;
    f32 f10;

    u8 pad14[0x64];
};

extern struct Ram_D_003A5CE0 D_003A5CE0[];

s32 FUN_001c0338(s32 arg0, u8 arg1)
{
    s32 result;
    s32 mask;
    s32 value;

    if (arg1 == 0)
    {
        return 1;
    }

    mask = 1 << (arg1 + 4);

    value = D_003A5CE0[arg0].f1 & mask;

    result = 1;

    if (value == 0)
    {
        result = 0;
    }

    return result;
}
