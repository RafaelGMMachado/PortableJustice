#include "../include/common.h"

/* Texto lido dos argumentos do script. */
typedef struct { char s[0x104]; } Str;

extern Str *FUN_0019d198(Str *, void *, s32);
extern char *FUN_0019d248(Str *);
extern s32 D_003FB96C;
extern s32 D_006C74B0[];
extern s32 FUN_0025a358(s32);
extern void FUN_00184458(char *, s32 *, s32);

/* Comando de script: lista os objetos do tipo dado e devolve o primeiro. */
s32 FUN_00260528(void *amx, s32 *args)
{
    Str s;

    FUN_0019d198(&s, amx, args[1]);
    FUN_00184458(FUN_0019d248(&s), D_006C74B0, 0x60);
    D_003FB96C = 0;
    return FUN_0025a358(D_006C74B0[0]);
}
