#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct FUN_002bce78_Object;

typedef void (*FUN_002bce78_Method)(
    void *receiver,
    u32 selector,
    s32 arg1,
    u32 arg2
);

struct FUN_002bce78_Context
{
    u8 pad00[0x04];
    struct FUN_002bce78_Object **object_slot;

    u8 pad08[0x0C];
    u16 selector;
};

struct FUN_002bce78_Object
{
    u8 pad00[0x18];
    s16 offset;
    u8 pad1A[0x02];

    FUN_002bce78_Method method;
};

void StandardAction_v13(
    struct FUN_002bce78_Context *arg0,
    s32 arg1,
    s32 arg2
)
{
    struct FUN_002bce78_Object **temp_v1;
    struct FUN_002bce78_Object *temp_v0;

    u32 selector;
    s16 offset;

    temp_v1 = arg0->object_slot;
    selector = arg0->selector;

    temp_v0 = *temp_v1;

    offset = temp_v0->offset;

    temp_v0->method(
        (u8 *)temp_v1 + offset,
        selector,
        arg1,
        (u32)arg2 & 0xFFFF
    );
}
