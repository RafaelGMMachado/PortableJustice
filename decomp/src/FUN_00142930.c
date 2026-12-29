/* FUN_00142930: transposta de uma matriz 3x3. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 m[3][3]; } Mat33;

void *lib_memset(void *, s32, s32); /* memset */

Mat33 FUN_00142930(Mat33 *a) {
    Mat33 r;
    s32 i;
    s32 j;

    lib_memset(&r, 0, sizeof(r));
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            r.m[i][j] = a->m[j][i];
        }
    }
    return r;
}
