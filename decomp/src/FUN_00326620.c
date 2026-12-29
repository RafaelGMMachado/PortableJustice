/* Ângulo (atan2) dos componentes y e z do vetor. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef float f32;
typedef double f64;

typedef struct { f32 x, y, z; } FUN_00326620_Vec;
typedef union { f32 v; int i; } FUN_00326620_Angle; /* o jogo devolve o float em v0 */

extern f64 lib_fptodp(f32 value);      /* float -> double */
extern f64 lib_pow(f64 y, f64 x);   /* atan2 */
extern f32 lib_dptofp(f64 value);      /* double -> float */

int script_floatpower(void *self, FUN_00326620_Vec *vec)
{
    FUN_00326620_Angle r;
    f32 z = vec->z;
    f64 y = lib_fptodp(vec->y);

    r.v = lib_dptofp(lib_pow(y, lib_fptodp(z)));
    return r.i;
}
