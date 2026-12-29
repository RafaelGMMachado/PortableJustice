/* Devolve a string no cursor, informa o tamanho e avança. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

extern s32 lib_strlen(const char *s); /* strlen */

typedef struct { char *p; } Cursor;

char *FUN_00386338(Cursor *self, s32 *size)
{
    char *s = self->p;

    if (size != 0)
        *size = lib_strlen(s) + 1;
    self->p = self->p + lib_strlen(s) + 1;
    return s;
}
