#include "../include/function_names.h"
asm(".extern D_003F7EB8, 4");
extern void *D_003F7EB8;
extern char D_00667880[];
extern int FUN_0015ebf8(void);
extern void scratchpad_load(void *);
extern void FUN_00194ed0(void *);
extern void scratchpad_save(void *);

void task_pathFinding(void)
{
    if (D_003F7EB8 && !FUN_0015ebf8()) {
        scratchpad_load(D_00667880);
        FUN_00194ed0(D_003F7EB8);
        scratchpad_save(D_00667880);
    }
}
