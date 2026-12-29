/* Biblioteca float do Pawn (float.c): converte graus (1) ou grados (2) para radianos. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

extern f64 lib_fptodp(f32 value);    /* float -> double */
extern f64 lib_dpmul(f64 a, f64 b); /* multiplica */
extern f64 lib_dpdiv(f64 a, f64 b); /* divide */
extern f32 lib_dptofp(f64 value);    /* double -> float */

f32 amx_float_to_radians(f32 angle, s32 radix)
{
    switch (radix) {
    case 1:
        return lib_dptofp(lib_dpdiv(lib_dpmul(lib_fptodp(angle), 3.14159265358979323846), 180.0));
    case 2:
        return lib_dptofp(lib_dpdiv(lib_dpmul(lib_fptodp(angle), 3.14159265358979323846), 200.0));
    default:
        return angle;
    }
}
