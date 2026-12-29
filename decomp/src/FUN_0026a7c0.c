#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

/* Primeira função indireta:
   recebe um endereço e retorna um ponteiro para ponteiro. */
typedef void **(*FUN_0026a7c0_Method1)(void *);

/* Segunda função indireta:
   recebe um float em $f12 e um ponteiro em $a0. */
typedef void (*FUN_0026a7c0_Method2)(void *, f32);

/* Objeto que contém a primeira função indireta. */
struct FUN_0026a7c0_Object1
{
    u8 pad00[0x148];
    s16 offset;
    u8 pad14A[2];
    FUN_0026a7c0_Method1 method;
};

/* Objeto que contém a segunda função indireta. */
struct FUN_0026a7c0_Object2
{
    u8 pad00[0x50];
    s16 offset;
    u8 pad52[2];
    FUN_0026a7c0_Method2 method;
};

void Barrier_v45(void **arg0)
{
    struct FUN_0026a7c0_Object1 *object1;
    struct FUN_0026a7c0_Object2 *object2;

    FUN_0026a7c0_Method1 method1;
    FUN_0026a7c0_Method2 method2;

    void **result;

    s16 offset1;
    s16 offset2;

    object1 = (struct FUN_0026a7c0_Object1 *)*arg0;

    offset1 = object1->offset;
    method1 = object1->method;

    result = method1((u8 *)arg0 + offset1);

    object2 = (struct FUN_0026a7c0_Object2 *)*result;

    offset2 = object2->offset;
    method2 = object2->method;

    method2((u8 *)result + offset2, 0.0f);
}
