
#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct O__FUN_003941d8
{
    char *vt;
};

extern char D_003C31B8;

struct O__FUN_003941d8 *IBehavior_construct_003941d8(
    struct O__FUN_003941d8 *a0
);

s32 StandardSteering_construct_002b63a0(
    struct O__FUN_003941d8 *a0,
    s32 a1
);

s32 StandardAnimation_construct(
    struct O__FUN_003941d8 *a0
);

struct O__FUN_003941d8 *SimpleBehavior_construct(
    struct O__FUN_003941d8 *arg0,
    s32 arg1
)
{
    IBehavior_construct_003941d8(arg0);

    arg0->vt = &D_003C31B8;

    StandardAnimation_construct(
        (struct O__FUN_003941d8 *)((char *)arg0 + 8)
    );

    StandardSteering_construct_002b63a0(
        (struct O__FUN_003941d8 *)((char *)arg0 + 0x124),
        arg1
    );

    return arg0;
}
