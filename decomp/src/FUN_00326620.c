/* Ângulo (atan2) dos componentes y e z do vetor. Nomes são hipóteses. */
typedef float f32;
typedef double f64;

typedef struct { f32 x, y, z; } FUN_00326620_Vec;
typedef union { f32 v; int i; } FUN_00326620_Angle; /* o jogo devolve o float em v0 */

extern f64 FUN_00345a88(f32 value);      /* float -> double */
extern f64 FUN_0036d860(f64 y, f64 x);   /* atan2 */
extern f32 FUN_00345798(f64 value);      /* double -> float */

int FUN_00326620(void *self, FUN_00326620_Vec *vec)
{
    FUN_00326620_Angle r;
    f32 z = vec->z;
    f64 y = FUN_00345a88(vec->y);

    r.v = FUN_00345798(FUN_0036d860(y, FUN_00345a88(z)));
    return r.i;
}
