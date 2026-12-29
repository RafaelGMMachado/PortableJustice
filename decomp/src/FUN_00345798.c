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
    u64 fraction;
} fp_number_type;

typedef f64 DoubleBits;

void FUN_00344c60(DoubleBits *src, fp_number_type *dst);              /* unpack_d (double) */
f32 FUN_00345a58(fp_class_type cls, u32 sign, s32 exp, u32 fraction); /* __make_fp */

/* df_to_sf do fp-bit.c da libgcc: double -> float; o bit 0 guarda os bits perdidos */
f32 lib_dptofp(f64 arg_a) {
    fp_number_type in;
    u32 sffrac;
    DoubleBits au;

    au = arg_a;
    FUN_00344c60(&au, &in);
    sffrac = in.fraction >> 30;
    if (in.fraction & (((u32)1 << 30) - 1))
        sffrac |= 1;
    return FUN_00345a58(in.cls, in.sign, in.normal_exp, sffrac);
}
