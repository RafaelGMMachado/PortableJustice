/* Nativa AMX: aplica uma função de libm a um float; erro 26 se o resultado for negativo (provável floatsqroot). Nomes são hipóteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s32 f0; f32 value; } Param;

extern f64 lib_fptodp(f32 value);   /* float -> double */
extern f64 lib_sqrt(f64 x);
extern f32 lib_dptofp(f64 value);   /* double -> float */
extern s32 FUN_00325d08(void *amx, s32 error);

static inline s32 ftoc(f32 value)
{
    union { f32 v; s32 i; } r;
    r.v = value;
    return r.i;
}

s32 script_floatsqroot(void *amx, Param *p)
{
    f32 value = lib_dptofp(lib_sqrt(lib_fptodp(p->value)));

    if (value < 0.0f)
        return FUN_00325d08(amx, 26);
    return ftoc(value);
}
