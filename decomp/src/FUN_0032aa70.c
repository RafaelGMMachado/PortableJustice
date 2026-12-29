/* Le um retangulo do fluxo de bits (SWF RECT), de twips para pixels. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;
typedef float f32;
typedef int s64 __attribute__((mode(DI)));

extern void FUN_0032aea8(void *stream);
extern s64 FUN_0032af18(void *stream, s64 n);
extern s64 FUN_0032aeb8(void *stream, s64 n);
extern f32 lib_floatdisf(s64 value);      /* s64 -> float */

void FUN_0032aa70(void *stream, f32 *rect)
{
    s32 n;

    FUN_0032aea8(stream);
    n = FUN_0032af18(stream, 5);
    rect[0] = lib_floatdisf(FUN_0032aeb8(stream, n)) * 0.05f;
    rect[1] = lib_floatdisf(FUN_0032aeb8(stream, n)) * 0.05f;
    rect[2] = lib_floatdisf(FUN_0032aeb8(stream, n)) * 0.05f;
    rect[3] = lib_floatdisf(FUN_0032aeb8(stream, n)) * 0.05f;
}
