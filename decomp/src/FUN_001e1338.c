#include "../include/function_names.h"
#include "../include/common.h"
extern int handle_target(int *);
extern u64 actor_get_flags(int);
extern void FUN_001df2f0(char *, int);

void StandardPlayerBot_v7(char *o)
{
    int *h = (int *)(o + 0x14C);
    if (*h && (actor_get_flags(handle_target(h)) & ((u64)0x8000000000)))
        FUN_001df2f0(o, 0);
}
