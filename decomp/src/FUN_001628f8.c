#include "../include/function_names.h"
extern char D_003FAC69;
extern char D_003FAC68;
asm(".extern D_003FAC68, 1");
extern char D_003CDC78[];
extern char D_003CE3B8[];
extern void FUN_00169c58(int);
extern void task_deathTask(void);
extern void task_add(void (*)(void), int, char *, int);
extern void debug_print(int, char *, ...);

void death_task_start(int a)
{
    D_003FAC69 = a;
    D_003FAC68 = 0;
    FUN_00169c58(0);
    task_add(task_deathTask, 0x14, D_003CDC78, 0);
    debug_print(1, D_003CE3B8);
}
