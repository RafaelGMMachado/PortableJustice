#include "../include/function_names.h"
#include "../include/common.h"
extern u64 actor_get_flags(int);
extern void FUN_001e1318(int, int);

void StandardPlayerBot_v14(int o, int a)
{
    if (a == 0 || !(actor_get_flags(a) & ((u64)0xAC00800300)))
        FUN_001e1318(o, a);
}
