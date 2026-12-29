#include "../include/function_names.h"
struct O { int *p; };
#ifdef __mips__
extern int actor_get_flags(int *);
#else
extern long long actor_get_flags(int *); /* 64 bits: a metade de cima também volta para as marcas */
#endif
#ifdef __mips__
extern void FUN_00188fd0(int *, int);
#else
extern void FUN_00188fd0(int *, long long);
#endif
void PlayerStateDeath_v2(struct O *o)
{
    int **q;
#ifdef __mips__
    int v = actor_get_flags(o->p);
#else
    long long v = actor_get_flags(o->p);
#endif
    o->p++;
    o->p--;
    do { q = &o->p; } while (0);
#ifdef __mips__
    FUN_00188fd0(*q, 0xFF7FFFFF & v);
#else
    FUN_00188fd0(*q, ~0x800000LL & v);
#endif
}
