#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 m[4][3]; } Mat34;
typedef struct { f32 m[4][4]; } Mat44;

void *lib_memset(void *, s32, s32); /* memset */
void FUN_00143640(Mat44 *, Mat44 *);

void FUN_001438e0(Mat34 *out, Mat34 *in)
{
    Mat44 t;
    s32 i;
    s32 j;

    lib_memset(&t, 0, sizeof(t));
    for (i = 0; i < 4; i++) {
        t.m[i][0] = in->m[i][0];
        t.m[i][1] = in->m[i][1];
        t.m[i][2] = in->m[i][2];
    }
    t.m[0][3] = 0;
    t.m[3][3] = 1.0f;
    t.m[1][3] = 0;
    t.m[2][3] = 0;
    FUN_00143640(&t, &t);
    for (j = 0; j < 4; j++) {
        out->m[j][0] = t.m[j][0];
        out->m[j][1] = t.m[j][1];
        out->m[j][2] = t.m[j][2];
    }
}
