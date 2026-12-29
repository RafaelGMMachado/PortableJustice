/* floatlog(valor, base) da biblioteca float do Pawn (float.c). */
#include "../include/function_names.h"
typedef int s32;
typedef float f32;
typedef double f64;

extern f64 lib_fptodp(f32 value);          /* float -> double */
extern s32 lib_dpcmp(f64 a, f64 b);       /* compara doubles */
extern f64 lib_log10(f64 x);              /* log10 */
extern f64 lib_log(f64 x);              /* log */
extern f64 lib_dpdiv(f64 a, f64 b);       /* divide */
extern f32 lib_dptofp(f64 value);          /* double -> float */
extern s32 FUN_00325d08(void *amx, s32 error);

s32 script_floatlog(void *amx, f32 *params)
{
    f32 value = params[1];
    f32 base = params[2];
    union { f32 f; s32 i; } result;
    f64 r;

    if (lib_dpcmp(lib_fptodp(value), 0.0) <= 0 || base <= 0.0f)
        return FUN_00325d08(amx, 26);
    if (lib_dpcmp(lib_fptodp(base), 10.0) == 0)
        r = lib_log10(lib_fptodp(value));
    else
        r = lib_dpdiv(lib_log(lib_fptodp(value)), lib_log(lib_fptodp(base)));
    value = lib_dptofp(r);
    result.f = value;
    return result.i;
}
