#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

/* Objeto apontado pelo campo em arg0 + 4. */
struct FUN_00273DD0_Object
{
    u8 pad00[0xAE];
    s16 unkAE;
};

/* Contexto: sem packed. */
struct FUN_00273DD0_Context
{
    u8 pad00[0x04];
    struct FUN_00273DD0_Object *object;
};

s32 CreatureAnimation_v7(
    struct FUN_00273DD0_Context *arg0,
    u16 arg1
)
{
    return (arg0->object->unkAE & arg1) != 0;
}
