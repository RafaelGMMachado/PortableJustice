typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct FUN_00385140_Struct
{
    s32 unk0;       /* 0x00 */
    u32 unk4;       /* 0x04 */
    s32 unk8;       /* 0x08 */
};

s32 FUN_0017b4b8(s32 arg0, s32 arg1);

void FUN_00385320(
    struct FUN_00385140_Struct *arg0,
    s32 arg1
)
{
    s32 temp_a0;

    arg0->unk8 = arg1;

    arg0->unk0 = FUN_0017b4b8(
        arg0->unk0,
        arg1 * 48
    );

    temp_a0 = arg0->unk8;

    if ((u32)temp_a0 < arg0->unk4)
    {
        arg0->unk4 = (u32)temp_a0;
    }
}
