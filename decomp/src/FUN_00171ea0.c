#include "../include/function_names.h"
asm(".extern D_003FADA0, 4");
asm(".extern D_003F7AE8, 4");
extern int D_003FADA0;
extern int D_003F7AE8;
extern char D_003F7AF0[];
extern char D_00575E50[];
extern void LevelScriptThreads_construct(char *);
extern void level_script_threads_exit();
extern void task_Script();
extern void lib_atexit(void (*)());
extern void task_add(void (*)(), int, char *, int);

char *level_script_threads_get(void)
{
    if (D_003FADA0 == 0) {
        LevelScriptThreads_construct(D_00575E50);
        D_003FADA0 = 1;
        lib_atexit(level_script_threads_exit);
    }
    if (D_003F7AE8 == 0) {
        task_add(task_Script, 0x7D, D_003F7AF0, 0);
        D_003F7AE8 = 1;
    }
    return D_00575E50;
}
