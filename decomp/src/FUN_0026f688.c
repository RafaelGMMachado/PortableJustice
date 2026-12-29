/* Lê dois inteiros de um texto "?X,Y" (o primeiro caractere é ignorado). */
#include "../include/function_names.h"
#include "../include/common.h"

extern char *lib_strcpy(char *, const char *);
extern char *lib_strchr(char *, s32);
extern s32 lib_atoi(const char *);

void FUN_0026f688(void *self, const char *text, s32 *x, s32 *y)
{
    char buf[0x80];
    char *s;
    char *comma;

    *x = *y = 0;
    lib_strcpy(buf, text);
    s = buf + 1;
    comma = lib_strchr(s, ',');
    *comma = 0;
    *x = (f32)lib_atoi(s);
    *y = (f32)lib_atoi(comma != 0 ? comma + 1 : s);
}
