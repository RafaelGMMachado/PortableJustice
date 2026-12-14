typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern unsigned char D_1FC0000[];

void FUN_00147e28(void)
{
    s32 i;
    s32 value;
    u8 *base;

    i = 0;
    base = D_1FC0000;

    do
    {
        value = *(base + i);

        i++;

        if (value != 0xA5)
        {
            *(s32 *)0 = 0;
        }

    } while (i < 0x1400);
}
