#include "../include/function_names.h"
extern char D_0069B288[];
extern int D_0069B2C0[];
extern char D_0069B300[];
extern char *lib_memcpy(char *, const char *, unsigned int);
extern void sceSifCallRpc(char *, int, int, char *, int, int *, int, int, int);

/* Envia o nome por SIF RPC (funcao fno) e devolve a resposta. */
int FUN_001a0e20(int fno, const char *name, int size)
{
    lib_memcpy(D_0069B300, name, size);
    sceSifCallRpc(D_0069B288, fno, 0, D_0069B300, size, D_0069B2C0, 0x40, 0, 0);
    return D_0069B2C0[0];
}
