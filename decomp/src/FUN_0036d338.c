#include "../include/function_names.h"
#include "../include/common.h"

typedef union {
    f32 value;
    s32 word;
} FloatShape;

f32 FUN_003731f8(f32 x, f32 y);
f32 FUN_00373ca0(f32 x, f32 y, s32 iy);
s32 FUN_003718d8(f32 x, f32 *y);

/* sinf da fdlibm */
f32 lib_sinf(f32 x) {
    f32 y[2], z = 0.0f;
    s32 n, ix;

    do { /* GET_FLOAT_WORD: o do/while(0) decide a ordem do prólogo */
        FloatShape u;
        u.value = x;
        ix = u.word;
    } while (0);
    ix &= 0x7FFFFFFF;
    if (ix <= 0x3F490FD8)
        return FUN_00373ca0(x, z, 0);
    else if (ix > 0x7F7FFFFF)
        return x - x;
    else {
        n = FUN_003718d8(x, y);
        switch (n & 3) {
        case 0:
            return FUN_00373ca0(y[0], y[1], 1);
        case 1:
            return FUN_003731f8(y[0], y[1]);
        case 2:
            return -FUN_00373ca0(y[0], y[1], 1);
        default:
            return -FUN_003731f8(y[0], y[1]);
        }
    }
}
