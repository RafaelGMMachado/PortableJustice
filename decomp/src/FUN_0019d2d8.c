/* Valor da variável de texto com esse nome (0 se não existe; nesse caso cria a entrada). Par da FUN_0019d3c0. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef int s32;
extern char D_00682340[];
extern u8 D_003F5A81[];
s32 lib_strcmp(const char *, const char *);
char *lib_strcpy(char *, const char *);
s32 lib_strlen(const char *);

static inline s32 lower(s32 c) { return (D_003F5A81[c] & 1) ? c + 0x20 : c; }

s32 FUN_0019d2d8(const char *name)
{
    char key[0x100];
    char *p;

    lib_strcpy(key, name);
    for (p = key; *p; p++)
        *p = lower(*p);
    for (p = D_00682340; *p; p += lib_strlen(p) + 2)
        if (!lib_strcmp(p, key))
            return *(p + lib_strlen(p) + 1);
    lib_strcpy(p, key);
    p += lib_strlen(p) + 1;
    *p = 0;
    return 0;
}
