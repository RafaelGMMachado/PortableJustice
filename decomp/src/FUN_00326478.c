/* Nativa AMX floatround: arredonda o float no modo pedido (1 para baixo, 2 para cima, 3 em direcao
   a zero, outro = mais proximo). Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct { s32 count; f32 value; s32 mode; } Param;

extern f64 lib_fptodp(f32 value);   /* float -> double */
extern f32 lib_dptofp(f64 value);   /* double -> float */
extern f64 lib_dpadd(f64 a, f64 b); /* soma */
extern s32 lib_dpcmp(f64 a, f64 b); /* compara */
extern f64 lib_floor(f64 x);       /* floor */
extern f64 FUN_0036ca68(f64 x);       /* ceil */
extern s64 lib_fixsfdi(f32 value);   /* float -> inteiro */

s32 script_floatround(void *amx, Param *p)
{
    f32 value = p->value;

    switch (p->mode) {
    case 1:
        value = lib_dptofp(lib_floor(lib_fptodp(value))); break;
    case 2:
        value = lib_dptofp(FUN_0036ca68(lib_fptodp(value))); break;
    case 3:
        if (lib_dpcmp(lib_fptodp(value), 0.0) >= 0) {
            value = lib_dptofp(lib_floor(lib_fptodp(value)));
        } else {
            value = lib_dptofp(FUN_0036ca68(lib_fptodp(value)));
        }
        break;
    default:
        value = lib_dptofp(lib_floor(lib_dpadd(lib_fptodp(value), 0.5)));
        break;
    }
    return lib_fixsfdi(value);
}
