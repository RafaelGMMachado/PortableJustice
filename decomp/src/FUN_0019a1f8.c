#include "../include/function_names.h"
extern int D_003FAFFC;
extern signed char D_003FAFE2;
extern char D_003D2410[];
extern void FUN_0019a020(int);
extern void FUN_0019a028(int);
extern void task_Delete_Save_Game(void);
extern void task_add(void *, int, void *, int);

void FUN_0019a1f8(int a)
{
    D_003FAFFC = 0;
    D_003FAFE2 = 0;
    FUN_0019a020(0);
    FUN_0019a028(a);
    task_add(task_Delete_Save_Game, 0x37, D_003D2410, 2);
}
