#include "../include/function_names.h"
extern void task_HUD_Run(void);
extern void task_HUD_Draw(void);
extern char D_003F79A8[];
extern char D_003CF1B8[];
extern void task_add(void *, int, char *, int);

void FUN_00169b40(void)
{
    task_add((char *)task_HUD_Run, 0x32, D_003F79A8, 0);
    task_add(task_HUD_Draw, 0x33, D_003CF1B8, 1);
}
