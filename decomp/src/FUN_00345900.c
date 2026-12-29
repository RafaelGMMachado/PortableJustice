#include "../include/common.h"

typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

typedef struct {
    fp_class_type cls;
    u32 sign;
    s32 normal_exp;
    u32 fraction;
} fp_number_type;

typedef union {
    f32 value;
    u32 bits;
} FloatBits;

/* unpack_d do fp-bit.c da libgcc (float, sem denormais) */
void FUN_00345900(FloatBits *src, fp_number_type *dst) {
    u32 fraction;
    s32 exp;
    s32 sign;

    fraction = src->bits & 0x7FFFFF;
    exp = src->bits >> 23;
    exp &= 0xFF;
    sign = src->bits >> 31;
    dst->sign = sign;
    if (exp == 0) {
        dst->cls = CLASS_ZERO;
    } else if (exp == 0xFF) {
        if (fraction == 0) {
            dst->cls = CLASS_INFINITY;
        } else {
            if (fraction & 0x100000)
                dst->cls = CLASS_QNAN;
            else
                dst->cls = CLASS_SNAN;
            dst->fraction = fraction;
        }
    } else {
        dst->normal_exp = exp - 127;
        dst->cls = CLASS_NUMBER;
        dst->fraction = (fraction << 7) | 0x40000000;
    }
}
