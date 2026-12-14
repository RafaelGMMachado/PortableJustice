typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_0016ba80(char *a0, int a1);

void FUN_00321478(void *arg0, s32 arg1)
{
    u8 *new_var;
    s8 *temp_a0;
    s32 new_var2;
    s8 **temp_s0;

    if (*((s32 *)((char *)arg0 + 0xA0)) != 0)
    {
        new_var2 = arg1 * 4;
        new_var = ((u8 *)arg0) + 0x98;

        temp_s0 = (s8 **)(new_var + new_var2);

        temp_a0 = *temp_s0;

        if (temp_a0 != 0)
        {
            FUN_0016ba80((char *)temp_a0, 0);
            *temp_s0 = 0;
        }
    }
}
