#include "../include/function_names.h"
extern char D_003C66B8[];
extern char D_003C6748[];
extern void handle_set(char *, int);

char *WMLeaderStateAttack_TailSpinAttack_construct(char *self)
{
    *(int *)self = 0;
    *(int *)(self + 4) = 0;
    *(char **)(self + 0x14) = D_003C6748;
    handle_set(self + 4, 0);
    *(char **)(self + 0x14) = D_003C66B8;
    return self;
}
