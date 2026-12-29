#include "../include/function_names.h"
#include "../include/common.h"

extern f64 FUN_003305f0(void *);
extern s32 lib_dpcmp(f64, f64); /* dpcmp */

static inline s32 ge(s32 a, s32 b) {
    return a >= b;
}

s32 FUN_003306e0(void *poly) {
    return ge(lib_dpcmp(FUN_003305f0(poly), 0.0), 0);
}
