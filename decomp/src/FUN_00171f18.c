/* Runs the setup once the flag is clear. */
#include "../include/function_names.h"
extern int D_003F786C;
extern void *level_script_threads_get(void);
extern void FUN_003812a8(void *);

void task_Script(void)
{
    if (D_003F786C == 0)
        FUN_003812a8(level_script_threads_get());
}
