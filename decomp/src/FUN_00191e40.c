typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern s32 D_00656C00;

s32 FUN_00191e40(void)
{
    s32 var_a0;

    var_a0 = 0;

    if (D_00656C00 != -1)
    {
    loop_1:
        var_a0 += 1;

        if (var_a0 < 0x20)
        {
            if ((&D_00656C00)[var_a0] != -1)
            {
                goto loop_1;
            }
        }
    }

    return var_a0 != 0x20;
}
