/* Registers two callbacks. */
#include "../include/function_names.h"
extern char task_HUD_Run[];
extern void task_HUD_Draw();
extern void task_remove(void *);

void FUN_00169b90(void)
{
    task_remove(task_HUD_Run);
    task_remove(task_HUD_Draw);
}
