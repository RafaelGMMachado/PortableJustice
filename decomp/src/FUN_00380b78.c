/* frame_dummy do crtstuff: registra a tabela de exceções (hipótese). */
#include "../include/common.h"


extern char D_003B17BC[];
extern char D_006E9C58[];
extern void FUN_00349298(void *, void *);

void FUN_00380b78(void)
{
    FUN_00349298(D_003B17BC, D_006E9C58);
}
