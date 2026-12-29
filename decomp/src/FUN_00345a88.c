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

void FUN_00345900(FloatBits *src, fp_number_type *dst);               /* unpack_d (float) */
f64 FUN_00345768(fp_class_type cls, u32 sign, s32 exp, u64 fraction); /* __make_dp */

/* sf_to_df do fp-bit.c da libgcc: float -> double */
f64 lib_fptodp(f32 arg_a) {
    fp_number_type in;
    FloatBits au;

    au = arg_a;
    FUN_00345900(&au, &in);
    return FUN_00345768(in.cls, in.sign, in.normal_exp, (u64)in.fraction << 30);
}
