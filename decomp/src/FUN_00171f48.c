#include "../include/function_names.h"
extern void FUN_0019d108(char *, int);
extern int FUN_0019d150(char *);

/* Soma um quadro ao tempo do script e, com c != 0, roda o script; devolve a próxima espera. */
int LevelScriptThreads_v2(int a, char *o, int c)
{
    int n = *(unsigned short *)(o + 0xC);

    *(short *)(o + 0xC) = n + 1;
    if (c != 0) {
        FUN_0019d108(o, n);
        return FUN_0019d150(o);
    }
    return 0;
}
