#include "../include/function_names.h"
#include "../include/common.h"

/* Texto lido dos argumentos do script. */
typedef struct { char s[0x104]; } Str;

extern Str *FUN_0019d198(Str *, void *, s32);
extern char *FUN_0019d248(Str *);
extern s32 lib_strcmp(const char *, const char *);

/* Comando de script: compara dois textos. */
s32 FUN_0025fd98(void *amx, s32 *args)
{
    Str a;
    Str b;
    char *s;

    FUN_0019d198(&a, amx, args[1]);
    FUN_0019d198(&b, amx, args[2]);
    s = FUN_0019d248(&a);
    return lib_strcmp(s, FUN_0019d248(&b));
}
