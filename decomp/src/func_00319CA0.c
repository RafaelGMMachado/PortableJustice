/* Mostra o nome recebido, resolve com FUN_0017b478 e mostra o resultado. */
#include "../include/function_names.h"
extern char D_003EBA80[];
extern char D_003EBA98[];
extern char D_003F9E90[];
extern void *FUN_0017b478(void *, char *);
extern void debug_print(int, char *, ...);

void *func_00319CA0(void *name)
{
    void *r;

    debug_print(0x20, D_003EBA80, name);
    r = FUN_0017b478(name, D_003F9E90);
    debug_print(0x20, D_003EBA98, r);
    return r;
}
