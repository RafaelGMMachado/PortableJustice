#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct H__FUN_0025a200
{
    char p[12];
    char *w;
};

typedef struct H__FUN_0025a200 H__FUN_0025a200;

/*
 * Estrutura temporária passada para FUN_00394208.
 * Tamanho esperado no PS2: 0x50 bytes (só checado com ponteiro de 4 bytes).
 */
struct FUN_0026a778_Context
{
    s32 arg0;               /* +0x00 */
    s32 arg1;               /* +0x04 */
    H__FUN_0025a200 *object;/* +0x08 */
    s32 spC;                /* +0x0C */
    s32 sp10;               /* +0x10 */

    u8 pad14[0x3C];
};

typedef char FUN_0026a778_CheckSize[
    (sizeof(void *) != 4 || sizeof(struct FUN_0026a778_Context) == 0x50) ? 1 : -1
];

void handle_set(H__FUN_0025a200 **a0, char *a1);
void FUN_00394208(void *a0, s32 a1);

void Barrier_v26(s32 arg0, s32 arg1, s8 *arg2)
{
    struct FUN_0026a778_Context local;

    local.arg0 = arg0;
    local.arg1 = arg1;

    local.object = 0;

    handle_set(
        &local.object,
        (char *)arg2
    );

    local.spC = 0;
    local.sp10 = 1;

    FUN_00394208(&local, 2);
}
