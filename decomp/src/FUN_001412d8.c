/* Produto de uma rotacao 3x3 por uma transformacao 4x3, mantendo a translacao da segunda. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 m[3][3]; } Mat33;
typedef struct { f32 m[4][3]; } Mat43;

void *lib_memset(void *, s32, s32); /* memset */

Mat43 FUN_001412d8(Mat33 *a, Mat43 *b) {
    Mat43 r;
    s32 i;
    s32 j;

    lib_memset(&r, 0, sizeof(r));
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            r.m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j];
        }
    }
    for (j = 0; j < 3; j++) {
        r.m[i][j] = b->m[3][j];
    }
    return r;
}
