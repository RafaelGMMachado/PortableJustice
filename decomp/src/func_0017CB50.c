#include "../include/function_names.h"
#ifdef __mips__
extern void FUN_0017b478(int, char *);
#define RETURN  /* o endereço de FUN_0017b478 fica no registrador de retorno */
void
#else
extern void *FUN_0017b478(int, char *);
#define RETURN return
void *
#endif
MemPool_v2(char *o, int x)
{
    RETURN FUN_0017b478(x, o + 0x24);
}
