#include "../include/function_names.h"
typedef int s32; typedef float f32;

typedef struct { f32 m[4][3]; } Mat43;
typedef struct { f32 m[4][4]; } Mat44;

void *lib_memset(void *dst, s32 c, s32 n);

static inline void mat44_clear(Mat44 *m) { lib_memset(m, 0, sizeof(Mat44)); }

Mat44 *FUN_00141430(Mat44 *out, Mat43 *a, Mat44 *b) {
    Mat44 r;
    s32 i;
    s32 j;

    mat44_clear(&r);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            r.m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j];
        }
    }
    for (j = 0; j < 4; j++) {
        r.m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j] + b->m[3][j];
    }
    *out = r;
    return out;
}
