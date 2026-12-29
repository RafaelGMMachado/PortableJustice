
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct O__FUN_002ca6c8
{
    u8 pad[0x784];
    s32 unk784;
};

struct O__FUN_002ca6c8 *FUN_002ca6c8(void *arg0);
s32 FUN_002cb948(void *arg0);

s32 FUN_002cc2a0(void *arg0)
{
    s32 temp_v1;

    if (FUN_002cb948(arg0) != 0)
    {
        temp_v1 = FUN_002ca6c8(arg0)->unk784;

        if (temp_v1 < 6)
        {
            if (temp_v1 >= 3)
            {
                return 1;
            }
        }
    }

    return 0;
}
