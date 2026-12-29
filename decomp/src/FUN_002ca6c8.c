
#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct Q__FUN_0025a298
{
    char p[12];
    int fC;
};

int handle_target(struct Q__FUN_0025a298 **a0);

typedef void **(*MethodFn)(void **);
typedef struct Q__FUN_0025a298 **(*FinalMethodFn)(void **);

int FUN_002ca6c8(void **arg0)
{
    void **temp_v0_2;
    void **temp_v0_3;
    void **temp_v0_4;

    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_v0 = *arg0;

    temp_v0_2 =
        (*(MethodFn *)((char *)temp_v0 + 0x124))(
            (void **)((char *)arg0 +
                *(s16 *)((char *)temp_v0 + 0x120))
        );

    temp_v1 = *temp_v0_2;

    temp_v0_3 =
        (*(MethodFn *)((char *)temp_v1 + 0x4C))(
            (void **)((char *)temp_v0_2 +
                *(s16 *)((char *)temp_v1 + 0x48))
        );

    temp_v1_2 = *temp_v0_3;

    temp_v0_4 =
        (*(MethodFn *)((char *)temp_v1_2 + 0x34))(
            (void **)((char *)temp_v0_3 +
                *(s16 *)((char *)temp_v1_2 + 0x30))
        );

    temp_v1_3 = *temp_v0_4;

    return handle_target(
        (*(FinalMethodFn *)((char *)temp_v1_3 + 0x34))(
            (void **)((char *)temp_v0_4 +
                *(s16 *)((char *)temp_v1_3 + 0x30))
        )
    );
}
