#include "../include/function_names.h"
#ifdef __mips__
extern int actor_get_flags(char *);
#else
extern long long actor_get_flags(char *); /* 64 bits: a metade de cima também volta para as marcas */
#endif
#ifdef __mips__
extern void FUN_00188fd0(char *, int);
#else
extern void FUN_00188fd0(char *, long long);
#endif

void FUN_0029d0b8(char *o, int v)
{
    *(short *)(o + 0x180) = v;
    *(int *)(o + 0x134) |= 0x20;
    FUN_00188fd0(o, actor_get_flags(o) | 0x4000000);
}
