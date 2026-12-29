#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 m[4][3]; } Mat34;

void *lib_memset(void *, s32, s32); /* memset */

Mat34 FUN_00141618(Mat34 *a, Mat34 *b) {
    Mat34 r;
    s32 i;
    s32 j;
#ifndef __mips__
    /* Há quem chame com a saída igual a uma das entradas, e o compilador do PC monta r direto na saída. */
    Mat34 x = *a, y = *b;
    a = &x;
    b = &y;
#endif

    lib_memset(&r, 0, sizeof(r));
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            r.m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j];
        }
    }
    for (j = 0; j < 3; j++) {
        r.m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j] + b->m[3][j];
    }
    return r;
}
