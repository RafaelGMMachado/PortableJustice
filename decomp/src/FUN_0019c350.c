typedef int s32;
typedef float f32;

int FUN_0031c480(void);
float FUN_0031c490(void);

s32 FUN_0019c350(void)
{
    f32 var_f0;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;

    temp_s0 = FUN_0031c480();

    if (((f32)temp_s0 * FUN_0031c490()) >= 0.0f)
    {
        temp_s0_2 = FUN_0031c480();

        var_f0 = ((f32)temp_s0_2 * FUN_0031c490()) + 0.5f;
    }
    else
    {
        temp_s0_3 = FUN_0031c480();

        var_f0 = ((f32)temp_s0_3 * FUN_0031c490()) - 0.5f;
    }

    return (s32)var_f0;
}
