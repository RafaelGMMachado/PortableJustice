/* Calls FUN_001099e0 on D_003FABF8 unless D_003F7D52 is set. */
#include "../include/function_names.h"
extern void *D_003FABF8;
extern char D_003F7D52;
extern void FUN_001099e0(void *);

void task_camera(void)
{
    if (D_003FABF8 && !D_003F7D52)
        FUN_001099e0(D_003FABF8);
}
