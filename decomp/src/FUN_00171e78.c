/* Static destructor for the global object. */
#include "../include/function_names.h"
extern char D_00575E50[];
extern void LevelScriptThreads_destroy(void *, int);

void level_script_threads_exit(void)
{
    LevelScriptThreads_destroy(D_00575E50, 2);
}
