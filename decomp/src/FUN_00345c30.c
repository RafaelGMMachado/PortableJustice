#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct FUN_00345c30_Context
{
    s32 unk00;
    void *unk04;
};

extern char D_003EF490;

void __user_type_info_construct(
    struct FUN_00345c30_Context *arg0,
    s32 arg1
)
{
    if (arg0 != 0)
    {
        arg0->unk00 = arg1;
        arg0->unk04 = &D_003EF490;
    }
}
