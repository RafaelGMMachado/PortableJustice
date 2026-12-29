#include "../include/function_names.h"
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

typedef f32 FloatBits;

void FUN_00345900(FloatBits *src, fp_number_type *dst);

static __inline__ s32 isnan_(fp_number_type *x) {
    return x->cls == CLASS_SNAN || x->cls == CLASS_QNAN;
}

static __inline__ s32 isinf_(fp_number_type *x) {
    return x->cls == CLASS_INFINITY;
}

static __inline__ s32 iszero_(fp_number_type *x) {
    return x->cls == CLASS_ZERO;
}

u32 lib_fixunssfsi(f32 arg_a) {
    fp_number_type a;
    FloatBits au;

    au = arg_a;
    FUN_00345900(&au, &a);
    if (iszero_(&a))
        return 0;
    if (isnan_(&a))
        return 0;
    if (a.sign)
        return 0;
    if (isinf_(&a))
        return 0xFFFFFFFF;
    if (a.normal_exp < 0)
        return 0;
    else if (a.normal_exp > 31)
        return 0xFFFFFFFF;
    else if (a.normal_exp > 30)
        return a.fraction << (a.normal_exp - 30);
    else
        return a.fraction >> (30 - a.normal_exp);
}
