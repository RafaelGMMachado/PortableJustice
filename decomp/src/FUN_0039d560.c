#include "../include/function_names.h"
extern char D_003C6688[];
extern char D_003C6748[];
extern void handle_set(char *, int);

char *WMLeaderStateAttack_TailWhipAttack_construct(char *self)
{
    *(int *)self = 0;
    *(int *)(self + 4) = 0;
    *(char **)(self + 0x14) = D_003C6748;
    handle_set(self + 4, 0);
    *(char **)(self + 0x14) = D_003C6688;
    return self;
}
