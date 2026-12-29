#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

/* Quinta argumentação recebida em $t0 no ABI utilizado. */
typedef void (*FUN_001a9280_Method)(
    void *receiver,
    s32 arg1,
    void *global_address,
    s32 constant,
    s32 arg2
);

struct FUN_001a9280_Object
{
    u8 pad00[0x20];
    s16 offset;
    u8 pad22[0x02];
    FUN_001a9280_Method method;
};

extern s32 D_0069DFE0;

void StringManagerImpl_v3(
    void **arg0,
    s32 arg1,
    s32 arg2
)
{
    struct FUN_001a9280_Object *object;

    object = (struct FUN_001a9280_Object *)*arg0;

    object->method(
        (u8 *)arg0 + object->offset,
        arg1,
        &D_0069DFE0,
        0x1FF,
        arg2
    );
}
