/* Hypothesis: flag update. The do/while(0) is a permuter find: it gives the game's argument-register scheduling. */
#include "../include/function_names.h"
#ifdef __mips__
extern int actor_get_flags(void *);
#else
extern long long actor_get_flags(void *); /* 64 bits: a metade de cima também volta para as marcas */
#endif
#ifdef __mips__
extern void FUN_00188fd0(void *, int);
#else
extern void FUN_00188fd0(void *, long long);
#endif

void FUN_00258c58(void *o)
{
#ifdef __mips__
    int v = actor_get_flags(o);
#else
    long long v = actor_get_flags(o);
#endif
    do { FUN_00188fd0(o, v | 0x228280); } while (0);
}
