#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

/* Primeira chamada: recebe um ponteiro e retorna void **. */
typedef void **(*FUN_00284068_Method1)(void *);

/* Segunda chamada: ponteiro em $a0 e float em $f12. */
typedef void (*FUN_00284068_Method2)(void *, f32);

/*
 * Objeto da primeira chamada.
 * Os campos precisam permanecer nos offsets 0x118 e 0x11C.
 */
struct FUN_00284068_Object1
{
    u8 pad00[0x118];
    s16 offset;
    u8 pad11A[2];
    FUN_00284068_Method1 method;
};

/*
 * Objeto da segunda chamada.
 * Os campos precisam permanecer nos offsets 0x50 e 0x54.
 */
struct FUN_00284068_Object2
{
    u8 pad00[0x50];
    s16 offset;
    u8 pad52[2];
    FUN_00284068_Method2 method;
};

void StickyLoogieEffect_v2(void ***arg0)
{
    void **temp_v1;
    void **temp_v0_2;

    struct FUN_00284068_Object1 *object1;
    struct FUN_00284068_Object2 *object2;

    temp_v1 = *arg0;

    object1 = (struct FUN_00284068_Object1 *)*temp_v1;

    temp_v0_2 = object1->method(
        (u8 *)temp_v1 + object1->offset
    );

    object2 = (struct FUN_00284068_Object2 *)*temp_v0_2;

    object2->method(
        (u8 *)temp_v0_2 + object2->offset,
        -2.5f
    );
}
