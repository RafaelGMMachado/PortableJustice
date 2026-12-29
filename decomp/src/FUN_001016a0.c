#include "../include/function_names.h"
extern char D_003C82B8[];
extern void FUN_00350a48(char *);
extern void FUN_00179d30(int, int, int);

int script_saveCheckPoint(void)
{
    FUN_00350a48(D_003C82B8);
    FUN_00179d30(0, 0, 1);
    return 0;
}
